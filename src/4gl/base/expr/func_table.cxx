/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: func_table.cxx - A data structure containing the functions
			that may be called from within and expression in
			expr class.

	Created: Don Organ - June 1, 1989
  
  History:
  
  3/11/04   rrvt  Modified all ReturnType functions by changing one argument from a 
                  reference to ExprType to a pointer to a token_type.
                  
                  Modified all error reporting functions.

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <ctype.h>
#include <alloca.h>
#include <math.h>
#include <stdarg.h>
#include <TestProg.hxx>
#include <func_table.hxx>
#include "include/expr_func.hxx"
#include <WhereStack.hxx>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <Device.hxx>
#include <RunTimeData.hxx>
#include <tester_struct.h>
#include <token_type.h>
#include "expr_error.hxx"
#include <UnisonErrors.h>
#if defined(PHASE_EXEC_LIB)
#include "UTL_ModelInterface.h"
#endif

extern int ev_i_am_object_mgr;

ev_SiteNumber ev_ExprSite = 1;	/* Set in Evaluate() when calling a multi-valued function. */
int tr_array_index_count = 0;  /* number of array indices for multi-dimensional arays */
int tr_func_stack_index = -1;    /* index into the func_parameter_cnt_stack */
 
/* Determine which phase this is being run in. (Either in the tools or in ev_exec. Is an error if not compiled in one or the othe
r). Use this in if statements (simpler the # ifdefs). Rely on the compiler to do constant folding to optimize out the if statement
. */

// *****************************************************************************
// ** 
// **         External References to internal expression functions
// **
// *****************************************************************************

// The following functions are in 4gl/class/WFCompiler/FX1/WFCBasePerResolver.cxx
ExprValueType WFC_HardwarePeriodOf ( EXPR_FUNC_ARGS );
ExprValueType ev_AutoRelatePerOfFrame ( EXPR_FUNC_ARGS );
ExprValueType utl_MasterClock ( EXPR_FUNC_ARGS );
ExprValueType utl_HardwarePeriod ( EXPR_FUNC_ARGS );
ExprValueType utl_MasterClockMTD ( EXPR_FUNC_ARGS );
ExprValueType utl_HardwarePeriodMTD ( EXPR_FUNC_ARGS );
ExprValueType utl_ClockPeriod ( EXPR_FUNC_ARGS );
ExprValueType utl_ClockFrequency ( EXPR_FUNC_ARGS );
ExprValueType utl_MinPer ( EXPR_FUNC_ARGS );

// The following functions are in 4gl/class/WFCompiler/FX1/HSIOBasePerResolver.cxx
ExprValueType ev_HsioClkPeriod ( EXPR_FUNC_ARGS );
ExprValueType ev_HsioMNSubRate ( EXPR_FUNC_ARGS );
ExprValueType ev_HsioHardwarePeriod ( EXPR_FUNC_ARGS );
ExprValueType ev_HsioRatioPeriod ( EXPR_FUNC_ARGS );

// The following functions are in 4gl/class/device/PinType.cxx
ExprValueType ev_SerdesProcessSyncWord ( EXPR_FUNC_ARGS );

// The following functions are in 4gl/class/spec/EVO_Parameter.hxx
ExprValueType EVP_GetParamValue( EXPR_FUNC_ARGS );
ExprValueType EVP_GetParamValueString( EXPR_FUNC_ARGS );
ExprValueType EVP_GetParamIndex( EXPR_FUNC_ARGS );
ExprValueType EVP_CalcValueRatio( EXPR_FUNC_ARGS );


// The following functions are in 4gl/base/expr/expr_print.cxx
ExprValueType expr_print( EXPR_FUNC_ARGS );

// The following functions are in 4gl/base/expr/expr_dlog_text.cxx
ExprValueType expr_dlog_text( EXPR_FUNC_ARGS );
ExprValueType expr_debug_text( EXPR_FUNC_ARGS );

// The following functions are in 4gl/base/expr/expr_prompt.cxx
ExprValueType expr_prompt( EXPR_FUNC_ARGS );


// *****************************************************************************

ExprValueType
EVP_CalcValueRatioString( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( value );
    return EV_Buffer::Submit( value.GetCharPtr() );
}

ExprValueType
EVP_CalcValueRatioEnum( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( value );
    return value.GetValue();
}

ExprValueType
EVP_CalcValueRatioPin( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( value );
    return value.GetValue();
}

ExprValueType
EVP_CalcValueRatioArray( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( unused, value );
    return value;
}

static ExprValueType 
EVc_SelectCalID ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( index, value1, value2 );

    switch(EVO_Calibration::CalibrationMethod(index.GetValue()))
    {
      case EVO_Calibration::STANDARD:
        return value1;
      case EVO_Calibration::FOCUS:
        return value2;
      case EVO_Calibration::NUM_CAL_TYPES:
      default:
        return TR_NO_FLOAT;
    }
}

/* Note: from C's perspective, all functions return ExprValueType, and all arguments are ExprValueType&.
	Not other data types may be used. */

/* Some comments regarding variable argument lists: Presently (July 1991, Rev 2.0 of the Sun C++ compiler)
 *	the variable arguments stuff does not work as advertised.
 *		a) Since the Sparc passes the first several (5?) arguments to a function in registers,
 *			and the variable arguments stuff works only on stacks, a function that
 *			uses variable arguments must have at least 6 fixed arguments (first 5 to fill
 *			the registers, the 6th to go onto the stack).
 *		b) All arguements to all expression processor callable functions are ExprValueType&, but
 *			the va_list (variable argument) stuff does not work well with a reference parameter.
 *			Therefore, I make the last parameter a ExprValueType* (which looks the same on the
 *			stack), this makes the va_list stuff happy.
 */

/*********************************************************
	Some functions to be put into the func_table.
	(The function definitions do not need to be here,
	but this is a convienient location for small
	functions).
 *********************************************************/

static ExprValueType 
ReturnArg ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( a );
    return a;
}

/* ***************************************************************************** */


static ExprValueType
ev_DefPower ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( pins );
    ExprValueType ret;
    ret.SetValue(5.0);		// this is the constant that ev_GetDefaultPower has been returning for years
    return ret;
}

static ExprValueType
ev_DefVcc ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( pins );
    ExprValueType ret;
    EV_Pgid temp ((int) pins.GetValue());
    ret.SetValue(5.0);		// this is the constant that ev_GetDefaultVcc has been returning for years
    return ret;
}

double ev_GetSafeT1 (double, double);
double ev_GetSafeT2 (double, int, double, double, int);
double ev_GetSafeGain (double, int, int, double, int);

static ExprValueType
ev_SafeT1 ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( cap, esr );
    ExprValueType ret;
    double cap_d ((double) cap.GetValue());
    double esr_d ((double) esr.GetValue());
    ret.SetValue( ev_GetSafeT1 (cap_d, esr_d) );
    return ret;
}

static ExprValueType
ev_SafeT2 ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS5( cap, numcaps, gain, icc, ptype );
    ExprValueType ret;
    double cap_d ((double) cap.GetValue());
    int numcaps_d ((int) numcaps.GetValue());
    double gain_d ((double) gain.GetValue());
    double icc_d ((double) icc.GetValue());
    int ptype_d ((int) ptype.GetValue());
    ret.SetValue( ev_GetSafeT2 (cap_d, numcaps_d, gain_d, icc_d, ptype_d) );
    return ret;
}

static ExprValueType
ev_SafeGain ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS5( cap, numcaps, type, icc, ptype );
    ExprValueType ret;
    double cap_d ((double) cap.GetValue());
    int numcaps_d ((int) numcaps.GetValue());
    int type_d ((int) type.GetValue());
    double icc_d ((double) icc.GetValue());
    int ptype_d ((int) ptype.GetValue());
    ret.SetValue( (double) ev_GetSafeGain (cap_d, numcaps_d, type_d, icc_d, ptype_d) );
    return ret;
}

/* ***************************************************************************** */

static ExprValueType
utl_DriverFunc ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2_VA (hwtype, driver_func, num_params, args);
    ExprValueType ret = TR_NO_FLOAT;

#if defined(PHASE_EXEC_LIB)
    std::vector<double> vals(num_params);
    bool is_multisite = false;
    int ii;
    for (ii = 0; ii < num_params; ii++) {
	vals[ii] = args[ii] -> GetValue();
	if ((is_multisite == false) && (args[ii] -> MultiSiteEnabled()))
	    is_multisite = true;
    }
		// This function is defined in /vobs/objects/models/UTLModelInterface.cpp
    ret.SetValue(UTL_ExecDriverExpr((int)(hwtype.GetValue()), (int)(driver_func.GetValue()), is_multisite ? ev_ExprSite : ev_AllSites, vals));
#endif
    return ret;
}

/* ***************************************************************************** */

static ExprValueType
utl_WFCDriverFunc ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3_VA (hwtype, driver_func, lookup_id, num_params, args);
    ExprValueType ret = TR_NO_FLOAT;

#if defined(PHASE_EXEC_LIB)
    std::vector<double> vals(num_params);
    bool is_multisite = false;
    int ii;
    for (ii = 0; ii < num_params; ii++) {
	vals[ii] = args[ii] -> GetValue();
	if ((is_multisite == false) && (args[ii] -> MultiSiteEnabled()))
	    is_multisite = true;
    }
		// This function is defined in /vobs/objects/models/UTLModelInterface.cpp
    ret.SetValue(UTL_ExecWFCDriverExpr((int)(hwtype.GetValue()), (int)(driver_func.GetValue()), (int)(lookup_id.GetValue()), is_multisite ? ev_ExprSite : ev_AllSites, vals));
#endif
    return ret;
}

/* ***************************************************************************** */

ExprValueType ev_MaxTermClamp( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( val );
     ExprValueType ret = val;
     if ((val.GetValue() > ev_ts->DynamicConfig.LimPETCH_Hi) && (val.GetValue() < 10.0))
        ret.SetValue( ev_ts->DynamicConfig.LimPETCH_Hi - 1e-9 );
     return ret;
}

ExprValueType ev_MinTermClamp( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( val );
     ExprValueType ret = val;
     if ((val.GetValue() < ev_ts->DynamicConfig.LimPETCL_Lo) && (val.GetValue() > -5.0))
        ret.SetValue( ev_ts->DynamicConfig.LimPETCL_Lo + 1e-9 );
     return ret;
}

extern int ev_GetDigTypeFromPin(const EV_Pgid &);	// defined in $ms/rtls/parameters/rtls_dynamic_config.cxx

ExprValueType evGetDigitalTypePin( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( pgid );
     ExprValueType ret = ev_GetDigTypeFromPin(EV_Pgid((int)pgid.GetValue()));
     return ret;
}

ExprValueType evGetHWBaselineDig( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( type );  //GetHWBaseline(Dig:FX1)      
     ExprValueType ret = ev_ts->TesterHWConfig.tester_config.GetBoardBaseline(evD_DigitalTypes((int)type.GetValue()));
     return ret;
}

extern int evD_GetBoardBaseline(const char *name);

ExprValueType evGetHWBaselineStr( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( type );  //GetHWBaseline('FX1') 
     ExprValueType ret = evD_GetBoardBaseline(type.GetCharPtr());
      
     return ret;
}

extern int ev_GetDigTypeFromSlot(int);			// defined in $ms/rtls/parameters/rtls_dynamic_config.cxx

ExprValueType evGetDigitalTypeSlot( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( slot );
     ExprValueType ret = ev_GetDigTypeFromSlot((int)slot.GetValue());
     return ret;
}

extern double ev_GetMinTerminationClampSlot(int);			// defined in $ms/rtls/parameters/rtls_dynamic_config.cxx

ExprValueType evGetMinTerminationClampSlot( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( slot );
     ExprValueType ret = ev_GetMinTerminationClampSlot((int)slot.GetValue());
     return ret;
}

extern double ev_GetMaxTerminationClampSlot(int);			// defined in $ms/rtls/parameters/rtls_dynamic_config.cxx

ExprValueType evGetMaxTerminationClampSlot( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( slot );
     ExprValueType ret = ev_GetMaxTerminationClampSlot((int)slot.GetValue());
     return ret;
}

extern double ev_GetMinTerminationClampPin(const EV_Pgid &);	// defined in $ms/rtls/parameters/rtls_dynamic_config.cxx

ExprValueType evGetMinTerminationClampPin( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( pgid );
     ExprValueType ret = ev_GetMinTerminationClampPin(EV_Pgid((int)pgid.GetValue()));
     return ret;
}

extern double ev_GetMaxTerminationClampPin(const EV_Pgid &);	// defined in $ms/rtls/parameters/rtls_dynamic_config.cxx

ExprValueType evGetMaxTerminationClampPin( EXPR_FUNC_ARGS )
{
     EXTRACT_EXPR_FUNC_ARGS1( pgid );
     ExprValueType ret = ev_GetMaxTerminationClampPin(EV_Pgid((int)pgid.GetValue()));
     return ret;
}

/*-------------------------------------------
	min()
  -------------------------------------------*/

static ExprValueType
evExprMin_Var( EXPR_FUNC_VARGS ) {
	
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	// Set up the local variables
	double min_value = args[0]->GetValue();

	// Search the list for minimum values
	for ( int ii=1; ii < num_args; ii++ ) {

		// See if we have an new min... if so, set the new min
		if ( args[ii]->GetValue() < min_value )
			min_value = args[ii]->GetValue();
	}

	// Return the minumum value
	return min_value;
}

static ExprValueType
evExprAbsMin_Var( EXPR_FUNC_VARGS ) {

	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	// Set up the local variables
	double real_min = args[0]->GetValue();
	double abs_min = fabs( real_min );

	// Set up the temp space
	double temp;
	double abs_temp;

	// Search the list for absolute minimum values
	for ( int ii=1; ii < num_args; ii++ ) {

		// Read in our argument and find it's absolute value
		temp = args[ii]->GetValue();
		abs_temp = fabs( temp );

		// See if we have an new abs min... if so, set the new min
		if ( abs_temp < abs_min ) {
			abs_min = abs_temp;
			real_min = temp;
		}
	}

	// Return the minimum value
	return real_min;
}

/*-------------------------------------------
	max()
  -------------------------------------------*/

static ExprValueType
evExprMax_Var( EXPR_FUNC_VARGS ) {

	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	// Set up the local variables
	double max_value = args[0]->GetValue();

	// Search the list for absolute maximum values
	for ( int ii=1; ii < num_args; ii++ ) {

		// See if we have an new max... if so, set the new max
		if ( args[ii]->GetValue() > max_value )
			max_value = args[ii]->GetValue();
	}

	// Return the maximum value
	return max_value;
}

static ExprValueType
evExprAbsMax_Var( EXPR_FUNC_VARGS ) {

	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	// Set up the local variables
	double real_max = args[0]->GetValue();
	double abs_max = fabs( real_max );

	// Set up the temp space
	double temp;
	double abs_temp;

	// Search the list for absolute maximum values
	for ( int ii=1; ii < num_args; ii++ ) {

		// Read in our argument
		temp = args[ii]->GetValue();
		abs_temp = fabs( temp );

		// See if we have an new abs max... if so, set the new max
		if ( abs_temp > abs_max ) {
			abs_max = abs_temp;
			real_max = temp;
		}
	}

	// Return the maximum value
	return real_max;
}

/*-------------------------------------------
        dlog support routines
  -------------------------------------------*/

static ExprValueType
dlog_Var ( EXPR_FUNC_VARGS ) {

	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	// Initialize our bit value
	int bit_value = 0;
	
	// Walk through the list of arguments
	for( int ii = 0; ii < num_args; ii++ ) {

		// Or the bitfield with our existing value
		bit_value |= EV_TestProg::GetDlogBitConversion( EV_FILTER_TYPE( int(args[ii]->GetValue()) ) );
	}

	// Return the bitfield
	return bit_value;
}

/*  *****************************************************************************
    GetDatalogState(boolean Enable) returns a value of TRUE if the EVX Datalog
    (Dlog) button is set to [On|Fails|Trigger], else it returns a FALSE. If its
    Enable argument resolves to FALSE, the function returns a FALSE.
    *****************************************************************************  */
static ExprValueType
expr_GetDatalogState( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( Enable );
    if ((boolean)Enable.GetValue() == TRUE) {
	// Get the OpTool EVX Dlog mode
        EV_FILTER_TYPE EVXDlogMode = EV_CURTP->GetDlogFilter();
	boolean DlogFlag = FALSE;
	switch (EVXDlogMode) {
            case EV_FILTER_OFF       : DlogFlag = FALSE;  break;
            case EV_FILTER_ON        : DlogFlag = TRUE;   break;
            case EV_FILTER_FAIL_ONLY : DlogFlag = TRUE;   break;
            case EV_FILTER_AS_TRIG   : DlogFlag = TRUE;   break;
	    default                  : break;
	}
	TR_DEBUG2(EXPR_B, BIT_17, 0, "EVX Dlog Mode is    %i:%s", EVXDlogMode, EV_Name_Trigger_Filter(EVXDlogMode));
	return DlogFlag;
    } else 
        return ExprValueType(FALSE);    // return FALSE if not Enabled
}

/*  *****************************************************************************
    GetDatalogState(boolean Enable, int dlogN) returns a value of TRUE if the 
    dlogN Enable field in the Datalog popup resolves to a setting of
    [On|Fails|Trigger], else it returns a FALSE. If the function's Enable
    argument resolves to FALSE, the function returns a FALSE.
    *****************************************************************************  */
static ExprValueType
expr_GetDatalogStateLocal( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( Enable, NthDlog );
    if ((boolean)Enable.GetValue() == TRUE) {
	// Get the specified dlogN Enable state
	EV_FILTER_TYPE NthDlogMode = EV_CURTP->GetDLogFilterValue((int)NthDlog.GetValue());
	boolean DlogFlag = FALSE;
	switch (NthDlogMode) {
            case EV_FILTER_OFF       : DlogFlag = FALSE;  break;
            case EV_FILTER_ON        : DlogFlag = TRUE;   break;
            case EV_FILTER_FAIL_ONLY : DlogFlag = TRUE;   break;
            case EV_FILTER_AS_TRIG   : DlogFlag = TRUE;   break;
	    default                  : break;
	}
	TR_DEBUG2(EXPR_B, BIT_17, 0, "dlog%-9d is Dlog:%s", (int)NthDlog.GetValue(), EV_Name_Trigger_Filter(NthDlogMode));
	return DlogFlag;
    } else 
        return ExprValueType(FALSE);    // return FALSE if not Enabled
}

/*-------------------------------------------
        ValueRange()
  -------------------------------------------*/

static ExprValueType
ValidRangeString( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( Unused, value );
    return value;
}

static boolean ValidRangeObject_ReturnType(ExprType &return_type, 
                                           token_type** param_stack, 
                                           int /*num_params*/)
{
  // there are 3 args, and the second one holds an EXPR_OBJECT_REF
  // we need to assign it to the return type so that its ev_type gets copied
  return_type = param_stack[1]->TypePtr;
  return TRUE;
}

static ExprValueType
ValidRangeObject( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( Unused, value );
    return value;
}

static ExprValueType
ValidRange( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( min, value, max );
    ExprValueType rval = value;
    if ((value.GetValue() == BAD_FLOAT_NUMBER)
        || (min.GetValue() == BAD_FLOAT_NUMBER)
        || (max.GetValue() == BAD_FLOAT_NUMBER))
    {
        rval.SetValue( BAD_FLOAT_NUMBER );
    }
    else if (value.GetValue() != TR_NO_FLOAT)
    {
        if ((min.GetValue() != TR_NO_FLOAT)
            && (value.GetValue() < min.GetValue()))
        {
            rval = min.GetValue();
        }
        else if ((max.GetValue() != TR_NO_FLOAT)
                 && (value.GetValue() > max.GetValue()))
        {
            rval = max.GetValue(); 
        }
    }
    return rval;
}


/* Special versions for arrays */
static ExprValueType
ValidRangeArrays( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( result, min, value );
    return value;
}
ExprValueType
EVP_GetParamArrayValue( EXPR_FUNC_ARGS )
{
   EXTRACT_EXPR_FUNC_ARGS4( result, value_index, param_type, param_ptr );
   int vindex = (int)value_index.GetValue();
   if ((vindex != TR_NO_INT)
       && (vindex != (double)EVO_Parameter::NO_PARAM_EXPR))
   {
      const EVO_Parameter* Parameter = param_ptr.GetParameterPtr();
      if (Parameter != NULL)
      {
         Expr* ee = Parameter->GetExpr(vindex);
         if (ee != NULL)
         {
            if (ee->NeedsEval(ev_ExprSite))
               (void)ee->GetValue(ev_ExprSite);
                
	    return ee->GetInternalValue(ev_ExprSite);
         }
      }
   }

   // This return of TR_NO_FLOAT will create an ExprValueType that also has an
   // invalid array id which is what is important in this case.
   return ExprValueType(TR_NO_FLOAT);
}

static boolean GetParamValueObject_ReturnType(ExprType &return_type, 
                                              token_type** param_stack, 
                                              int /*num_params*/)
{
  // there are 3 args, and the second one holds an EXPR_OBJECT_REF
  // we need to assign it to the return type so that its ev_type gets copied
  return_type = param_stack[1]->TypePtr;
  return TRUE;
}

ExprValueType EVP_GetParamValueObject( EXPR_FUNC_ARGS )
{
   // diana, spr113714, 5/2007
   // this is the new version of this function needed to handle EXPR_OBJECT_REF
   // which in its actual value is in the BaseSymbolPtr of ExprValueType
   // but during evaluation is temporarily in the void* in the union
   // in a manner similar to how strings are handled
   EXTRACT_EXPR_FUNC_ARGS3( value_index, dummy1, Parameter_ptr );
   ExprValueType result((void*)NULL);
   
   int vindex = (int)value_index.GetValue();
   if ((vindex != TR_NO_INT)
       && (vindex != (double)EVO_Parameter::NO_PARAM_EXPR))
   {
      const EVO_Parameter* Parameter = Parameter_ptr.GetParameterPtr();
      if (Parameter != NULL)
      {
         Expr* ee = Parameter->GetExpr(vindex);
         if (ee != NULL)
         {
            if (ee->NeedsEval(ev_ExprSite))
               (void)ee->GetValue(ev_ExprSite);

            BaseSymbol *objPtr =
              ee->GetInternalValue(ev_ExprSite).GetBaseSymbolPtr().dref();

            result.SetTempBaseSymbol(objPtr);
         }
      }
   }
   return result;
}


/*-------------------------------------------
	mean()
  -------------------------------------------*/
static ExprValueType
MeanVariable( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

    // Starting sum
    double sum_value = 0.0;

    // Walk the list and add them up
    for (int ii=0; ii < num_args; ii++ ) {
	sum_value += args[ii]->GetValue();
    }

	// Return the average
    return sum_value / double(num_args);
}

/*-------------------------------------------
	sum()
  -------------------------------------------*/
static ExprValueType
SumVariable( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

    // Start with 0;
    double sum_value = 0;

    // Walk the list and add them up
    for (int ii=0; ii < num_args; ii++ ) {
	sum_value += args[ii]->GetValue();
    }

    return sum_value;
}

/*-------------------------------------------
	range()
  -------------------------------------------*/
static ExprValueType
RangeVariable( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

    double min_value = args[0]->GetValue();
    double max_value = min_value;
    double temp;

    for (int ii=1; ii < num_args; ii++ ) {
	temp = args[ii]->GetValue();

	if( temp > max_value ) max_value = temp;
	if( temp < min_value ) min_value = temp;
    }

    return max_value - min_value;
}

/*-------------------------------------------
	pi()
  -------------------------------------------*/
static ExprValueType 
pi ( EXPR_FUNC_NOARGS )
{
#if func_table_cxx_FIX_IN_LINUX_NEXT
    return M_PI;	// Fixed, it had 3.141592654 which was 4.102070e-10 off
#else
    return 3.141592654;
#endif
}


/*-------------------------------------------
	ANSI C math libraries
  -------------------------------------------*/
 /* Need to add wrappers for math library functions to provide graceful argument checking and
    casting for the union ExprValueType */
static ExprValueType Sin ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return sin (x.GetValue());
}
static ExprValueType Cos ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return cos (x.GetValue());
}
static ExprValueType Tan ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return tan (x.GetValue());
}
static ExprValueType Asin ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return asin (x.GetValue());
}
static ExprValueType Acos ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return acos (x.GetValue());
}
static ExprValueType Atan ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return atan (x.GetValue());
}
static ExprValueType Atan2 ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( y, x );
    return atan2 (y.GetValue(), x.GetValue());
}
static ExprValueType Sinh ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return sinh (x.GetValue());
}
static ExprValueType Cosh ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return cosh (x.GetValue());
}
static ExprValueType Tanh ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return tanh (x.GetValue());
}
static ExprValueType Exp ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return exp (x.GetValue());
}
static ExprValueType Log ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return log (x.GetValue());
}
static ExprValueType Log10 ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return log10 (x.GetValue());
}
static ExprValueType Pow ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( x, y );
    return pow (x.GetValue(), y.GetValue());
}
static ExprValueType Sqrt ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return sqrt (x.GetValue());
}
static ExprValueType Ceil ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return ceil (x.GetValue());
}
static ExprValueType Floor ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return floor (x.GetValue());
}
static ExprValueType Fabs ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( x );
    return fabs (x.GetValue());
}
static ExprValueType Fmod ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( x, y );
    return fmod (x.GetValue(), y.GetValue());
}
static ExprValueType Ldexp ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( x, n );
    return ldexp (x.GetValue(), (int) n.GetValue());
}

/*frexp and modf not implemented (they return 2 results, one in a reference parameter). */


/*-------------------------------------------
	ANSI C string functioms
  -------------------------------------------*/
 /* Need to add wrappers for string library functions to provide graceful argument checking and
    casting for the union ExprValueType */
/* strcpy - not presently implemented (doesn 't make sense in the enVision paradigm) */
/* strncpy - not presently implemented (doesn 't make sense in the enVision paradigm) */
#define EXPR_BUFF_SIZE 4096

// SafeStr is for the string operations.  For instance, we don't use EV_NS
// because we might find matches etc in "(null)" etc
static inline const char *SafeStr(const char *str) {
	return ((const char *)(str ? str : ""));
}

static ExprValueType
Strcat_Var( EXPR_FUNC_VARGS ) {

	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	// Allocate a buffer
	char buffer[EXPR_BUFF_SIZE] = "";
	char *bptr = (char*) &buffer;
	buffer[EXPR_BUFF_SIZE-1] = '\0';
	const char *end_buffer = &buffer[EXPR_BUFF_SIZE-1];

	// Allocate a temp pointer
	char *temp_s = NULL;

	// Walk the list of arguments
	for( int ii=0; ii < num_args; ii++ ) {

		// Find the string
		temp_s = (char *)SafeStr( args[ii]->GetCharPtr() );

		// Do a safer string append (doesn't overflow buffer space)
		while( bptr != end_buffer && *temp_s != '\0' ) {
			*bptr++ = *temp_s++;
		}
	}

	// Submit the buffer
	return EV_Buffer::Submit( buffer );
}

/* strncat - not presently implemented */
static ExprValueType Strcmp ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( cs, ct );
    return (double) strcmp( cs.GetCharPtr(), ct.GetCharPtr() );
}

static ExprValueType Strncmp ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS3( cs, ct, n );
    return (double) strncmp( cs.GetCharPtr(), ct.GetCharPtr(), (int) n.GetValue() );
}

static ExprValueType Strchr ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( cs, c );
    return c.IsCharPtrNull() ? "" : SafeStr( strchr( cs.GetCharPtr(), *c.GetCharPtr() ) );
}

static ExprValueType Strrchr ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( cs, c );
    return c.IsCharPtrNull() ? "" : SafeStr( strrchr( cs.GetCharPtr(), *c.GetCharPtr() ) );
}

static ExprValueType Strspn ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( cs, ct );
    return (double) strspn( cs.GetCharPtr(), ct.GetCharPtr() );
}

static ExprValueType Strcspn ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( cs, ct );
    return (double) strcspn( cs.GetCharPtr(), ct.GetCharPtr() );
}

static ExprValueType Strpbrk ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( cs, ct );
    return SafeStr( strpbrk( cs.GetCharPtr(), ct.GetCharPtr() ) );
}

static ExprValueType Strstr ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( cs, ct );
    return SafeStr( strstr( cs.GetCharPtr(), ct.GetCharPtr() ) );
}

static ExprValueType Strlen ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( cs );
    return (double) ( cs.IsCharPtrNull() ? 0 : strlen (cs.GetCharPtr()) );
}

/* strerror() is not available on SunOS4.0.3 (DVO 4/2/90)
extern char*strerror(int);
static ExprValueType Strerror(const ExprValueType& cs){return strerror((int)cs.GetValue()); }
*/
static ExprValueType Strtok ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( cs, ct );
    return strtok( (NC_CHAR) cs.GetCharPtr(), ct.GetCharPtr() );
}

/*-------------------------------------------
	ANSI C standard library functioms
  -------------------------------------------*/

static ExprValueType Atof ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( s );
    return ( s.IsCharPtrNull() ? 0 : atof(s.GetCharPtr()) );
}
static ExprValueType Getenv ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS1( s );
    return SafeStr( getenv (s.GetCharPtr()) );
}
static ExprValueType GetArchName ( EXPR_FUNC_NOARGS ) {
    return SafeStr( getenv ("ARCH_NAME") );
}
static ExprValueType Rand ( EXPR_FUNC_NOARGS ) {
    return rand () & 0x7fff;
}
static ExprValueType System ( EXPR_FUNC_ARGS ) {
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, s );
        
    if (Expr::GetProcessType() == EXPR_PROC_EXEC)
	*float_reference.GetFloatPtr() = ( s.IsCharPtrNull() ? 0 : (double)system(s.GetCharPtr()));

    return *float_reference.GetFloatPtr();
}

/*-------------------------------------------
	Miscellaneous library functioms
  -------------------------------------------*/

static ExprValueType Date ( EXPR_FUNC_NOARGS ) {
    return tr_gettime ();
}



/*-------------------------------------------
	Casting functions.
  -------------------------------------------*/
// diana, 3/27 - note that I do not need to update the unsigned
// check in here to be valid only in unison because the type is
// is checking is the type that of the arg in the cast function
// call, and there will be no way for those to be unsigned except
// in a unison session because of the other checks I've added
static boolean CastValidType(const ExprType &type) {
	return ( type.HasFloatData() || type.GetType() == EXPR_INTEGER ||
                 type.GetType() == EXPR_UNSIGNED  ||
		type.GetType() == EXPR_BOOLEAN || type.GetType() == EXPR_ENUM ) ? TRUE : FALSE;
}

static ExprValueType 
l_true ( EXPR_FUNC_NOARGS )
{
    return 1.0;
}

static ExprValueType 
l_false ( EXPR_FUNC_NOARGS )
{
    return 0.0;
}

static ExprValueType 
Value ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( value );
    return value;
}

static ExprValueType 
ConvInt ( EXPR_FUNC_ARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1( from );
	ExprValueType ret;
	ret.SetValue( int( from.GetValue() ) );
	return ret;
}

static ExprValueType 
ConvUnsigned ( EXPR_FUNC_ARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1( from );
	ExprValueType ret;
        if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE)
          ret.SetValue( unsigned32( from.GetValue() ) );
        else {
          exprNewError(__FILE__, __LINE__, ERR_EVERROR, NULL, "EXPR_UNSIGNED_ILLEGAL");
    
          ret.SetValue(TR_NO_FLOAT);
        }
	return ret;
}

static ExprValueType 
ConvBool ( EXPR_FUNC_ARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1( from );
	ExprValueType ret;
	ret.SetValue( (from.GetValue() == 0.0 ? 0.0 : 1.0) );
	return ret;
}

static boolean ConvIntBool_ReturnType(ExprType &return_type, token_type** param_stack, 
                                   int /*num_params*/)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    
    // The second(last) argument corresponds to the data value that will be passed
    // to EVA_MakeArr1 and it determines the data type. The index type is integer.

    token_type* token = param_stack[0];
  
    if( CastValidType(param_stack[0]->TypePtr) )
            return TRUE;

    exprNewError(__FILE__, __LINE__, ERR_EVERROR,token, "EXPR_CONV_ILLEGAL", EV_NS(token->TypePtr.PrintType()), 
                 EV_NS(return_type.PrintType()));

    return FALSE;
}

static boolean ConvUnsigned_ReturnType(ExprType &return_type, token_type** param_stack, 
                                       int num_params)
{
  boolean status = FALSE;
  if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE)
    status = ConvIntBool_ReturnType(return_type, param_stack, num_params);
  else
    exprNewError(__FILE__, __LINE__, ERR_EVERROR, NULL, "EXPR_UNSIGNED_ILLEGAL");

  return status;
}

static ExprValueType 
Cast ( EXPR_FUNC_ARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1( from );
	return from;
}

static ExprValueType 
CastInt ( EXPR_FUNC_ARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1( from );
	ExprValueType ret;
	ret.SetValue( int( from.GetValue() ) );
	return ret;
}

static ExprValueType 
CastBool ( EXPR_FUNC_ARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1( from );
	ExprValueType ret;
	ret.SetValue( (from.GetValue() == 0.0 ? 0.0 : 1.0) );
	return ret;
}

static boolean Cast_ReturnType(ExprType &/*return_type*/, token_type** param_stack, 
                                   int /*num_params*/)
{
    token_type* token  = param_stack[0];         
    ExprType&   type   = token->TypePtr;

    token_type* token1 = param_stack[1];
    ExprType&   type1  = token1->TypePtr;

    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    
    // The second(last) argument corresponds to the data value that will be passed
    // to EVA_MakeArr1 and it determines the data type. The index type is integer.

    if( type.GetType() == type1.GetType() )
            return TRUE;

    if( CastValidType(type) && CastValidType(type1) )
            return TRUE;

    exprNewError(__FILE__, __LINE__, ERR_EVERROR,token, "EXPR_CAST_ILLEGAL", EV_NS(type1.PrintType()), 
                 EV_NS(token->TypePtr.PrintType()));
    return FALSE;
}

static boolean Cast_Quiet_ReturnType(ExprType &/*return_type*/, token_type** param_stack, 
                                   int /*num_params*/)
{
    ExprType&   type   = param_stack[0]->TypePtr;
    ExprType&   type1  = param_stack[1]->TypePtr;

    if( type.GetType() == type1.GetType()) 
            return TRUE;

    if( CastValidType(type) && CastValidType(type1) )
            return TRUE;
        
    return FALSE;
}

// bayer LTXun24448 - We have to do this instead of normal type checking because scalars can be ints
// at parse time according to normal type checking.
static boolean CastInt_Quiet_ReturnType(ExprType &return_type, token_type** param_stack, 
                                   int num_params)
{
    // Be sure the last argument is an integer type

    if( param_stack[0]->TypePtr.GetType() != EXPR_INTEGER )
            return FALSE;
    
    // Otherwise, do what we'd normally do
    return Cast_Quiet_ReturnType( return_type, param_stack, num_params );
}

static ExprValueType 
Skip ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( good );
    return good;
}

static ExprValueType
test_value( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( a, b, c );
    return ((a.GetValue() >= b.GetValue()) && (a.GetValue() <= c.GetValue())) ? 1.0 : 0.0; 
}

static ExprValueType
ptoi( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( pgid );
    return pgid;
}

static ExprValueType
etoi( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( enumval );
    return enumval;
}

static ExprValueType
scalar( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( sval );
    return sval;
}


/*-------------------------------------------
	Counter functions.
  -------------------------------------------*/
 /* Want the counters to change only when these functions are invoked from in
	the Ghost, but not in the tools. The if (Expr::GetProcessType()) serves this purpose. */

static boolean
validate_counter( int counter )
{
    if( (counter <0) || (counter > EV_CURTP->GetMaxCounterIndex()) ){
	return FALSE;
    }
    return TRUE;
}


static ExprValueType
SetCounter( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( float_reference, counter, value );

    int counter_index = (int) counter.GetValue();
    if ( validate_counter(counter_index) ){
	if (Expr::GetProcessType() == EXPR_PROC_EXEC)
	    EV_CURTP->SetCounter(counter_index, (int) value.GetValue() );
	if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT ))
	    *float_reference.GetFloatPtr() = EV_CURTP->GetCounter(counter_index);
	return *float_reference.GetFloatPtr();
    }

    tr_argOutOfRange(__FILE__, __LINE__, ERR_EVERROR,"SetCounter", counter_index, EV_CURTP->GetMaxCounterIndex());
      
    return 0.0;
};

static ExprValueType
GetCounter( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, counter );

    int counter_index = (int) counter.GetValue();
    if(validate_counter(counter_index)){
	if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT ) )
	    *float_reference.GetFloatPtr() = EV_CURTP->GetCounter(counter_index);
	return *float_reference.GetFloatPtr();
    }
      
    tr_argOutOfRange(__FILE__, __LINE__, ERR_EVERROR,"GetCounter", counter_index, EV_CURTP->GetMaxCounterIndex());

    return 0.0;
};

static ExprValueType
IncCounter( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, counter );

    int counter_index = (int) counter.GetValue();
    if(validate_counter(counter_index)){
	if ( Expr::GetProcessType() == EXPR_PROC_EXEC )
	    EV_CURTP->IncCounter(counter_index, 1);
	if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT ))
	    *float_reference.GetFloatPtr() = EV_CURTP->GetCounter(counter_index);
	return *float_reference.GetFloatPtr();
    }
      
    tr_argOutOfRange(__FILE__, __LINE__, ERR_EVERROR,"IncCounter", counter_index, EV_CURTP->GetMaxCounterIndex());
      
    return 0.0;
};

static ExprValueType
DecCounter( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, counter );

    int counter_index = (int) counter.GetValue();
    if(validate_counter(counter_index)){
	if ( Expr::GetProcessType() == EXPR_PROC_EXEC )
	    EV_CURTP->IncCounter(counter_index, -1);
	if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT ))
	    *float_reference.GetFloatPtr() = EV_CURTP->GetCounter(counter_index);
	return *float_reference.GetFloatPtr();
    }
      
    tr_argOutOfRange(__FILE__, __LINE__, ERR_EVERROR,"DecCounter", counter_index, EV_CURTP->GetMaxCounterIndex());
      
    return 0.0;
};

static ExprValueType
ResetCounter( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, counter );

    int counter_index = (int) counter.GetValue();
    if(validate_counter(counter_index)){
	if ( Expr::GetProcessType() == EXPR_PROC_EXEC )
	    EV_CURTP->SetCounter(counter_index, 0 );
	if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT ))
	    *float_reference.GetFloatPtr() = EV_CURTP->GetCounter(counter_index);
	return *float_reference.GetFloatPtr();
    }
      
    tr_argOutOfRange(__FILE__, __LINE__, ERR_EVERROR,"ResetCounter", counter_index, EV_CURTP->GetMaxCounterIndex());
      
    return 0.0;
};

static ExprValueType
Loop( EXPR_FUNC_ARGS )
/* Use as a loop controller. Normally returns FALSE, returns TRUE, once every
	num_loops calls. (i.e. if num_loops is 3, successive calls (assuming inital value
	of the counter is 0) would be TRUE, TRUE, FALSE, TRUE, TRUE, FALSE.
	Uses the value in the float_reference (which lives in the RPN of the expression)
	as the counter. The value is incremented each call, when it equals num_loops,
	the value is reset to 0, and FALSE is returned. Otherwise (0 < reference < num_loops)
	TRUE is returned.
 */
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, num_loops );

    if ( Expr::GetProcessType() == EXPR_PROC_EXEC ) {
	if ( *float_reference.GetFloatPtr() == TR_NO_FLOAT )
	    *float_reference.GetFloatPtr() = 0.0;
	if ( *float_reference.GetFloatPtr() < 0.0 )
	    *float_reference.GetFloatPtr() = 0.0;
	if ( *float_reference.GetFloatPtr() >= num_loops.GetValue() )
	    *float_reference.GetFloatPtr() = 0.0;
	*float_reference.GetFloatPtr() += 1.0;
    }
    if ( *float_reference.GetFloatPtr() == num_loops.GetValue() )
	return 0.0;	/* FALSE */
    else
	return 1.0;	/* TRUE */
};

static ExprValueType
Valid_func( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( value );

    if( ExprStackFrame::StatusAbortEval() || value.GetValue() == TR_NO_FLOAT ||
	    value.GetValue() == BAD_FLOAT_NUMBER || value.GetValue() == TR_NO_INT ) {
	return 0.0;	/* FALSE */
    }

    return 1.0;		/* TRUE */
};

/*-------------------------------------------
	Timer functions.
  -------------------------------------------*/
static ExprValueType
GetTime( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( float_reference );
    if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT) )
	*float_reference.GetFloatPtr() = ev_GetTime();
    return *float_reference.GetFloatPtr();
};

static ExprValueType
TimerToDate( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( time );
    return ev_GetTime(time.GetValue());
};

static boolean
validate_timer_index( int index )
{
    if( (index <0) || (index > EV_CURTP->GetMaxTimerIndex()) ){
	return FALSE;
    }
    return TRUE;
};

static ExprValueType
ResetTimer_Var( EXPR_FUNC_VARGS ) {
	EXTRACT_EXPR_FUNC_ARGS1_VA( float_reference, NumberOfArgs, args );
	
	// Walk through the args
	for ( int ii=0; ii < NumberOfArgs; ii++ ) {

		// Get the floating point value out of the argument
		int timer_index = int(args[ii]->GetValue());

		// Make sure all is well, if so... reset the timer
		if ( validate_timer_index(timer_index) ) {
			if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT) ) {
				// Start the corresponding timer
				EV_CURTP->StartTimer(timer_index);

				// Set the time back into the hidden reference
				*float_reference.GetFloatPtr() = ev_GetTime();
			}
		} else { 
			tr_argOutOfRange(__FILE__, __LINE__, ERR_EVERROR,"ResetTimer", timer_index, EV_CURTP->GetMaxTimerIndex());
		}
	}

	// Return the hidden reference
	return *float_reference.GetFloatPtr();
};

static ExprValueType
ReadTimer( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, index );
    int timer_index = (int) index.GetValue();
    if(validate_timer_index(timer_index)){
	if ( (Expr::GetProcessType() == EXPR_PROC_EXEC) || (*float_reference.GetFloatPtr() == TR_NO_FLOAT) )
	    *float_reference.GetFloatPtr() = EV_CURTP->ReadTimer(timer_index);
    }

    else tr_argOutOfRange(__FILE__, __LINE__, ERR_EVERROR,"ReadTimer", timer_index, EV_CURTP->GetMaxTimerIndex());

    return *float_reference.GetFloatPtr();
};

/*-------------------------------------------
	Bit-wise functions.
  -------------------------------------------*/
static ExprValueType 
Bit ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( which );
#if func_table_cxx_FIX_IN_LINUX_NEXT
    unsigned value = 1 << unsigned( which.GetValue() );				// Fixed - cast of GetValue() had int instead of unsigned which broke operations when bit 31 is high
#else
    unsigned value = 1 << int( which.GetValue() );
#endif
    return double(value);
};

static ExprValueType 
BitAnd ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( aa, bb );
#if func_table_cxx_FIX_IN_LINUX_NEXT
    unsigned value = unsigned(aa.GetValue()) & unsigned(bb.GetValue());		// Fixed - two casts of GetValue() had int instead of unsigned which broke operations when bit 31 is high
#else
    unsigned value = int(aa.GetValue()) & int(bb.GetValue());
#endif
    return double(value);
};

static ExprValueType 
BitOr ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( aa, bb );
#if func_table_cxx_FIX_IN_LINUX_NEXT
    unsigned value = unsigned(aa.GetValue()) | unsigned(bb.GetValue());		// Fixed - two casts of GetValue() had int instead of unsigned which broke operations when bit 31 is high
#else
    unsigned value = int(aa.GetValue()) | int(bb.GetValue());
#endif
    return double(value);
};

static ExprValueType 
BitXor ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( aa, bb );
#if func_table_cxx_FIX_IN_LINUX_NEXT
    unsigned value = unsigned(aa.GetValue()) ^ unsigned(bb.GetValue());		// Fixed - two casts of GetValue() had int instead of unsigned which broke operations when bit 31 is high
#else
    unsigned value = int(aa.GetValue()) ^ int(bb.GetValue());
#endif
    return double(value);
};

static ExprValueType 
BitComplement ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( aa );
#if func_table_cxx_FIX_IN_LINUX_NEXT
    unsigned value = ~unsigned(aa.GetValue());					// Fixed - cast of GetValue() had int instead of unsigned which broke operations when bit 31 is high
#else
    unsigned value = ~int(aa.GetValue());
#endif
    return double(value);
};

/*-------------------------------------------
	Pattern label functions.
  -------------------------------------------*/
static ExprValueType
PL_Cycles1( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( label );
    EV_Plid id(int(label.GetValue()));
    return id.Cycles();
};

static ExprValueType
PL_Cycles2( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( label1, label2 );
    EV_Plid id1(int(label1.GetValue()));
    EV_Plid id2(int(label2.GetValue()));
    return id1.Cycles() - id2.Cycles();
};

static ExprValueType
PL_RptCount( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( label );
    EV_Plid id(int(label.GetValue()));
    return id.RepCount();
};

static ExprValueType
PL_Vector( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( label );
    EV_Plid id(int(label.GetValue()));
    return id.Vector();
};

static ExprValueType
PL_LabelOffset( EXPR_FUNC_NOARGS )
{
#ifdef NEVER
    EV_Plid id(int(label.GetValue()));
    return id.LabelOffset();
#else
    return 0;
#endif
};

static ExprValueType
PL_LabelName( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( label );
    EV_Plid id(int(label.GetValue()));
    return id.LabelName();
};

static ExprValueType
PL_Pid( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( label );
    EV_Plid id(int(label.GetValue()));
    return id.Pid();
};

static ExprValueType
PL_PatName( EXPR_FUNC_NOARGS )
{
#ifdef NEVER
    EV_Plid id(int(label.GetValue()));
    return id.PatName();
#else
    return (char *)NULL;
#endif
};

static ExprValueType
PL_SuperPatName( EXPR_FUNC_NOARGS )
{
#ifdef NEVER
    EV_Plid id(int(label.GetValue()));
    return id.SuperPatName();
#else
    return (char *)NULL;
#endif
};

static ExprValueType
PL_PatObjName( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( label );
    EV_Plid id(int(label.GetValue()));
    return id.PatObjName();
};

/*-------------------------------------------
	TestId functions.
  -------------------------------------------*/
static ExprValueType
TestIdInt( EXPR_FUNC_NOARGS )
{
    return EV_CURTP -> GetTestIdInt();
};

static ExprValueType
TestIdString( EXPR_FUNC_NOARGS )
{
    return EV_CURTP -> GetTestId();
};

static ExprValueType
MajorIdInt( EXPR_FUNC_NOARGS )
{
    return EV_CURTP -> GetMajorIdInt();
};

static ExprValueType
MajorIdString( EXPR_FUNC_NOARGS )
{
    return EV_CURTP -> GetMajorId();
};

static ExprValueType
MinorIdInt( EXPR_FUNC_NOARGS )
{
    return EV_CURTP -> GetMinorIdInt();
};

static ExprValueType
MinorIdString( EXPR_FUNC_NOARGS )
{
    return EV_CURTP -> GetMinorId();
};

static ExprValueType
MajorIdType( EXPR_FUNC_NOARGS )
{
    return boolean ( EV_CURTP -> GetMajorIdType() == ev_TestId::IsString );
};

static ExprValueType
MinorIdType( EXPR_FUNC_NOARGS )
{
#if func_table_cxx_FIX_IN_LINUX_NEXT
    return boolean ( EV_CURTP -> GetMinorIdType() == ev_TestId::IsString );	// Fixed - Had GetMinorIdInt which is just wrong
#else
    return boolean ( EV_CURTP -> GetMinorIdInt() == ev_TestId::IsString );
#endif
};

static ExprValueType
FailingMinorId( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( float_reference );

#if defined(PHASE_EXEC_LIB)
    EVO_FlowNode* node = ev_RunTime.GetEVOFlowNode();
    if (node != NULL)
    {
        *float_reference.GetFloatPtr() = node->GetFailingMinorID(ev_ExprSite);
    }
    else
        *float_reference.GetFloatPtr() = 0.0;
#else
    *float_reference.GetFloatPtr() = 0.0;
#endif
    return *float_reference.GetFloatPtr();
}

static ExprValueType
SerialNumber( EXPR_FUNC_NOARGS )
{
    if(ev_ExprSite <= 0)
	return EV_CURTP -> GetCurSerial();
    return EV_CURTP -> GetCurSerial(ev_ExprSite);
}

static ExprValueType
GetTesterName( EXPR_FUNC_NOARGS )
{
    return EV_CURTP->GetTesterType();
}

static ExprValueType
BuildId( EXPR_FUNC_NOARGS )
{
    return ev_GetBuildId();
}

static ExprValueType
LibraryRevision( EXPR_FUNC_NOARGS )
{
    extern const char* ev_GetLibraryRevision();
    return ev_GetLibraryRevision();
}

static ExprValueType
TargetRoot( EXPR_FUNC_NOARGS )
{
    return ev_GetTargetRoot();
}


/*-------------------------------------------
		XStuff
  -------------------------------------------*/
static ExprValueType
ev_XGetWindowId( EXPR_FUNC_NOARGS )
{
    return double (WindowID);
}


static ExprValueType
ev_XUnmapWindow1( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( window_id );
    return (double) XUnmapWindow(DisplayP, int(window_id.GetValue()));
}

static ExprValueType
ev_XUnmapWindow0( EXPR_FUNC_NOARGS )
{
    return (double) XUnmapWindow(DisplayP, WindowID);
}

static ExprValueType
ev_XMapWindow1( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( window_id );
    return (double) XMapWindow(DisplayP, int(window_id.GetValue()));
}

static ExprValueType
ev_XMapWindow0( EXPR_FUNC_NOARGS )
{
    return (double) XMapWindow(DisplayP, WindowID);
}

static ExprValueType
ev_XUnmapSubwindows1( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( window_id );
    return (double) XUnmapSubwindows(DisplayP, int(window_id.GetValue()));
}

static ExprValueType
ev_XUnmapSubwindows0( EXPR_FUNC_NOARGS )
{
    return (double) XUnmapSubwindows(DisplayP, WindowID);
}

static ExprValueType
ev_XMapSubwindows1( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( window_id );
    return (double) XMapSubwindows(DisplayP, int(window_id.GetValue()));
}

static ExprValueType
ev_XMapSubwindows0( EXPR_FUNC_NOARGS )
{
    return (double) XMapSubwindows(DisplayP, WindowID);
}

static ExprValueType
ev_XSelectInput1( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( window_id );
    return (double) XSelectInput(DisplayP, int(window_id.GetValue()), ~0 & ~(ButtonPressMask | ButtonReleaseMask));
}

static ExprValueType
ev_XSelectInput0( EXPR_FUNC_NOARGS )
{
    return (double) XSelectInput(DisplayP, WindowID, ~0 & ~(ButtonPressMask | ButtonReleaseMask));
}

static ExprValueType
ev_XSetPointerMapping( EXPR_FUNC_NOARGS )
{
    unsigned char map[300];
    int result = XGetPointerMapping(DisplayP, map, 300);
    for (int ii=0; ii< result; ii++)
	map[ii] = 0;
    return (double) XSetPointerMapping(DisplayP, map, result );
}

#include <dlfcn.h>
static ExprValueType
ev_DLCall ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( lib_name, entry );
    const char *library_name = lib_name.GetCharPtr();
    if (library_name && (*library_name == '\0'))
	library_name = NULL;
    const char *entry_point = entry.GetCharPtr();

    void *library_handle = dlopen (library_name, RTLD_LAZY);
    if (library_handle == NULL)
	return FALSE;

    void (*function_pointer) ();
    function_pointer = (void (*) ()) dlsym (library_handle, entry_point);
    if (function_pointer == NULL)
	return FALSE;
    (*function_pointer) ();
    dlclose (library_handle);
    return TRUE;
}

static ExprValueType
Mandelbrot( EXPR_FUNC_ARGS )
			// Given a number in the complex plane, determine if it
			// is a member of the mandelbrot set. This is
			// particularly useful for testing the zooming features
			// of the plot object (not yet implemented).
{
    EXTRACT_EXPR_FUNC_ARGS3( X, Y, Iter );
    double R  = 0.0;
    double I  = 0.0;
    double Xn = 0.0;
    double Yn = 0.0;
    int iter  = (int)Iter.GetValue(); 
    int ii = 0;
    for (ii = 0; ii < iter; ii++)
    {
	Xn = (R*R) - (I*I) + X.GetValue();
	Yn = 2*R*I + Y.GetValue();
	if ((Xn*Xn) + (Yn*Yn) > 4.0)
			// If the distance from the origin is more than 2.0,
			// then the point diverges and is not a member of the
			// set. 
	    break;
	R = Xn;
	I = Yn; 
    }
    return ii;
}

/*-------------------------------------------
	Miscellaneous functions.
  -------------------------------------------*/


static ExprValueType TrNoFloat(TR_NO_FLOAT);	// Put the value in memory - so I can take its address.


static ExprValueType 
If ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( condition, result1, result2 );
    return condition.GetValue() != 0.0 ? result1.GetValue() : result2.GetValue();
}

static ExprValueType
Select( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1_VA( index, NumberOfParameters, values );
	int Index = int ( index.GetValue() );

	if ( (Index <= 0) || (Index > NumberOfParameters) ) {
		return TrNoFloat;
	} else {
		return *values[Index-1];
	}
}

static ExprValueType
SelectX( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS2_VA( index, other_value, NumberOfParameters, values );
	int Index = int ( index.GetValue() );

	if ( (Index <= 0) || (Index > NumberOfParameters) ) {
		return other_value;
	} else {
		return *values[Index-1];
	}
}

static ExprValueType
Switch ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

    TR_DEBUG2 (EXPR_B, BIT_16, 0, "Switch(), NumberOfParameters=%d, MaxIndex=%d",
	       num_args / 2, num_args );

    for (int index = 0; index <= num_args; index+=2 ) {
		TR_DEBUG4 (EXPR_B, BIT_17, 0, "In Switch(), bools[%d]=%08x, values[%d]=%08x", index/2, args[index], index/2, args[index+1]);
		TR_DEBUG2 (EXPR_B, BIT_17, 0, "In Switch(), bools[%d]->f=%g", index/2, args[index]->GetValue() );
		if( args[index]->GetValue() != 0.0)
			return *args[index+1];
    }

    // HELP - should there be an error message here?
    return TrNoFloat;
}

static ExprValueType
pin_to_group ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( pgid, value );
    ev_PG_Union_Equals( (int)pgid.GetValue(), (int)value.GetValue() );
    return pgid;
}

static ExprValueType
NumPins ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( pgid );
    return EV_Pgid((int)pgid.GetValue()).NumPins();
}

static ExprValueType
PinSelect ( EXPR_FUNC_ARGS )
{
   EXTRACT_EXPR_FUNC_ARGS3( return_pgid, pgid, index );
   return_pgid.SetValue( TR_NULL_PIN );
   EV_Pgid group((int)pgid.GetValue());
   if (group.Valid() == TRUE)
   {
      if (group.IsGroup() == TRUE)
      {
         EV_PinGroupData* data = ev_PG_Get_Group_Data((int)group); 
         if (((int)index.GetValue() >= 0) && ((int)index.GetValue() < data->NumOfPins()))
         {
            int *array    = data->GetPinArray();
            return_pgid.SetValue( array[(int)index.GetValue()] );
         }
      }
      else if (group.IsPin())
      {
         if ((int)index.GetValue() == 0)
            return_pgid.SetValue( (double)group );
      }
   }
      
   return return_pgid.GetValue();
}

static ExprValueType
ConnectionTo ( EXPR_FUNC_ARGS )
{
   EXTRACT_EXPR_FUNC_ARGS3( return_pgid, flavor, pgid );
   return_pgid.SetValue( TR_NULL_PIN );
   EV_Pgid group((int)pgid.GetValue());
   if ((!flavor.IsCharPtrNull()) && (strlen (flavor.GetCharPtr()) > 0) && group.Valid ()) {
	int num_pins = 0;
	int *pins = group.GetPinList (num_pins);
	if (num_pins > 0) {
	    boolean TransDone = FALSE;
	    int *pin_buff = (int *) alloca (num_pins * sizeof (int));
   	    int ii = 0;
	    for (ii = 0; ii < num_pins; ii++) {
		pin_buff[ii] = pins[ii];
                PackagePin *PP = EV_CURTP -> GetPackagePin (pins[ii]);
                if (PP != NULL) {
                    int num_conn = PP -> GetNumConnections ();
                    for (int conn = 0; conn < num_conn; conn++) {
                        Connection *Conn = PP -> GetConnection (conn);
                        if (Conn != NULL) {
                            const char *name = Conn -> GetName ();
                            if ((name != NULL) && (strcmp (name, flavor.GetCharPtr()) == 0)) {
                                int Cpin = Conn -> GetPgid ();
                                if (Cpin != pin_buff[ii]) {
                                    pin_buff[ii] = Cpin;
                                    TransDone = TRUE;
                                }
                            }
                        }
                    }
                }
	    }
	    if (TransDone) {
		EV_Pgid temp;
		temp.Allocate ();
		for (ii = 0; ii < num_pins; ii++)
		    temp += EV_Pgid (pin_buff[ii]);
		return_pgid.SetValue( temp );
	    }
	    else
		return_pgid = pgid;
	}
   }
   return return_pgid;
}

static ExprValueType
NonNullPins ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
				/* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
		ev_RTLS_pin_type pin_type = temp.GetPinType ();
		if (pin_type != NULL_PIN)
		    RemPins[NumRemPins++] = pins[ii];
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1) {
	    ret.SetValue( RemPins[0] );
	    return_pgid.SetValue( RemPins[0] );
	}
    }
    return ret;
}

static ExprValueType
DigitalPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
				/* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
			if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
			    good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    if (IS_DIG_CHAN(t_pin)) {
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
			if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
			    good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}

static ExprValueType
Pair16DigitalPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
				/* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
        for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
		    int t_pin_pair = ((t_pin / 16) % 2) ? (t_pin - 16) : (t_pin + 16); 
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
             int Res_pair = UtlResourceManager->GetLegacyResourceType( t_pin_pair );
			if (((Res != EVc_LogicPin) && (Res !=  EVc_HighSpeedPin ))|| ((Res_pair != EVc_LogicPin) && (Res_pair != EVc_HighSpeedPin)))
			    good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    int t_pin_pair = ((t_pin / 16) % 2) ? (t_pin - 16) : (t_pin + 16); 
		    if ((IS_DIG_CHAN(t_pin)) && (IS_DIG_CHAN(t_pin_pair))) {
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
             int Res_pair = UtlResourceManager->GetLegacyResourceType( t_pin_pair );
			if (((Res != EVc_LogicPin) && (Res !=  EVc_HighSpeedPin ))|| ((Res_pair != EVc_LogicPin) && (Res_pair != EVc_HighSpeedPin)))
			    good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}

static ExprValueType
Pair64DigitalPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
				/* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
		    int t_pin_pair = ((t_pin / 64) % 2) ? (t_pin - 64) : (t_pin + 64); 
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
             int Res_pair = UtlResourceManager->GetLegacyResourceType( t_pin_pair );
			if (((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin)) || ((Res_pair != EVc_LogicPin) && (Res_pair != EVc_HighSpeedPin)))
			    good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    int t_pin_pair = ((t_pin / 64) % 2) ? (t_pin - 64) : (t_pin + 64); 
		    if ((IS_DIG_CHAN(t_pin)) && (IS_DIG_CHAN(t_pin_pair))) {
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
             int Res_pair = UtlResourceManager->GetLegacyResourceType( t_pin_pair );
			if (((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin)) || ((Res_pair != EVc_LogicPin) && (Res_pair != EVc_HighSpeedPin)))
			    good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}

static ExprValueType
PPMUPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
				/* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
			if ((Res != EVc_LogicPin) && (Res != EVc_SerDesLoopBack) && (Res != EVc_HiddenLogicPin) && (Res != EVc_HighSpeedPin))
			    good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    if (IS_DIG_CHAN(t_pin)) {
             int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
			if ((Res != EVc_LogicPin) && (Res != EVc_SerDesLoopBack) && (Res != EVc_HiddenLogicPin) && (Res != EVc_HighSpeedPin))
			    good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}

static ExprValueType
PECFX_DigitalPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
        /* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;
                       else {
                          int fx_chan = temp.GetTCNum(Sites[site]);
                          if (!IS_DIG_CHAN(fx_chan) || (ev_ts->UserConfig.FX_BoardChan_Map[fx_chan] != EVb_PECFX))
                             good = FALSE;
                       }
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    if (IS_DIG_CHAN(t_pin)) {
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;

                       if (ev_ts->UserConfig.FX_BoardChan_Map[t_pin] != EVb_PECFX)
                          good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}  //PECFX_DigitalPinsOf

static ExprValueType
PECFX2_DigitalPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
        /* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;
                       else {
                          int fx_chan = temp.GetTCNum(Sites[site]);
                          if (!IS_DIG_CHAN(fx_chan) || (ev_ts->UserConfig.FX_BoardChan_Map[fx_chan] != EVb_PECFX2))
                             good = FALSE;
                       }
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    if (IS_DIG_CHAN(t_pin)) {
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;

                       if (ev_ts->UserConfig.FX_BoardChan_Map[t_pin] != EVb_PECFX2)
                          good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}  //PECFX2_DigitalPinsOf

static ExprValueType
PECHS_DigitalPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
        /* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;
                       else {
                          int fx_chan = temp.GetTCNum(Sites[site]);
                          if (!IS_DIG_CHAN(fx_chan) || (ev_ts->UserConfig.FX_BoardChan_Map[fx_chan] != EVb_PECHS))
                             good = FALSE;
                       }
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    if (IS_DIG_CHAN(t_pin)) {
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;

                       if (ev_ts->UserConfig.FX_BoardChan_Map[t_pin] != EVb_PECHS)
                          good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}

static ExprValueType
PECHV_DigitalPinsOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, user_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid in_pgid = (int) user_pgid.GetValue();
    if (in_pgid.Valid ()) {
	int Sites[ev_MaxSite + 1];
	int NSites = 0;
	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	int site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
	int RemPins[MAX_PINS];
	int NumRemPins = 0;
	int npins = 0;
	int *pins = in_pgid.GetPinList (npins);
        /* Go through the pins and get everything that is not of NullPin type */
        int ii = 0;
        UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    EV_Pgid temp = pins[ii];
	    if (temp.Valid ()) {
#if func_table_cxx_FIX_IN_LINUX_NEXT
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCResource(Sites[site]);	// Fixed - GAB project changed resource from GetTCNum to GetTCResource as they are now different
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;
                       else {
                          int fx_chan = temp.GetTCNum(Sites[site]);
                          if (!IS_DIG_CHAN(fx_chan) || (ev_ts->UserConfig.FX_BoardChan_Map[fx_chan] != EVb_PECFXHV))
                             good = FALSE;
                       }
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#else
		boolean good = TRUE;
		for (site = 0; site < NSites; site++) {
		    int t_pin = temp.GetTCNum(Sites[site]);
		    if (IS_DIG_CHAN(t_pin)) {
                       int Res = UtlResourceManager->GetLegacyResourceType( t_pin );
                       if ((Res != EVc_LogicPin) && (Res != EVc_HighSpeedPin ))
                          good = FALSE;

                       if (ev_ts->UserConfig.FX_BoardChan_Map[t_pin] != EVb_PECFXHV)
                          good = FALSE;
		    }
		    else
			good = FALSE;
		}
		if (good)
		    RemPins[NumRemPins++] = pins[ii];
#endif
	    }
	}
	if (NumRemPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumRemPins; ii++)
	    	temp += EV_Pgid (RemPins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_DutBoard);

	    ret.SetValue( temp );
	}
	else if (NumRemPins == 1)
	    ret.SetValue( RemPins[0] );
      }
    return ret;
}  //PECHV_DigitalPinsOf

static ExprValueType
evPinGroupOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, in_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid pgid = (int) in_pgid.GetValue();
    if (pgid.Valid ()) {
	if (pgid.IsPin()) {
	    EV_Pgid pgid2 = (int)return_pgid.GetValue();
	    if (pgid2.IsGroup())
		pgid2.Clear();
	    else
		pgid2.Allocate();
	    pgid2 += pgid;	
	    ev_PG_SetFlag ((int) pgid2, EVP_PG_ExprDef);
	    ret.SetValue(pgid2);
	}
	else
	   ret = in_pgid;
    }
    return ret;
}

static ExprValueType
Configured ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( return_pgid, in_pgid );
    ExprValueType ret = TR_NULL_PIN;
    EV_Pgid pgid = (int) in_pgid.GetValue();
    if (pgid.Valid ()) {
    	int Pins[MAX_PINS];
	int NumPins = 0;
        ev_SiteIterator Iter (&EV_CURTP->GetLoadedSites ());
	int npins = 0;
	int *pins = pgid.GetPinList (npins);
	int ii = 0;
   UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < npins; ii++) {
	    boolean Found = TRUE;
	    EV_Pgid pin_pgid = pins[ii];
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		int res = pin_pgid.GetTCNum (site);
      if( UtlResourceManager->GetLegacyResourceType( res ) == EVc_NoPinResource ) {
		    Found = FALSE;
		    break;
	    	}
	    }
	    if (Found)
		Pins[NumPins++] = pins[ii];
	}
    	if (NumPins == 1)
	    ret.SetValue( Pins[0] );
    	else if (NumPins > 1) {
	    EV_Pgid temp = (int) return_pgid.GetValue();
	    if (temp.Valid () == FALSE)
	    	temp.Allocate ();
	    else
	    	temp.Clear ();
	    for (ii = 0; ii < NumPins; ii++)
	    	temp += EV_Pgid (Pins[ii]);
	    ev_PG_SetFlag ((int) temp, EVP_PG_Config);
	    ret.SetValue( temp );
    	}
    }
    return ret;
}

static ExprValueType
PinOfChannel ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( return_pgid, start, stop );
    ExprValueType ret = TR_NULL_PIN;
    int Start = (int) start.GetValue();
    int Stop = (int) stop.GetValue();
    int Pins[MAX_PINS];
    int NumPins = 0;
    Loadboard *LB = (Loadboard *) EV_CURTP -> GetActiveLoadboard ();
    if (LB == NULL) {
	BaseSymbol *LBPtr = NULL;
	if (EV_GetObjectPtrList (&LBPtr, 1, EV_LOADBOARD, NULL, TRUE)) {
	    LB = (Loadboard *) LBPtr;
	    EV_CURTP -> SetActiveLoadboard (LB);
	}
    }
    if (LB != NULL) {
        ev_SiteIterator Iter (&EV_CURTP->GetLoadedSites ());
	int NumPP = LB -> NumOfPins ();
	int ii = 0; 
   UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < NumPP; ii++) {
	    PackagePin *pp = LB -> GetPin (ii);
	    if (pp != NULL) {
        	int num_connections = pp -> GetNumConnections ();
        	for (int cnum = 0; cnum < num_connections; cnum++) {
            	    Connection *Conn = pp -> GetConnection (cnum);
            	    if (Conn != NULL) {
			boolean Found = TRUE;
                    	for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                    	    int t_pin = (Conn->GetMaxTCSite () == 1) ? Conn->GetTC (1) : Conn->GetTC (site);
			    t_pin = evX_ActualTesterResource(ev_TesterResource(t_pin));
			    if ((t_pin < Start) || (t_pin > Stop) ||
                 ( UtlResourceManager->GetLegacyResourceType( t_pin )  == EVc_NoPinResource)) {
				Found = FALSE;
				break;
			    }
			}
			if (Found) {
			    int pin_num = Conn -> GetPgid ();
			    if (EV_Pgid (pin_num).Valid ())
				Pins[NumPins++] = pin_num;
			}
		    }
		}
	    }
	}
    }
    if (NumPins == 1)
	ret.SetValue( Pins[0] );
    else if (NumPins > 1) {
	EV_Pgid temp = (int) return_pgid.GetValue();
	if (temp.Valid () == FALSE)
	    temp.Allocate ();
	else
	    temp.Clear ();
	for (int ii = 0; ii < NumPins; ii++)
	    temp += EV_Pgid (Pins[ii]);
	ev_PG_SetFlag ((int) temp, EVP_PG_Config);
	ret.SetValue( temp );
    }
    return ret;
}


static ExprValueType
EvenChannelOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( return_pgid, start, stop );
    ExprValueType ret = TR_NULL_PIN;
    int Start = (int) start.GetValue();
    int Stop = (int) stop.GetValue();
    int Pins[MAX_PINS];
    int NumPins = 0;
    Loadboard *LB = (Loadboard *) EV_CURTP -> GetActiveLoadboard ();
    if (LB == NULL) {
	BaseSymbol *LBPtr = NULL;
	if (EV_GetObjectPtrList (&LBPtr, 1, EV_LOADBOARD, NULL, TRUE)) {
	    LB = (Loadboard *) LBPtr;
	    EV_CURTP -> SetActiveLoadboard (LB);
	}
    }
    if (LB != NULL) {
        ev_SiteIterator Iter (&EV_CURTP->GetLoadedSites ());
	int NumPP = LB -> NumOfPins ();
	int ii = 0; 
   UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < NumPP; ii++) {
	    PackagePin *pp = LB -> GetPin (ii);
	    if (pp != NULL) {
        	int num_connections = pp -> GetNumConnections ();
        	for (int cnum = 0; cnum < num_connections; cnum++) {
            	    Connection *Conn = pp -> GetConnection (cnum);
            	    if (Conn != NULL) {
			boolean Found = TRUE;
                    	for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                    	    int t_pin = (Conn->GetMaxTCSite () == 1) ? Conn->GetTC (1) : Conn->GetTC (site);
			    t_pin = evX_ActualTesterResource(ev_TesterResource(t_pin));
			    if ((t_pin < Start) || (t_pin > Stop) ||
                 ( UtlResourceManager->GetLegacyResourceType( t_pin ) == EVc_NoPinResource) ||
                               ((t_pin % 2) != 0)) {
				Found = FALSE;
				break;
			    }
			}
			if (Found) {
			    int pin_num = Conn -> GetPgid ();
			    if (EV_Pgid (pin_num).Valid ())
				Pins[NumPins++] = pin_num;
			}
		    }
		}
	    }
	}
    }
    if (NumPins == 1)
	ret.SetValue( Pins[0] );
    else if (NumPins > 1) {
	EV_Pgid temp = (int) return_pgid.GetValue();
	if (temp.Valid () == FALSE)
	    temp.Allocate ();
	else
	    temp.Clear ();
	for (int ii = 0; ii < NumPins; ii++)
	    temp += EV_Pgid (Pins[ii]);
	ev_PG_SetFlag ((int) temp, EVP_PG_Config);
	ret.SetValue( temp );
    }
    return ret;
}

static ExprValueType
OddChannelOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( return_pgid, start, stop );
    ExprValueType ret = TR_NULL_PIN;
    int Start = (int) start.GetValue();
    int Stop = (int) stop.GetValue();
    int Pins[MAX_PINS];
    int NumPins = 0;
    Loadboard *LB = (Loadboard *) EV_CURTP -> GetActiveLoadboard ();
    if (LB == NULL) {
	BaseSymbol *LBPtr = NULL;
	if (EV_GetObjectPtrList (&LBPtr, 1, EV_LOADBOARD, NULL, TRUE)) {
	    LB = (Loadboard *) LBPtr;
	    EV_CURTP -> SetActiveLoadboard (LB);
	}
    }
    if (LB != NULL) {
        ev_SiteIterator Iter (&EV_CURTP->GetLoadedSites ());
	int NumPP = LB -> NumOfPins ();
	int ii = 0; 
   UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for (ii = 0; ii < NumPP; ii++) {
	    PackagePin *pp = LB -> GetPin (ii);
	    if (pp != NULL) {
        	int num_connections = pp -> GetNumConnections ();
        	for (int cnum = 0; cnum < num_connections; cnum++) {
            	    Connection *Conn = pp -> GetConnection (cnum);
            	    if (Conn != NULL) {
			boolean Found = TRUE;
                    	for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                    	    int t_pin = (Conn->GetMaxTCSite () == 1) ? Conn->GetTC (1) : Conn->GetTC (site);
			    t_pin = evX_ActualTesterResource(ev_TesterResource(t_pin));
			    if ((t_pin < Start) || (t_pin > Stop) ||
                ( UtlResourceManager->GetLegacyResourceType( t_pin )  == EVc_NoPinResource) ||
                               ((t_pin % 2) == 0)) {
				Found = FALSE;
				break;
			    }
			}
			if (Found) {
			    int pin_num = Conn -> GetPgid ();
			    if (EV_Pgid (pin_num).Valid ())
				Pins[NumPins++] = pin_num;
			}
		    }
		}
	    }
	}
    }
    if (NumPins == 1)
	ret.SetValue( Pins[0] );
    else if (NumPins > 1) {
	EV_Pgid temp = (int) return_pgid.GetValue();
	if (temp.Valid () == FALSE)
	    temp.Allocate ();
	else
	    temp.Clear ();
	for (int ii = 0; ii < NumPins; ii++)
	    temp += EV_Pgid (Pins[ii]);
	ev_PG_SetFlag ((int) temp, EVP_PG_Config);
	ret.SetValue( temp );
    }
    return ret;
}

static ExprValueType
evDiagPinOfFreqMode ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( return_pgid, fmode, pgid );
    ExprValueType ret = TR_NULL_PIN;
    int Pgid = (int) pgid.GetValue();
    int Pins[MAX_PINS];
    int NumPins = 0;
    Loadboard *LB = (Loadboard *) EV_CURTP -> GetActiveLoadboard ();
    if (LB == NULL) {
	BaseSymbol *LBPtr = NULL;
	if (EV_GetObjectPtrList (&LBPtr, 1, EV_LOADBOARD, NULL, TRUE)) {
	    LB = (Loadboard *) LBPtr;
	    EV_CURTP -> SetActiveLoadboard (LB);
	}
    }
    if (LB != NULL) {
        ev_SiteIterator Iter (&EV_CURTP->GetLoadedSites ());
	int npins = 0;
	int *pins = ev_PG_Get_Pin_List(Pgid, npins);
	int ii = 0; 
	for (ii = 0; ii < npins; ii++) {
	    boolean good = TRUE;
	    if (good)
		Pins[NumPins++] = pins[ii];
	}
    }
    if (NumPins == 1)
	ret.SetValue( Pins[0] );
    else if (NumPins > 1) {
	EV_Pgid temp = (int) return_pgid.GetValue();
	if (temp.Valid () == FALSE)
	    temp.Allocate ();
	else
	    temp.Clear ();
	for (int ii = 0; ii < NumPins; ii++)
	    temp += EV_Pgid (Pins[ii]);
	ev_PG_SetFlag ((int) temp, EVP_PG_Config);
	ret.SetValue( temp );
    }
    return ret;
}

static ExprValueType
evDiagAnyOfFreqMode ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( fmode, pgid );
    ExprValueType ret = FALSE;
    int Pgid = (int) pgid.GetValue();
    Loadboard *LB = (Loadboard *) EV_CURTP -> GetActiveLoadboard ();
    if (LB == NULL) {
	BaseSymbol *LBPtr = NULL;
	if (EV_GetObjectPtrList (&LBPtr, 1, EV_LOADBOARD, NULL, TRUE)) {
	    LB = (Loadboard *) LBPtr;
	    EV_CURTP -> SetActiveLoadboard (LB);
	}
    }
    if (LB != NULL) {
        ev_SiteIterator Iter (&EV_CURTP->GetLoadedSites ());
	int npins = 0;
	int *pins = ev_PG_Get_Pin_List(Pgid, npins);
	int ii = 0; 
	for (ii = 0; ii < npins; ii++) {
	    boolean good = TRUE;
	    if (good) {
		ret.SetValue( TRUE );
	 	return ret;
	    }
	}
    }
    ret.SetValue( FALSE );
    return ret;
}

/*-------------------------------------------
	Multisite functions.
  -------------------------------------------*/
static ExprValueType
Site( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );
	
	if (ev_ExprSite <= 0)
		return TrNoFloat;
	else {
		return *args[(ev_ExprSite-1)%num_args];
	}
}

static ExprValueType
SiteValAlg( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS2( offset, step );
	
	if (ev_ExprSite <= 0)
		return TrNoFloat;
	else {
		return offset.GetValue() + ((ev_ExprSite-1)*step.GetValue());
	}
}

static ExprValueType
SitePatternLabel( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS1_VA( result, num_args, args );
#if func_table_cxx_FIX_IN_LINUX_NEXT
	if (ev_ExprSite <= 0) {			// Fixed - was only processing up to the site numbers within the args array
		result = TrNoFloat;
		return TrNoFloat;
	}
	else {
		result = *args[(ev_ExprSite-1)%num_args];	// Fixed - was only processing up to the site numbers within the args array
		return *args[(ev_ExprSite-1)%num_args];		// Fixed - was only processing up to the site numbers within the args array
	}
#else
	if ( (ev_ExprSite <= 0) || (ev_ExprSite > num_args ) ) {
		result = TrNoFloat;
		return TrNoFloat;
	}
	else {
		result = *args[ev_ExprSite-1];
		return *args[ev_ExprSite-1];
	}
#endif
}

static ExprValueType
SiteArray( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( result, num_args, args );
    
    if (ev_ExprSite <= 0)
		return TrNoFloat;
    else {
        result.GetArrayId().CopyData( args[(ev_ExprSite-1)%num_args]->GetArrayId(), ev_ExprSite );
	return result.GetArrayId();
    }
}

ExprValueType
SiteValAlgArray1( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( result, offset, step );
    
    if (ev_ExprSite <= 0)
		return TrNoFloat;
    else {
	result.GetArrayId().CopyData(offset.GetArrayId(), ev_ExprSite);
	double step_val = double(ev_ExprSite-1) * step.GetValue();
	result.GetArrayId().operate(result.GetArrayId(), step_val, EV_ARRAY_PLUS, ev_ExprSite);
	return result.GetArrayId();
    }
}

ExprValueType
SiteValAlgArray2( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( result, offset, step );
    
    if (ev_ExprSite <= 0)
		return TrNoFloat;
    else {
	double ratio = double(ev_ExprSite-1);
	if (ratio > 0.0) {
		result.GetArrayId().CopyData(step.GetArrayId(), ev_ExprSite);
		result.GetArrayId().operate(result.GetArrayId(), ratio, EV_ARRAY_MULT, ev_ExprSite);
		result.GetArrayId().operate(result.GetArrayId(), offset.GetArrayId(), EV_ARRAY_PLUS, ev_ExprSite);
	}
	else
		result.GetArrayId().CopyData(offset.GetArrayId(), ev_ExprSite);
	return result.GetArrayId();
    }
}

static ExprValueType
SiteLoaded( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	for(int ii=0; ii<num_args;ii++) {
		if (! EV_CURTP -> GetLoadedSites().IsSiteSet(int(args[ii]->GetValue()))) {
			return FALSE;
		}
	}
	return TRUE;
}

static ExprValueType
SiteSelected( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	for(int ii=0; ii<num_args;ii++) {
		if (! EV_CURTP -> GetSelectedSites().IsSiteSet(int(args[ii]->GetValue()))) {
			return FALSE;
		}
	}
	return TRUE;
}

static ExprValueType
SiteEnabled( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	for(int ii=0; ii<num_args;ii++) {
		if (! EV_CURTP -> GetEnabledSites().IsSiteSet(int(args[ii]->GetValue()))) {
			return FALSE;
		}
	}
	return TRUE;
}

static ExprValueType
NumSitesLoaded( EXPR_FUNC_NOARGS )
{
	return EV_CURTP -> GetLoadedSites().NumberOfSites();
}

static ExprValueType
NumSitesSelected( EXPR_FUNC_NOARGS )
{
	return EV_CURTP -> GetSelectedSites().NumberOfSites();
}

static ExprValueType
NumSitesEnabled( EXPR_FUNC_NOARGS )
{
	return EV_CURTP -> GetEnabledSites().NumberOfSites();
}


static ExprValueType
SetLoadedSites( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	boolean first_flag = TRUE;
	for(int ii=0; ii<num_args;ii++) {
		if( first_flag) EV_CURTP -> GetLoadedSites().SetSite(int(args[ii]->GetValue()));
		else EV_CURTP -> GetLoadedSites().AddSite(int(args[ii]->GetValue()));
		first_flag = FALSE;
	}
	return num_args;
}

static ExprValueType
SetSelectedSites( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	boolean first_flag = TRUE;
	for(int ii=0; ii<num_args;ii++) {
		if( first_flag) EV_CURTP -> GetSelectedSites().SetSite(int(args[ii]->GetValue()));
		else EV_CURTP -> GetSelectedSites().AddSite(int(args[ii]->GetValue()));
		first_flag = FALSE;
	}
	return num_args;
}

static ExprValueType
SetEnabledSites( EXPR_FUNC_VARGS )
{
	EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

	boolean first_flag = TRUE;
	for(int ii=0; ii<num_args;ii++) {
		if( first_flag) EV_CURTP -> GetEnabledSites().SetSite(int(args[ii]->GetValue()));
		else EV_CURTP -> GetEnabledSites().AddSite(int(args[ii]->GetValue()));
		first_flag = FALSE;
	}
	return num_args;
}


static ExprValueType 
DisplayableSite ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( new_site );
    ev_SiteNumber site_number = (ev_SiteNumber)new_site.GetValue();
    EV_CURTP -> SetDisplayableSite( site_number );
    return new_site;
}

static ExprValueType 
DisplaySite ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( new_site );
    ev_SiteNumber site_number = (ev_SiteNumber)new_site.GetValue();
    Expr::SetDisplaySite( site_number );
    return new_site;
}

static ExprValueType
Clip ( EXPR_FUNC_ARGS )
/* Normally return value, but never less than minimum or greater than maximum. */
{
    EXTRACT_EXPR_FUNC_ARGS3( minimum, value, maximum );
    return value.GetValue() < minimum.GetValue() ? minimum : (value.GetValue() > maximum.GetValue() ? maximum : value);
}

static ExprValueType
Round ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( value, resolution );
    return tr_round( value.GetValue(), resolution.GetValue() );
}

static ExprValueType
Round_1 ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( value );
    return tr_round( value.GetValue(), 1.0 );
}


static ExprValueType
 /* Returns the value passed in Also, uses the STROBE macro to write the value to the TPA's
	Dual-port Ram so that it may be viewed on the VME logic analyzer. */
Strobe ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( value );
    if (Expr::GetProcessType() == EXPR_PROC_EXEC)
	STROBE(FIRST_ID,int(value.GetValue()));
    return value;
}

static ExprValueType
ev_exprWhereStack ( EXPR_FUNC_NOARGS )
{
    ev_BaseWhereStack::DumpUserTraceback(stdout);
    return ev_BaseWhereStack::Depth();
}

/* ***************************************************************************** */
/*                                                                               */
/*      Conversion functions accessible from function table for new units.       */
/*                                                                               */

// These first two functions had previously existed in the function table, the first
// was called dBV and the second dBW. I changed their names primarily so that the
// one that was named dBV would not be confused with the new unit "dBV". Also, these
// functions originally had a return type of "SCALAR" and now it is "dB".
static ExprValueType
voltsOrAmpsToDb( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( Vin, Vout );
    return 20 * log10 ( Vout.GetValue() / Vin.GetValue() );
}

static ExprValueType
wattsOrVoltsSquaredToDb( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( Pin, Pout );
    return 10 * log10 ( Pout.GetValue() / Pin.GetValue() );
}

// The second arg was just for its type, value not used. Note also that because
// both percent and ppm are already stored normalized to 1, the db calculation
// for them is the same.
static ExprValueType
percentOrPpmToDbForVolts( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( val );
    return 20 * log10(1.0 + val.GetValue());
}

static ExprValueType
percentOrPpmToDbForWatts( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( val );
    return 10 * log10(1.0 + val.GetValue());
}

static ExprValueType
dBToPercentOrPpmForVolts( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( db );
    return pow(10, db.GetValue()/20) - 1;
}

static ExprValueType
dBToPercentOrPpmForWatts( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( db );
    return pow(10, db.GetValue()/10) - 1;
}


// dBrnC0 is 90dB below dBm0C
static ExprValueType
dbm0cToDbrnc0( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( dbm0c );
    return dbm0c.GetValue() - 90.0;
}

static ExprValueType
dbrnc0ToDbm0c( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( dbrnc0 );
    return dbrnc0.GetValue() + 90.0;
}


// This function also already existed in the function table but similarly to the
// two above, had a return type of "SCALAR" and now it is "dBm". This is an unusual
// conversion and would not have been included had it not already existed. Note
// that normally Watts (not Volts) is the the unit converted to dBm. The only way
// this conversion makes sense is that it is assuming 50 Ohms of resistance to do
// the volts to power conversion first.
static ExprValueType
voltsToDbm( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( Voltage );

    // This is the conversion from volts to dbm
    double dbm = 10 * log10 ( (Voltage.GetValue() * Voltage.GetValue()) / (0.001 * 50.0) );
            /* This is the equation Victor provided me on 10/19/94 (DVO). */

    // But now we must convert this to the internal value format for dBm
    // dBm are stored as watts and only converted back to dBm for display
    // purposes and when passed as test method arguments.
    return DbmToWatts(dbm);
	
}


static ExprValueType
powerPlusLoadToVolts( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( watts, ohms );
    return sqrt(watts.GetValue() * ohms.GetValue());
}


// For all the rest of the conversion functions, there is nothing that needs to be done.
// W.g. the internal value for dBm is watts and for dBV, dBuV, or dBmV is volts.
// All we are really doing is "casting" to the other type, which will convert the
// value appropriately for display purposes.
static ExprValueType
valueCast( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( val );
    return val.GetValue();
}

static ExprValueType evFLMIndex ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS4( Count, Div, Mod, Print );
    int count = (int) (Count.GetValue() + 0.5);
    int div = (Div.GetValue() != TR_NO_FLOAT) ? (int) (Div.GetValue() + 0.5) : 1;
    int mod = (Mod.GetValue() != TR_NO_FLOAT) ? (int) (Mod.GetValue() + 0.5) : TR_NO_INT;
    boolean print = (Print.GetValue() != TR_NO_FLOAT) ? (boolean) Print.GetValue() : FALSE;

    if (div < 1) div = 1;
    int result = (mod != TR_NO_INT) ? ((count / div) % mod) : (count / div);
    if (print)
	fprintf (stdout, "Count %7d : Div %5d : Mod %4d = %d\n", count, div, mod, result);
    return result;
}

static double ev_FGCD ( double f1, double f2 )
{
    double aa = (f1 < f2) ? f1 : f2;
    double bb = (f1 < f2) ? f2 : f1;
    if (aa == 0.0)
	return aa;
    while (bb > 1e-15) {
        double rem = fmod (aa, bb);
        aa = bb;
        bb = rem;
    }
    return aa + (bb / 2.0);		// minimizes rounding errors
}

static double ev_FLCM ( double f1, double f2 )
{
    return (f1 * f2) / ev_FGCD (f1, f2);
}

static ExprValueType ev_GCD ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

    double ret = TR_NO_FLOAT;
    if (num_args > 0) {
	ret = args[0]->GetValue();
	for (int ii = 1; ii < num_args; ii++) {
	    ret = ev_FGCD( ret, args[ii]->GetValue() );
	}
    }
    return ExprValueType (ret);
}

static ExprValueType ev_LCM ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

    double ret = TR_NO_FLOAT;
    if (num_args > 0) {
	ret = args[0]->GetValue();
	for (int ii = 1; ii < num_args; ii++) {
	    ret = ev_FLCM (ret, args[ii]->GetValue() );
	}
    }
    return ExprValueType (ret);
}

#include <TestProg_Stage3.hxx>

static ExprValueType ev_PerOfFrame ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );

    double ret = TR_NO_FLOAT;
    if (num_args > 0) {
	double gcd = args[0]->GetValue();		/* calculate GCD */
	
	for (int ii = 1; ii < num_args; ii++) {
	    gcd = ev_FGCD (gcd, args[ii]->GetValue() );
	}

	double PerRes = EV_CURTP->Stage3()->GetBasePeriod() / 32.0;
	double real_gcd = ((unsigned int) ((gcd + (PerRes/2)) / PerRes)) * PerRes;
	ret = ((unsigned int) ((args[0]->GetValue() + 1e-15) / gcd)) * real_gcd;
    }
    return ExprValueType (ret);
}

static ExprValueType utl_SameTimingValues ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( base_per, num, values );

    double ref = TR_NO_FLOAT;
    bool differ = false;
    for (int ii = 0; ii < num; ii++) {
        const double val = values[ii] -> GetValue();
        if (ref == TR_NO_FLOAT)
            ref = val;
        else if ((val < (ref - 1e-12)) || (val > (ref + 1e-12)))
            differ = true;
    }
    if (differ) {
        char buff[8192];
        sprintf(buff, "Compressed Timing Values differ (");
        for (int zz = 0; zz < num; zz++) {
            if (zz > 0)
                strcat(buff, ", ");
            strcat(buff, feng(values[zz] -> GetValue(), 0));
            strcat(buff, "S");
        }
        strcat(buff, ").\nThis is typically caused by the use of DIGITAL.AdjustTiming, DIGITAL.AdjustPeriod, or Axis using Expression Variance.\nLook at the PatternSetup Timing Report to see how the software compressed your timing.");
        UTL_ReportWarning(buff);
    }
    return ExprValueType(ref);
}

/* ***************************************************************************** */
 
// This function is used as a place holder in the function table for the
// new macro functions. It never actually gets called because the evaluation
// of macro functions is facilitated via the use of several new tokens and
// no actual "function" is executed. Ideally I would have put a NULL pointer in
// the function table for the fptr entry, but I couldn't do that because the first
// one would have signalled the end of the table.
static ExprValueType NullFunction ( EXPR_FUNC_NOARGS )
{
    return TR_NO_FLOAT;

}

/* ***************************************************************************** */
 
ExprValueType GetElem ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( ArrId, dim, args );
    ExprValueType ret (BAD_FLOAT_NUMBER);

    // Setup the coordinate and the number of dimensions
    ev_ArrayCoordinate coord;
    coord.SetNumDimensions(dim);

    // If it's not the same number of coords return an error
    if(	ArrId.GetArrayId().GetNumDimensions() != dim ) {
        Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ARRAY_DIMENSION_MISMATCH_FUNC", 
		      "GetElement", ArrId.GetArrayId().GetNumDimensions(), dim);
	return ret;
    }

    // Read in the coordinates and verify them
    for (int i = 0; i < dim; i++) {
      const double val = args[i]->GetValue();
      
      if (!ev_IsInteger ( val )) {
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_INDEX", val );
	return ret;
      }
      int index = int( val );
      if (index < 0) {
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_INDEX", val );
	return ret;
      }
      coord.SetCoord(i, index);
    }

    // If it's the same number of coords return a single element
    // Note that GetFloatValue will only return correct integer values as long as
    // they are not too big to fit in a float - so to avoid loss of precision for
    // large ints we must handle them separately.
    if (ArrId.GetArrayId().HasIntegerData()) {
      ev_ArrayInt val = ArrId.GetArrayId().GetIntValue( coord, ev_ExprSite );
      if (val != TR_NO_INT)
	ret.SetValue( val );
    }
    else {
      ev_ArrayFloat val = ArrId.GetArrayId().GetFloatValue( coord, ev_ExprSite );
      if (val != TR_NO_FLOAT)
	ret.SetValue( val );
    }

    return ret;
}
 
static boolean GetElemCastRetType(ExprType & /*return_type */, token_type** param_stack,
			      int num_params)
{
  const int       dim      = num_params - 1;
  token_type*     token    = param_stack[dim];
  
  ExprType&       type     = token->TypePtr;
  const ExprType* dataType = type.GetIndirectType();      
  if( dataType == NULL )
    return FALSE;


  // If it's not the same number of coords return an error
  if (type.GetNumArrayDimensions() != dim) {
      Expr::ParseError(__FILE__, __LINE__, ERR_EVERROR,token, "EXPR_ARRAY_DIMENSION_MISMATCH_FUNC", 
		       type.GetNumArrayDimensions(), dim); 
      return FALSE;
  }

  return TRUE;
}

static boolean GetElemRetType(ExprType &return_type, token_type** param_stack,
			      int num_params)
{
  const int       dim      = num_params - 1;
  token_type*     token    = param_stack[dim];
  
  ExprType&       type     = token->TypePtr;
  const ExprType* dataType = type.GetIndirectType();      
  if( dataType == NULL )
    return FALSE;

  // If it's not the same number of coords return an error
  if (type.GetNumArrayDimensions() != dim) {
      Expr::ParseError(__FILE__, __LINE__, ERR_EVERROR,token, "EXPR_ARRAY_DIMENSION_MISMATCH_FUNC", 
		       type.GetNumArrayDimensions(), dim); 
      return FALSE;
  }

  // Return the return type
  return_type = *dataType;

  return TRUE;
}

ExprValueType NumElem ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( ArrId );
    ExprValueType ret (BAD_FLOAT_NUMBER);
    if (ArrId.GetArrayId().IsValid ())
	ret.SetValue( ArrId.GetArrayId().GetNumPoints () );
    return ret;
}
 
// Set an element in a given array
ExprValueType SetElem ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1_VA( ArrId, dim, args );
    ExprValueType ret (BAD_FLOAT_NUMBER);

    // Setup the coordinate and the number of dimensions
    ev_ArrayCoordinate coord;
    dim--;
    coord.SetNumDimensions(dim);

    // If it's not the same number of coords return an error
    if(	ArrId.GetArrayId().GetNumDimensions() != dim ) {
	// Under ObjectProcessor, only if arrayId is valid display warning
	// For non ObjectProcessor, always display warning
	if ((ev_i_am_object_mgr == FALSE) || (ArrId.GetArrayId().IsValid ())) {
            Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_ARRAY_DIMENSION_MISMATCH_FUNC", 
			     "SetElement", ArrId.GetArrayId().GetNumDimensions(), dim);
	}
	return ret;
    }

    // Read in the coordinates and verify them
    for (int i = 0; i < dim; i++) {
	const double val = args[i]->GetValue();
      
      if (!ev_IsInteger (val)) {
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_INDEX", val);
	return ret;
      }
      int index = int(val);
      if (index < 0) {
	Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_INDEX", val);
	return ret;
      }
      coord.SetCoord(i, index);
    }

    // The SetFloatValue function does the inverse IntForFloat conversion if
    // it is really an integer array. It does all the error checking for us too.
    if( ArrId.GetArrayId().SetFloatValue( args[dim]->GetValue(), coord, ev_ExprSite ) ) {
        ArrId.GetArrayId().ResetLoaded();
        ret.SetValue( args[dim]->GetValue() );
    }

    return ret;
}

static boolean SetElemRetType(ExprType &return_type, token_type** param_stack,
			      int num_params)
{
  // This function assumes that the parameters in the stack match what was
  // specified in the function table. And remember that this is a stack
  // so param_stack[0] is the last argument and param_stack[num_params-1]
  // is the first argument. Also this stack only contains those arguments
  // that were part of the original expression, it does not include anything that
  // will be added by the parser (e.g. like the result or the number of var args).

  // This function doesn't actually need to set the return type because it is
  // already specified as the SAMETYPE as the new value. We just need to type check.
  // So get the array data type and make sure the new value's type matches.
  // Note, it should not be possible for the array to not have a data type.
  
  const int       dim      = num_params - 1;
  token_type*     token    = param_stack[dim];
  ExprType&       type     = token->TypePtr;
  const ExprType* dataType = type.GetIndirectType();
  ExprType&       type1    = param_stack[0]->TypePtr;
  
  if( dataType == NULL  || *dataType != type1 )
    return FALSE;
  
  // If it's not the same number of coords return an error
  if (type.GetNumArrayDimensions() != dim-1) {
      Expr::ParseError(__FILE__, __LINE__, ERR_EVERROR,token, "EXPR_ARRAY_DIMENSION_MISMATCH_FUNC", 
		       type.GetNumArrayDimensions(), dim-1);
      return FALSE;
  }

  // Make sure all the indicees are integers
  for(int iter=1; iter < num_params-2; iter++ ) {
      if( !param_stack[iter]->TypePtr.IsScalar() )
	  return FALSE;
  }

  // Return the return type
  return_type = type1;

  return TRUE;
}

static ExprValueType SetIndexValue ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS4( ret_id, ArrId, index_val, index_offset );
    ExprValueType ret (BAD_FLOAT_NUMBER);
    if (ArrId.GetArrayId().IsValid ()) {
        ret = ret_id;
		/* The following is a clone of the passed in Array except for the last
		   two lines which accomplish the task of this function. This code should
		   be replaced with the arrayid DeepCopy method once it is available. */
	/*
        ret.GetArrayId().CopyData (ArrId.GetArrayId());		
        ret.GetArrayId().SetMin (ArrId.GetArrayId().GetMin ());
        ret.GetArrayId().SetMax (ArrId.GetArrayId().GetMax ());
        ret.GetArrayId().SetDataType (ArrId.GetArrayId().GetDataType ());
        ret.GetArrayId().SetIndexType (ArrId.GetArrayId().GetIndexType ());
        ret.GetArrayId().SetDataLSB (ArrId.GetArrayId().GetDataLSB ());
        ret.GetArrayId().SetDataOffset (ArrId.GetArrayId().GetDataOffset ());
        ret.GetArrayId().SetReferenceValue (ArrId.GetArrayId().GetReferenceValue ());
        ret.GetArrayId().SetFilterFrequency (ArrId.GetArrayId().GetFilterFrequency ());
	*/
	// The deep copy will copy the input array's index type to the output
	// array. So first make a copy of it so we can reset it after the deep copy.
	ExprType indexType = ret.GetArrayId().GetIndexType();
	ret.GetArrayId().DeepCopy(ArrId.GetArrayId());
	ret.GetArrayId().SetIndexType(indexType);
        ret.GetArrayId().SetIndexStep(index_val.GetValue());
        ret.GetArrayId().SetIndexOffset(index_offset.GetValue());
    }
    return ret;
}

static boolean SetIndexRetType (ExprType &return_type, token_type** param_stack,
                                int num_params)
{
    // This function assumes that the parameters in the stack match what was
    // specified in the function table. And remember that this is a stack
    // so param_stack[0] is the last argument and param_stack[num_params-1]
    // is the first argument. Also this stack only contains those arguments
    // that were part of the original expression, it does not include anything that
    // will be added by the parser (e.g. like the result or the number of var args).

    // This should not be possible but make sure before we index into it...
    if (num_params != 3) 
      return FALSE;

    ExprType&       type     = param_stack[2]->TypePtr;
    const ExprType* dataType = type.GetIndirectType();
    if (dataType == NULL)
      return FALSE;
    else
      return_type.SetIndirectType(*dataType);
    
    // Make sure the index value and offset have the same type and set the
    // new array index type to match.
    ExprType&       type0    = param_stack[0]->TypePtr;
    ExprType&       type1    = param_stack[1]->TypePtr;
    if (type0 != type1) 
      return FALSE;
    else
      return_type.SetArrayIndexType(type0);

    return TRUE;
}

/*  *****************************************************************************
    CheckOverride() returns a value of TRUE if the Override button is
    set to 'On' or 'Trigger'. The function returns a FALSE if Override
    is set to 'Off'. 
    *****************************************************************************  */
static ExprValueType
expr_CheckOverride( EXPR_FUNC_NOARGS )
{
    boolean        OverrideStatus = FALSE;

    EV_FILTER_TYPE OverrideState = EV_CURTP->GetFailOverRideFilter();
    switch (OverrideState) {
      case EV_FILTER_ON      :
      case EV_FILTER_AS_TRIG : OverrideStatus = TRUE;  break;
      case EV_FILTER_OFF     : OverrideStatus = FALSE; break;
      default                : OverrideStatus = FALSE; break;
    }
    return OverrideStatus;
}

/*  *****************************************************************************
    CategoryLookup('SpecTableName', 'CategoryName') returns the index (int) of
    the specified Category in the specified SpecTable.
    *****************************************************************************  */
static ExprValueType
expr_CategoryLookup( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( SpecTable, CatName );
    EVO_Spec *spec = (EVO_Spec *)TR_FindSymbol(SpecTable.GetCharPtr(), EV_SPEC);
    int CatIndex = spec->LookupCategory(CatName.GetCharPtr());
    TR_DEBUG3(EXPR_B, BIT_17, 0, "CategoryLookup(SpecTable, CatName)             - %s, %s, Index : %d",
	      (EV_NS(SpecTable.GetCharPtr())), (EV_NS(CatName.GetCharPtr())), CatIndex);
    return (int)CatIndex;
}

/* ***************************************************************************** */

static ExprValueType PassingSites( EXPR_FUNC_NOARGS )
{
    EVO_Flow *fnode = (EVO_Flow*) EV_CURTP->GetActiveNewFlow();

    // Return failure for any inactive site
    if( !EV_CURTP->GetActiveSites().IsSiteSet( ev_ExprSite ) ) {
	return FALSE;
    }

    // Make sure we have an active flow, if not we can't have binned
    if( fnode ) {

	// Get the bin for the current site from the active flow
	const EVO_Bin *bin = fnode->GetBin( ev_ExprSite );

	// If it binned out as a fail, we need to do stuff 
	if( bin && bin->GetBinType() == EVB_FAIL ) {

	    // Return a TRUE as we've failed already
	    return FALSE;
	}
    }

    // Return a FALSE
    return TRUE;
}

/* ***************************************************************************** */

//LTXun22673 04/17/03
static ExprValueType ContinueOnFail( EXPR_FUNC_ARGS )
{
   EXTRACT_EXPR_FUNC_ARGS3( the_cond1, the_cond2, the_bin_name );

   // Always report invalid bin as an error, even if it never gets executed.
   EVO_Bin* bin = (EVO_Bin*)TR_FindSymbol( the_bin_name.GetCharPtr(), EV_BIN );
   if( !bin )
   {
      Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_INVALID_OBJECT", the_bin_name.GetCharPtr(), ev_GetTypeStr(EV_BIN));
      return ExprValueType( BAD_FLOAT_NUMBER );
   }

   // Don't do the binning if not in the execution process.
   if( !the_cond1.GetValue() && the_cond2.GetValue() && Expr::GetProcessType() == EXPR_PROC_EXEC )
   {
      ev_SiteInfo old_enabled_sites = EV_CURTP->GetEnabledSites();
      EV_CURTP->GetEnabledSites().SetSite( ev_ExprSite );
      bin->Execute();
      EV_CURTP->GetEnabledSites() = old_enabled_sites;

      if(( EVO_TestProgData::GetTestProgData()->GetFastBinning() == TRUE ) &&
	 ( bin->GetBinType() == EVB_FAIL ))
	 EV_CURTP->GetEnabledSites().RemoveSite( ev_ExprSite );
   }
   return( the_cond1.GetValue() || the_cond2.GetValue() );
}

static ExprValueType ContinueOnFail1( EXPR_FUNC_ARGS )
{
   EXTRACT_EXPR_FUNC_ARGS2( the_cond1, the_bin_name );

   // Always report invalid bin as an error, even if it never gets executed.
   EVO_Bin* bin = (EVO_Bin*)TR_FindSymbol( the_bin_name.GetCharPtr(), EV_BIN );
   if( !bin )
   {
      Expr::EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_INVALID_OBJECT", the_bin_name.GetCharPtr(), ev_GetTypeStr(EV_BIN));
      return ExprValueType( BAD_FLOAT_NUMBER );
   }

   // Don't do the binning if not in the execution process.
   if( !the_cond1.GetValue() &&  Expr::GetProcessType() == EXPR_PROC_EXEC )
   {
      ev_SiteInfo old_enabled_sites = EV_CURTP->GetEnabledSites();
      EV_CURTP->GetEnabledSites().SetSite( ev_ExprSite );
      bin->Execute();
      EV_CURTP->GetEnabledSites() = old_enabled_sites;

      if(( EVO_TestProgData::GetTestProgData()->GetFastBinning() == TRUE ) &&
	 ( bin->GetBinType() == EVB_FAIL ))
	 EV_CURTP->GetEnabledSites().RemoveSite( ev_ExprSite );
   }
   return the_cond1.GetValue() != 0;
}

ExprValueType evConvertToFreq ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1 ( var );
    ExprValueType ret;

    double value = var.GetValue();
    if (value >= 1)
	ret = value;
    else
	ret = 1.0 / value;

    return ret;
}

ExprValueType evConvertToPer ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1 ( var );
    ExprValueType ret;

    double value = var.GetValue();
    if (value > 1)
	ret = 1.0 / value;
    else
	ret = value;

    return ret;
}

/***********************************************************************************************
 ***********************************************************************************************/

/*********************************************************
	The function table.
 *********************************************************/

/*-------------------------------------------
	tr_func_table[]
  -------------------------------------------*/
 /* This table contains the functions that are accessable to a user who is programming a enVision
    expression. This table associates the name (as seen by a user) with its return type, with its
    number and type of parameters with the C level entry point. It is OK to have more than one
    function with the same user name, as long as they are distinct in their parameter lists.
    The SAMETYPE type is used for when the function doesn't care what the types are
    of the actual parameters, but that these parameters should be consistent (i.e. all of the same
    type). The UNTYPED type meas that type checking is not done. UNTYPED may be used for parameters
    only, not for the return type of a function.
    VARIABLE indicates the start of a variable parameter sequence, which always must be
    at the end of the parameter list for a function. The term following VARIABLE indicates
    the type of each of the variable arguments.
    HIDDEN_REFERENCE may appear as the last parameter only (presently I haven't tested whether
    a function can have VARIABLE arguments and be a HIDDEN_REFERENCE - DVO 3/9/91). The
    HIDDEN_REFERENCE passes an additional argument to the C function (unseen by the user).
    The arugment should be interpretted as a double*, the function can "store" values
    back into the RPN list. This allows values to be saved at run-time, and re-displayed
    at UI time, unique to each instance of a function. This capability was installed to support
    the ResetTimer() and ReadTimer() functions - see them for an example and justification.
 */

struct func_table_t tr_func_table[] = {
/* Name as seen   address of  	 		     Hyper	function's	types of the parameters */
/* by user	the function   Volatle?	MultiValued  Link	return type	(put NULL after last parameter)*/

/* The ANSI C math library */
    {"sin", Sin, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"cos", Cos, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"tan", Tan, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"asin", Asin, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"acos", Acos, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"atan", Atan, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"atan2", Atan2, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", "SCALAR", NULL}},
    {"sinh", Sinh, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"cosh", Cosh, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"tanh", Tanh, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"exp", Exp, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"log", Log, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"log10", Log10, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"pow", Pow, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", "SCALAR", NULL}},
    {"sqrt", Sqrt, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", NULL}},
    {"ceil", Ceil, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"SAMETYPE", NULL}},
    {"floor", Floor, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"SAMETYPE", NULL}},
    {"fabs", Fabs, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"SAMETYPE", NULL}},
    {"ldexp", Ldexp, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"SCALAR", "SCALAR", NULL}},
    {"fmod", Fmod, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"SAMETYPE", "UNTYPED", NULL}},
 /*     frexp and modf not implemented (they return 2 results, one in a reference parameter). */

    {"strcat",	Strcat_Var,	FALSE, FALSE, NULL, "", NULL, "STRING",{"VARIABLE", "STRING", NULL}},
    {"strcmp", Strcmp, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"STRING", "STRING", NULL}},
    {"strncmp", Strncmp, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"STRING", "STRING", "SCALAR", NULL}},
    {"strchr", Strchr, FALSE, FALSE, NULL, "", NULL, "STRING", {"STRING", "STRING", NULL}},
    {"strrchr", Strrchr, FALSE, FALSE, NULL, "", NULL, "STRING", {"STRING", "STRING", NULL}},
    {"strspn", Strspn, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"STRING", "STRING", NULL}},
    {"strcspn", Strcspn, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"STRING", "STRING", NULL}},
    {"strpbrk", Strpbrk, FALSE, FALSE, NULL, "", NULL, "STRING", {"STRING", "STRING", NULL}},
    {"strstr", Strstr, FALSE, FALSE, NULL, "", NULL, "STRING", {"STRING", "STRING", NULL}},
    {"strlen", Strlen, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"STRING", NULL}},
    /*{"strerror", Strerror, TRUE, FALSE, "NULL, STRING", {"SCALAR", NULL}},*/
    {"strtok", Strtok, TRUE, FALSE, NULL, "", NULL, "STRING", {"STRING", "STRING", NULL}},

    {"atof", Atof, FALSE, FALSE, NULL, "", NULL, "SCALAR", {"STRING", NULL}},
    {"system", System, TRUE, FALSE, NULL, "", NULL, "SCALAR", {"STRING", "HIDDEN_REFERENCE", NULL}},
    {"getenv", Getenv, FALSE, FALSE, NULL, "", NULL, "STRING", {"STRING", NULL}},
    {"getArchName", GetArchName, FALSE, FALSE, NULL, "", NULL, "STRING", {NULL}},
    {"rand", Rand, TRUE, TRUE, NULL, "", NULL, "SCALAR", {NULL}},
    {"date", Date, TRUE, FALSE, NULL, "", NULL, "STRING", {NULL}},


/* Generic Trillium Implemented functions */
    {"min", EVA_MinElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "ARRAY", NULL}},
    {"min", ReturnArg,FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE",{"SAMETYPE", NULL}},
    {"min", evExprMin_Var,FALSE, FALSE, NULL, "func_min", NULL, "SAMETYPE",{"VARIABLE", "SAMETYPE", NULL}},
    {"AbsMin", EVA_AbsMinElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "ARRAY", NULL}},
    {"AbsMin", ReturnArg, FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"SAMETYPE", NULL}},
    {"AbsMin", evExprAbsMin_Var, FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"VARIABLE", "SAMETYPE", NULL}},
    {"max", EVA_MaxElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "ARRAY", NULL}},
    {"max", ReturnArg,FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE",{"SAMETYPE", NULL}},
    {"max", evExprMax_Var,FALSE, FALSE, NULL, "func_max", NULL, "SAMETYPE",{"VARIABLE", "SAMETYPE", NULL}},
    {"AbsMax", EVA_AbsMaxElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "ARRAY", NULL}},
    {"AbsMax", ReturnArg, FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"SAMETYPE", NULL}},
    {"AbsMax", evExprAbsMax_Var, FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"VARIABLE", "SAMETYPE", NULL}},
    {"ValidRange", ValidRangeString, FALSE, FALSE, NULL, NULL, NULL, "STRING", {"STRING","STRING","STRING",NULL}},
    {"ValidRange", ValidRangeObject, FALSE, FALSE, NULL, NULL, ValidRangeObject_ReturnType, "ANY_OBJECT_REF", {"UNTYPED","ANY_OBJECT_REF","UNTYPED",NULL}},
    {"ValidRange", ValidRange, FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"SAMETYPE","SAMETYPE","SAMETYPE",NULL}},
    {"mean", EVA_MeanElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", {"ARRAY", NULL}},
    {"mean", ReturnArg,FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE",{"SAMETYPE", NULL}},
    {"mean", MeanVariable,FALSE, FALSE, NULL, "func_mean", NULL, "SAMETYPE",{"VARIABLE", "SAMETYPE", NULL}},
    {"sum", EVA_SumElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", {"ARRAY", NULL}},
    {"sum", ReturnArg,FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE",{"SAMETYPE", NULL}},
    {"sum", SumVariable,FALSE, FALSE, NULL, "func_sum", NULL, "SAMETYPE",{"VARIABLE", "SAMETYPE", NULL}},
    {"range", EVA_RangeElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", {"ARRAY", NULL}},
    {"range", ReturnArg,FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE",{"SAMETYPE", NULL}},
    {"range", RangeVariable,FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE",{"VARIABLE", "SAMETYPE", NULL}},

    // probably not approriate for general release - so I can use a parameters for my named arrays
    {"ValidRange", ValidRangeArrays, FALSE, FALSE, NULL, NULL, NULL, "SAMEARRAY", {"UNTYPED","SAMEARRAY","UNTYPED",NULL}},
    {"EVP_GetParamValue", EVP_GetParamArrayValue, FALSE, FALSE, NULL, NULL, NULL, "SAMEARRAY", {"INTEGER","SAMEARRAY","SHMPTR",NULL}},

    {"pi",	pi,	FALSE, FALSE, NULL, "", NULL, "SCALAR", {NULL}},


    {"true",	l_true,	FALSE, FALSE, NULL, "", NULL, "BOOLEAN", {"UNTYPED", NULL}},
    {"false",	l_false,	FALSE, FALSE, NULL, "", NULL, "BOOLEAN", {"UNTYPED", NULL}},


    /* These updated versions of if, select and switch have had their side effects */
    /* eliminated. Now they only evaluate their appropriate argumentsd, i.e. the one */
    /* that is conditionally selected. This was accomplished by turning them into a */
    /* "macro" that is expanded directly into the parse tree instead of actually */
    /* calling a function during the expression evaluation.*/
    {"if", NullFunction, FALSE, FALSE, tr_process_if, NULL, NULL, "SAMETYPE", {"BOOLEAN", "SAMETYPE", "SAMETYPE", NULL}},
    {"if", NullFunction, FALSE, FALSE, tr_process_if, "", NULL, "SAMEARRAY", {"BOOLEAN", "SAMEARRAY", "SAMEARRAY", NULL}},
    {"select", NullFunction, FALSE, FALSE, tr_process_select, NULL, NULL, "SAMETYPE", {"INTEGER", "VARIABLE", "SAMETYPE", NULL}},
    {"select", NullFunction, FALSE, FALSE, tr_process_select, "", NULL, "SAMEARRAY", {"INTEGER", "VARIABLE", "SAMEARRAY", NULL}},
    {"selectx", NullFunction, FALSE, FALSE, tr_process_selectx, NULL, NULL, "SAMETYPE", {"INTEGER", "SAMETYPE", "VARIABLE", "SAMETYPE", NULL}},
    {"selectx", NullFunction, FALSE, FALSE, tr_process_selectx, "", NULL, "SAMEARRAY", {"INTEGER", "SAMEARRAY", "VARIABLE", "SAMEARRAY", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, NULL, NULL, "SAMETYPE", {"BOOLEAN", "SAMETYPE", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, NULL, NULL, "SAMETYPE", {"BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, NULL, NULL, "SAMETYPE", {"BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, NULL, NULL, "SAMETYPE", {"BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", "VARIABLE", "UNTYPED", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, NULL, NULL, "SAMEARRAY", {"BOOLEAN", "SAMEARRAY", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, NULL, NULL, "SAMEARRAY", {"BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, NULL, NULL, "SAMEARRAY", {"BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", NULL}},
    {"switch", NullFunction, FALSE, FALSE, tr_process_switch, "", NULL, "SAMEARRAY", {"BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", "VARIABLE", "UNTYPED", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, NULL, NULL, "SAMETYPE", {"SAMETYPE", "BOOLEAN", "SAMETYPE", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, NULL, NULL, "SAMETYPE", {"SAMETYPE", "BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, NULL, NULL, "SAMETYPE", {"SAMETYPE", "BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, NULL, NULL, "SAMETYPE", {"SAMETYPE", "BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", "BOOLEAN", "SAMETYPE", "VARIABLE", "UNTYPED", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, NULL, NULL, "SAMEARRAY", {"SAMEARRAY", "BOOLEAN", "SAMEARRAY", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, NULL, NULL, "SAMEARRAY", {"SAMEARRAY", "BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, NULL, NULL, "SAMEARRAY", {"SAMEARRAY", "BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", NULL}},
    {"switchx", NullFunction, FALSE, FALSE, tr_process_switchx, "", NULL, "SAMEARRAY", {"SAMEARRAY", "BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", "BOOLEAN", "SAMEARRAY", "VARIABLE", "UNTYPED", NULL}},
		/* NOTE: there is an error in Switch - all parameters are typed (shouldn't use UNTYPED) - however the variable
				parameter mechanism doesn't allow me to assign pairs of types (e.g. BOOLEAN and SAMETYPE). */

    /* These versions of the if, select and switch functions behave like the original */
    /* ones, meaning they have the side effect of evaluating all of their arguments. */
    /* E.g. if(a<b, f1(), f2()) would call both f1 and f2 regardless of the outcome */
    /* of the "a<b" condition. These functions are not being "advertized", but are */
    /* made available in case any user's have test programs that were relying on */
    /* these side effects. */
    {"old_if", If, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"BOOLEAN", "SAMETYPE", "SAMETYPE", NULL}},
    {"old_select", Select, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"INTEGER", "VARIABLE", "SAMETYPE", NULL}},
    {"old_selectx", SelectX, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"INTEGER", "SAMETYPE", "VARIABLE", "SAMETYPE", NULL}},
    {"old_switch", Switch, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", {"BOOLEAN", "SAMETYPE", "VARIABLE", "UNTYPED", NULL}},


    {"clip",	Clip,	FALSE, FALSE, NULL, "", NULL, "SAMETYPE",	{"SAMETYPE","SAMETYPE", "SAMETYPE", NULL}},
    {"round",	Round,	FALSE, FALSE, NULL, "", NULL, "SAMETYPE",	{"SAMETYPE","SAMETYPE", NULL}},
    {"round",	Round_1,	FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE",	{"SAMETYPE",NULL}},
    {"value",	Value,	FALSE, FALSE, NULL, "", NULL, "SCALAR",	{"UNTYPED", NULL}},
    {"int",	EVA_CopyArr,  FALSE, FALSE, NULL, NULL, EVA_ArrToInt_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"int",	ConvInt, FALSE, FALSE, NULL, "", ConvIntBool_ReturnType, "INTEGER",	{"UNTYPED", NULL}},
    {"unsigned", EVA_CopyArr,  FALSE, FALSE, NULL, NULL, EVA_ArrToUnsigned_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"unsigned", ConvUnsigned, FALSE, FALSE, NULL, "", ConvUnsigned_ReturnType, "UNSIGNED", {"UNTYPED", NULL}},
    {"bool",	ConvBool,FALSE, FALSE, NULL, "", ConvIntBool_ReturnType, "BOOLEAN",	{"UNTYPED", NULL}},
    {"cast",	CastInt,	FALSE, FALSE, NULL, "", CastInt_Quiet_ReturnType, "INTEGER",	{"UNTYPED", "INTEGER", NULL}},
    {"cast",	CastBool,FALSE, FALSE, NULL, "", Cast_Quiet_ReturnType, "BOOLEAN",	{"UNTYPED", "BOOLEAN", NULL}},
    {"cast",	Cast,	FALSE, FALSE, NULL, "", Cast_ReturnType, "SAMETYPE",	{"UNTYPED", "SAMETYPE", NULL}},
    {"skip",	Skip,	FALSE, FALSE, NULL, "", NULL, "SAMETYPE",	{"SAMETYPE", "VARIABLE", "UNTYPED", NULL}},
    {"loop",	Loop,	TRUE, FALSE, NULL, "", NULL, "BOOLEAN",	{"INTEGER", "HIDDEN_REFERENCE", NULL}},
    {"valid",	Valid_func,FALSE, FALSE, NULL, "", NULL, "BOOLEAN",	{"UNTYPED", NULL}},
    {"test_value",	test_value,FALSE, FALSE, NULL, "", NULL, "BOOLEAN",	{"SAMETYPE", "SAMETYPE", "SAMETYPE", NULL}},
    {"ptoi",	ptoi,FALSE, FALSE, NULL, "", NULL, "INTEGER",	{"PIN", NULL}},
    {"etoi",	etoi,FALSE, FALSE, NULL, "", NULL, "INTEGER",	{"ENUM", NULL}},
    {"scalar",	scalar,FALSE, FALSE, NULL, "", NULL, "SCALAR",	{"UNTYPED", NULL}},

/**********  The Counter Functions     **************/
    {"SetCounter",	SetCounter, TRUE, FALSE, NULL, "", NULL, "SCALAR", {"INTEGER", "INTEGER", "HIDDEN_REFERENCE", NULL}},
    {"GetCounter",	GetCounter, TRUE, FALSE, NULL, "", NULL, "SCALAR", {"INTEGER", "HIDDEN_REFERENCE", NULL}},
    {"ResetCounter",	ResetCounter,TRUE, FALSE,NULL, "", NULL, "SCALAR", {"INTEGER", "HIDDEN_REFERENCE", NULL}},
    {"IncCounter",	IncCounter, TRUE, FALSE, NULL, "", NULL, "SCALAR", {"INTEGER", "HIDDEN_REFERENCE", NULL}},
    {"DecCounter",	DecCounter, TRUE, FALSE, NULL, "", NULL, "SCALAR", {"INTEGER", "HIDDEN_REFERENCE", NULL}},

/**********  The Timer Functions     **************/
    {"GetTime",		GetTime,		TRUE, FALSE, NULL, "", NULL, "S",	{"HIDDEN_REFERENCE", NULL}},
    {"ResetTimer",	ResetTimer_Var,	TRUE, FALSE, NULL, "", NULL, "S",	{"VARIABLE", "INTEGER", "HIDDEN_REFERENCE", NULL}},
    {"ReadTimer",	ReadTimer,	TRUE, FALSE, NULL, "", NULL, "S",	{"INTEGER", "HIDDEN_REFERENCE", NULL}},
    {"TimerToDate",	TimerToDate,	FALSE, FALSE, NULL, "", NULL, "STRING",{"S", NULL}},


/**********  Pattern Label Functions     **************/
    {"SuperPatName",PL_SuperPatName,	FALSE, FALSE, NULL, "", NULL, "STRING",{"PATTERN_LABEL", NULL}},
    {"PatName",		PL_PatName,	FALSE, FALSE, NULL, "", NULL, "STRING",{"PATTERN_LABEL", NULL}},
    {"LabelName",	PL_LabelName,	FALSE, FALSE, NULL, "", NULL, "STRING",{"PATTERN_LABEL", NULL}},
    {"PatObjName",	PL_PatObjName,	FALSE, FALSE, NULL, "", NULL, "STRING",{"PATTERN_LABEL", NULL}},
    {"Cycles",		PL_Cycles1,	FALSE, FALSE, NULL, "", NULL, "SCALAR",{"PATTERN_LABEL", NULL}},
    {"Cycles",		PL_Cycles2,	FALSE, FALSE, NULL, NULL, NULL, "SCALAR",{"PATTERN_LABEL", "PATTERN_LABEL", NULL}},
    {"RptCount",	PL_RptCount,	FALSE, FALSE, NULL, "", NULL, "SCALAR",{"PATTERN_LABEL", NULL}},
    {"Vector",		PL_Vector,	FALSE, FALSE, NULL, "", NULL, "SCALAR",{"PATTERN_LABEL", NULL}},
    {"LabelOffset",	PL_LabelOffset,	FALSE, FALSE, NULL, "", NULL, "SCALAR",{"PATTERN_LABEL", NULL}},
    {"Pid",		PL_Pid,		FALSE, FALSE, NULL, "", NULL, "SCALAR",{"PATTERN_LABEL", NULL}},


/**********  The Bit-wise Functions (see also the Array Support for EXPR_ARRAY versions of these **************/
    {"Bit",		Bit,		FALSE, FALSE,	NULL, "", NULL, "INTEGER",	{"INTEGER", NULL}},
    {"BitAnd",		BitAnd,		FALSE, FALSE,	NULL, "", NULL, "INTEGER",	{"INTEGER", "INTEGER", NULL}},
    {"BitOr",		BitOr,		FALSE, FALSE,	NULL, "", NULL, "INTEGER",	{"INTEGER", "INTEGER", NULL}},
    {"BitXor",		BitXor,		FALSE, FALSE,	NULL, "", NULL, "INTEGER",	{"INTEGER", "INTEGER", NULL}},
    {"BitComplement",	BitComplement,	FALSE, FALSE,	NULL, "", NULL, "INTEGER",	{"INTEGER", NULL}},

/**********  The TestId Functions     **************/
    {"TestIdInt",	TestIdInt,	TRUE, FALSE,	NULL, "", NULL, "INTEGER",	{NULL}},
    {"TestIdString",	TestIdString,	TRUE, FALSE,	NULL, "", NULL, "STRING",	{NULL}},
    {"MajorIdInt",	MajorIdInt,	TRUE, FALSE,	NULL, "", NULL, "INTEGER",	{NULL}},
    {"MajorIdString",	MajorIdString,	TRUE, FALSE,	NULL, "", NULL, "STRING",	{NULL}},
    {"MinorIdInt",	MinorIdInt,	TRUE, FALSE,	NULL, "", NULL, "INTEGER",	{NULL}},
    {"MinorIdString",	MinorIdString,	TRUE, FALSE,	NULL, "", NULL, "STRING",	{NULL}},
    {"MajorIdType",	MajorIdType,	TRUE, FALSE,	NULL, "", NULL, "BOOLEAN",	{NULL}},
    {"MinorIdType",	MinorIdType,	TRUE, FALSE,	NULL, "", NULL, "BOOLEAN",	{NULL}},

/*********** TestProgram object routines **************************/
    {"SerialNumber", SerialNumber,	TRUE, FALSE,	NULL, "", NULL, "INTEGER",	{NULL}},

    {"GetTesterName",	GetTesterName,	FALSE, FALSE,	NULL, NULL, NULL, "STRING",		{NULL}},
    {"BuildId",		BuildId,		FALSE, FALSE,	NULL, NULL, NULL, "STRING",		{NULL}},
    {"LibraryRevision",	LibraryRevision,	FALSE, FALSE,	NULL, NULL, NULL, "STRING",		{NULL}},
    {"TargetRoot",	TargetRoot,	FALSE, FALSE,	NULL, NULL, NULL, "STRING",		{NULL}},


/*********** Pin routines **************************/
    {"NumPins", NumPins,		FALSE, FALSE,	NULL, "", NULL, "INTEGER",	{"PIN", NULL}},
    {"PinSelect", PinSelect,	FALSE, FALSE,	NULL, "", NULL, "PIN",		{"PIN", "INTEGER", NULL}},
    {"ConnectTo", ConnectionTo,	FALSE, FALSE,	NULL, "", NULL, "PIN",		{"STRING", "PIN", NULL}},
    {"PinOfChannel", PinOfChannel,	FALSE, FALSE,	NULL, "", NULL, "PIN",		{"INTEGER", "INTEGER", NULL}},
    {"DigitalPinsOf", DigitalPinsOf,     FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"Pair16DigitalPinsOf", Pair16DigitalPinsOf,     FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"Pair64DigitalPinsOf", Pair64DigitalPinsOf,     FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"PPMUPinsOf", PPMUPinsOf,           FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"PECFX_DigitalPinsOf", PECFX_DigitalPinsOf,     FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"PECFX2_DigitalPinsOf", PECFX2_DigitalPinsOf,     FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"PECHS_DigitalPinsOf", PECHS_DigitalPinsOf,     FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"PECHV_DigitalPinsOf", PECHV_DigitalPinsOf,     FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},

/*********** Multi-site routines **************************/
    {"Site", SitePatternLabel,		FALSE,	TRUE,	NULL, "", NULL, "PATTERN_LABEL",{"VARIABLE", "PATTERN_LABEL", NULL}},
    {"Site", Site,				FALSE,	TRUE,	NULL, "", NULL, "SAMETYPE",	{"VARIABLE", "SAMETYPE", NULL}},
    {"Site", SiteArray,			FALSE,	TRUE,	NULL, "", NULL, "SAMEARRAY",	{"VARIABLE", "SAMEARRAY", NULL}},
    {"SiteLoaded", SiteLoaded,		TRUE,	FALSE,	NULL, "", NULL, "BOOLEAN",	{"VARIABLE", "INTEGER", NULL}},
    {"SiteSelected", SiteSelected,		TRUE,	FALSE,	NULL, "", NULL, "BOOLEAN",	{"VARIABLE", "INTEGER", NULL}},
    {"SiteEnabled", SiteEnabled,		TRUE,	FALSE,	NULL, "", NULL, "BOOLEAN",	{"VARIABLE", "INTEGER", NULL}},

    {"NumSitesLoaded",NumSitesLoaded,	TRUE,	FALSE,	NULL, "", NULL, "INTEGER",	{NULL}},
    {"NumSitesSelected",NumSitesSelected,	TRUE,	FALSE,	NULL, "", NULL, "INTEGER",	{NULL}},
    {"NumSitesEnabled",NumSitesEnabled,	TRUE,	FALSE,	NULL, "", NULL, "INTEGER",	{NULL}},

    {"SiteValues",SiteValAlg,		FALSE,	TRUE,	NULL,	"",	NULL,	"SAMETYPE",	{"SAMETYPE", "SAMETYPE", NULL}},
    {"SiteValues",SiteValAlgArray1,	FALSE,	TRUE,	NULL,	"",	NULL,	"SAMEARRAY",	{"SAMEARRAY", "SAMETYPE", NULL}},
    {"SiteValues",SiteValAlgArray2,	FALSE,	TRUE,	NULL,	"",	NULL,	"SAMEARRAY",	{"SAMEARRAY", "SAMEARRAY", NULL}},


	/* The following are intended for development aids to the Multisite project. They are not intended
		to be called from "typical" test  programs (DVO 10/17/94) */
    {"SetLoadedSites", SetLoadedSites,	TRUE,	FALSE,	NULL, NULL, NULL, "INTEGER",	{"VARIABLE", "INTEGER", NULL}},
    {"SetSelectedSites", SetSelectedSites,	TRUE,	FALSE,	NULL, NULL, NULL, "INTEGER",	{"VARIABLE", "INTEGER", NULL}},
    {"SetEnabledSites", SetEnabledSites,	TRUE,	FALSE,	NULL, NULL, NULL, "INTEGER",	{"VARIABLE", "INTEGER", NULL}},
    {"DisplaySite", DisplaySite,		TRUE,	FALSE,	NULL, NULL, NULL, "INTEGER",	{"INTEGER", NULL}},
    {"DisplayableSite", DisplayableSite,	FALSE,	FALSE,	NULL, NULL, NULL, "INTEGER",	{"INTEGER", NULL}},

    /* Array support */
    {"SimpleArray", EVA_MakeArr1,	FALSE, FALSE, NULL, NULL, EVA_MakeArr1_ReturnType, "ARRAY", {"INTEGER", "UNTYPED", NULL}},
    {"SimpleArray", EVA_MakeArr2,	FALSE, FALSE, NULL, NULL, EVA_MakeArr2_ReturnType, "ARRAY", {"INTEGER", "UNTYPED", "UNTYPED", NULL}},
    {"SimpleIntArray", EVA_MakeIntArr1,FALSE, FALSE, NULL, NULL, EVA_MakeIntArr1_ReturnType, "ARRAY", {"INTEGER", "UNTYPED", NULL}},
    {"Array", 	  EVA_MakeArr4,	FALSE, FALSE, NULL, NULL, NULL, "SCALAR[INTEGER]", {NULL}},
    /* This one makes multi-dimensional arrays by specifying each array of data - these can also be multi-dim */
    {"Array", 	  EVA_MakeArr5,	FALSE, FALSE, NULL, NULL, EVA_MakeArr5_ReturnType, "ARRAY", {"SAMEARRAY", "VARIABLE", "SAMEARRAY", NULL}},
    {"Array", 	  EVA_MakeArr3,	FALSE, FALSE, NULL, NULL, EVA_MakeArr3_ReturnType, "ARRAY", {"SAMETYPE", "VARIABLE", "SAMETYPE", NULL}},
    {"IntArray",  EVA_MakeIntArr3,FALSE, FALSE, NULL, NULL, NULL, "INTEGER[INTEGER]", {NULL}},
    {"IntArray",  EVA_MakeIntArr2,FALSE, FALSE, NULL, NULL, EVA_MakeIntArr2_ReturnType, "ARRAY", {"SAMETYPE", "VARIABLE", "SAMETYPE", NULL}},
    {"UnsignedArray",  EVA_MakeIntArr3,FALSE, FALSE, NULL, NULL, EVA_MakeUintArr1_ReturnType, "ARRAY", {NULL}},
    {"UnsignedArray",  EVA_MakeUintArr1,FALSE, FALSE, NULL, NULL, EVA_MakeUintArr1_ReturnType, "ARRAY", {"SAMETYPE", "VARIABLE", "SAMETYPE", NULL}},
    /* This one concatenates the values of each specified array into one array */
    {"ArrayConcat", 	  EVA_ConcatArr,	FALSE, FALSE, NULL, NULL, EVA_ConcatArr_ReturnType, "ARRAY", {"SAMEARRAY", "SAMEARRAY", "VARIABLE", "SAMEARRAY", NULL}},
    {"Ramp",  	  EVA_RampArr1,	FALSE, FALSE, NULL, NULL, EVA_RampArr1_ReturnType, "ARRAY", {"INTEGER", "SAMETYPE", "SAMETYPE", "SAMETYPE", NULL}},
    {"Ramp",  	  EVA_RampBitsArr1,FALSE, FALSE, NULL, NULL, EVA_RampBitsArr_ReturnType, "ARRAY", {"INTEGER", NULL}},
    {"Ramp",  	  EVA_RampBitsArr2,FALSE, FALSE, NULL, NULL, EVA_RampBitsArr_ReturnType, "ARRAY", {"INTEGER", "INTEGER", "INTEGER", NULL}},
    {"SineWave",  EVA_SineArr1, 	FALSE, FALSE, NULL, NULL, EVA_SineArr1_ReturnType, "ARRAY", {"INTEGER", "s", "SAMETYPE", "SAMETYPE", "Hz", "VARIABLE", "Hz", NULL}},
    {"SineWave",  EVA_SineArr2, 	FALSE, FALSE, NULL, NULL, EVA_SineArr2_ReturnType, "ARRAY", {"INTEGER", "s", "SAMETYPE", "SAMETYPE", "Hz", "SAMETYPE", "VARIABLE", "UNTYPED", NULL}},
    {"SineWave",  EVA_SineArr3, 	FALSE, FALSE, NULL, NULL, EVA_SineArr3_ReturnType, "ARRAY", {"INTEGER", "s", "Hz", "SAMETYPE", "SAMETYPE", "Hz", "VARIABLE", "Hz", NULL}},
    {"SineWave",  EVA_SineArr4, 	FALSE, FALSE, NULL, NULL, EVA_SineArr4_ReturnType, "ARRAY", {"INTEGER", "s", "Hz", "SAMETYPE", "SAMETYPE", "Hz", "SAMETYPE", "VARIABLE", "UNTYPED", NULL}},
    {"SineSweep", EVA_SineSweep, 	FALSE, FALSE, NULL, NULL, EVA_SineSweep_ReturnType, "ARRAY", {"INTEGER", "INTEGER", "Hz", "SAMETYPE", "SAMETYPE", "Hz", "Hz", NULL}},
    {"CosineSweep", EVA_CosSweep,	FALSE, FALSE, NULL, NULL, EVA_CosSweep_ReturnType, "ARRAY", {"INTEGER", "INTEGER", "Hz", "SAMETYPE", "SAMETYPE", "Hz", "Hz", NULL}},
    {"ConvertArrayToFloat", EVA_CopyArr,  FALSE, FALSE, NULL, NULL, EVA_ArrToFloat_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"ConvertArrayToInt", EVA_CopyArr,  FALSE, FALSE, NULL, NULL, EVA_ArrToInt_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"ConvertArrayToUnsigned", EVA_CopyArr,  FALSE, FALSE, NULL, NULL, EVA_ArrToUnsigned_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"OnesComp",  EVA_OnesCompArr,FALSE, FALSE, NULL, NULL, EVA_CompArr_ReturnType, "ARRAY", {"ARRAY", "INTEGER", NULL}},
    {"TwosComp",  EVA_TwosCompArr,FALSE, FALSE, NULL, NULL, EVA_CompArr_ReturnType, "ARRAY", {"ARRAY", "INTEGER", NULL}}, 
    {"Spread",    EVA_SpreadArr,FALSE, FALSE, NULL, NULL, EVA_SpreadArr_ReturnType, "ARRAY", {"ARRAY", "INTEGER", NULL}}, 
    {"SumElements", EVA_SumElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", {"VARIABLE", "UNTYPED", NULL}},
    {"MeanElements", EVA_MeanElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", {"VARIABLE", "UNTYPED", NULL}},
    {"MinElements", EVA_MinElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "VARIABLE", "UNTYPED", NULL}},
    {"AbsMinElements", EVA_AbsMinElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "VARIABLE", "UNTYPED", NULL}},
    {"MaxElements", EVA_MaxElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "VARIABLE", "UNTYPED", NULL}},
    {"AbsMaxElements", EVA_AbsMaxElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", { "VARIABLE", "UNTYPED", NULL}},
    {"RangeElements", EVA_RangeElements,	FALSE, FALSE, NULL, NULL, EVA_ElementsFuncs_ReturnType, "UNTYPED", {"VARIABLE", "UNTYPED", NULL}},
    {"IndexMinElements", EVA_IndexMinElements, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", { "ARRAY", NULL}},
    {"IndexMaxElements", EVA_IndexMaxElements, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", { "ARRAY", NULL}},
    {"DFT",        EVA_ArrDFT_DB,  FALSE, FALSE, NULL, NULL, EVA_ArrDFT_DB_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"DFTV",       EVA_ArrDFTVal,  FALSE, FALSE, NULL, NULL, EVA_ArrDFTVal_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"FFT",        EVA_ArrFFT_DB,  FALSE, FALSE, NULL, NULL, EVA_ArrFFT_DB_ReturnType, "ARRAY", {"ARRAY", NULL}},
	{"FFTV",       EVA_ArrFFTVal,  FALSE, FALSE, NULL, NULL, EVA_ArrFFTVal_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"FFTP",       EVA_ArrFFTPower,FALSE, FALSE, NULL, NULL, EVA_ArrFFTPower_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"InvFFT",     EVA_ArrInvFFT,  FALSE, FALSE, NULL, NULL, EVA_ArrInvFFT_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"InvFFTV",    EVA_ArrInvFFTVal, FALSE, FALSE, NULL, NULL, EVA_ArrInvFFTVal_ReturnType, "ARRAY", {"ARRAY", NULL}},

    /* Array versions of the Bit-wise functions - note that these were added primarily because applications engineers 
     * are use to doing bit-wise ops with these functions - with the exception of the first function, "Bit",
     * which shifts, the bit-wise ops have always been available for arrays via the operands AND, OR, XOR and NOT */
    {"Bit",           EVA_ArrBit, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", NULL}},
    {"BitAnd",        EVA_ArrBitAnd1, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", "ARRAY", NULL}},
    {"BitAnd",        EVA_ArrBitAnd2, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"INTEGER", "ARRAY", NULL}},
    {"BitAnd",        EVA_ArrBitAnd3, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", "INTEGER", NULL}},
    {"BitOr",         EVA_ArrBitOr1, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", "ARRAY",NULL}},
    {"BitOr",         EVA_ArrBitOr2, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"INTEGER", "ARRAY",NULL}},
    {"BitOr",         EVA_ArrBitOr3, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", "INTEGER",NULL}},
    {"BitXor",        EVA_ArrBitXor1, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", "ARRAY", NULL}},
    {"BitXor",        EVA_ArrBitXor2, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"INTEGER", "ARRAY", NULL}},
    {"BitXor",        EVA_ArrBitXor3, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", "INTEGER", NULL}},
    {"BitComplement", EVA_ArrBitComplement, FALSE, FALSE, NULL, NULL, EVA_ArrBitOp_ReturnType, "ARRAY", {"ARRAY", NULL}},

 /* Internal routines - should not be used by customers. */

    {"pin", 	pin_to_group,		FALSE, FALSE,	NULL, NULL, NULL, "PIN",		{"SCALAR", NULL}},
    {"strobe", 	Strobe,			TRUE, FALSE,	NULL, NULL, NULL, "SAMETYPE",	{"SAMETYPE", NULL}},
/*    {"FocusRecalibrate", FocusRecalibrate,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{"HIDDEN_REFERENCE", NULL}}, */
    {"WhereStack",	ev_exprWhereStack,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{NULL}},

    {"XGetWindowId",	ev_XGetWindowId,	TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{NULL}},
    {"XUnmapWindow",	ev_XUnmapWindow0,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{NULL}},
    {"XUnmapWindow",	ev_XUnmapWindow1,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{"SCALAR", NULL}},
    {"XMapWindow",	ev_XMapWindow0,	TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{NULL}},
    {"XMapWindow",	ev_XMapWindow1,	TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{"SCALAR", NULL}},
    {"XUnmapSubwindows",ev_XUnmapSubwindows0,TRUE, FALSE,NULL, NULL, NULL, "INTEGER",	{NULL}},
    {"XUnmapSubwindows",ev_XUnmapSubwindows1,TRUE, FALSE,NULL, NULL, NULL, "INTEGER",	{"SCALAR", NULL}},
    {"XMapSubwindows",	ev_XMapSubwindows0,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{NULL}},
    {"XMapSubwindows",	ev_XMapSubwindows1,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{"SCALAR", NULL}},
    {"XSelectInput",	ev_XSelectInput0,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{NULL}},
    {"XSelectInput",	ev_XSelectInput1,TRUE, FALSE,	NULL, NULL, NULL, "INTEGER",	{"SCALAR", NULL}},
    {"XSetPointerMapping",ev_XSetPointerMapping,TRUE, FALSE, NULL, "", NULL, "INTEGER",	{NULL}},

    {"DLCall",		ev_DLCall,	TRUE, FALSE,	NULL, NULL, NULL, "BOOLEAN",	{"STRING", "STRING", NULL}},
    {"Mandelbrot",      Mandelbrot,      FALSE, FALSE, NULL, NULL, NULL, "INTEGER",       {"SCALAR", "SCALAR", "INTEGER", NULL}},

    /* Functions for conversions and operations related to dB and percent in their   */
    /* various flavors. Note that 3 of these functions, dB(V,V), dB(W,W), and dBm(V) */
    /* were already here but had a return type of SCALAR since the dB/dBm types did  */
    /* not exist yet. */
    {"dB", voltsOrAmpsToDb, FALSE, FALSE, NULL, NULL, NULL, "dB", {"V","V", NULL}},
    {"dB", voltsOrAmpsToDb, FALSE, FALSE, NULL, NULL, NULL, "dB", {"A","A", NULL}},
    {"dB", wattsOrVoltsSquaredToDb, FALSE, FALSE, NULL, NULL, NULL, "dB", {"W","W", NULL}},
    {"dB", wattsOrVoltsSquaredToDb, FALSE, FALSE, NULL, NULL, NULL, "dB", {"VV","VV", NULL}},
    {"dB", percentOrPpmToDbForVolts, FALSE, FALSE, NULL, NULL, NULL, "dB", {"%","V", NULL}},
    {"dB", percentOrPpmToDbForVolts, FALSE, FALSE, NULL, NULL, NULL, "dB", {"ppm","V", NULL}},
    {"dB", percentOrPpmToDbForWatts, FALSE, FALSE, NULL, NULL, NULL, "dB", {"%","W", NULL}},
    {"dB", percentOrPpmToDbForWatts, FALSE, FALSE, NULL, NULL, NULL, "dB", {"ppm","W", NULL}},
    {"dBrnC0", dbm0cToDbrnc0, FALSE, FALSE, NULL, NULL, NULL, "dBrnC0", {"dBm0C", NULL}},
    {"dBm0C", dbrnc0ToDbm0c, FALSE, FALSE, NULL, NULL, NULL, "dBm0C", {"dBrnC0", NULL}},
    {"dBm", voltsToDbm, FALSE, FALSE, NULL, NULL, NULL, "dBm", {"V", NULL}},
    {"dBm", valueCast, FALSE, FALSE, NULL, NULL, NULL, "dBm", {"W", NULL}},
    {"Watts", valueCast, FALSE, FALSE, NULL, NULL, NULL, "W", {"dBm", NULL}},
    {"Voltage", powerPlusLoadToVolts, FALSE, FALSE, NULL, NULL, NULL, "V", {"W", "Ohm", NULL}},
           // note that the previous one also allows for calls with dBm instead of W
    {"Voltage", valueCast, FALSE, FALSE, NULL, NULL, NULL, "V", {"dBV", NULL}},
    {"Voltage", valueCast, FALSE, FALSE, NULL, NULL, NULL, "V", {"dBmV", NULL}},
    {"Voltage", valueCast, FALSE, FALSE, NULL, NULL, NULL, "V", {"dBuV", NULL}},
    {"dBV", valueCast, FALSE, FALSE, NULL, NULL, NULL, "dBV", {"V", NULL}},
    {"dBmV", valueCast, FALSE, FALSE, NULL, NULL, NULL, "dBmV", {"V", NULL}},
    {"dBuV", valueCast, FALSE, FALSE, NULL, NULL, NULL, "dBuV", {"V", NULL}},
    {"ppm", valueCast, FALSE, FALSE, NULL, NULL, NULL, "ppm", {"%", NULL}},
    {"ppm", dBToPercentOrPpmForVolts, FALSE, FALSE, NULL, NULL, NULL, "ppm", {"dB", "V", NULL}},
    {"ppm", dBToPercentOrPpmForWatts, FALSE, FALSE, NULL, NULL, NULL, "ppm", {"dB", "W", NULL}},
    {"Percent", valueCast, FALSE, FALSE, NULL, NULL, NULL, "%", {"ppm", NULL}},
    {"Percent", dBToPercentOrPpmForVolts, FALSE, FALSE, NULL, NULL, NULL, "%", {"dB", "V", NULL}},
    {"Percent", dBToPercentOrPpmForWatts, FALSE, FALSE, NULL, NULL, NULL, "%", {"dB", "W", NULL}},

    {"EVP_GetParamValue", EVP_GetParamValueString, FALSE, FALSE, NULL, NULL, NULL, "STRING", {"INTEGER","STRING","SHMPTR",NULL}},
    {"EVP_GetParamValue", EVP_GetParamValueObject, FALSE, FALSE, NULL, NULL, GetParamValueObject_ReturnType, "ANY_OBJECT_REF", {"INTEGER","ANY_OBJECT_REF","SHMPTR",NULL}},
    {"EVP_GetParamValue", EVP_GetParamValue, FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"INTEGER","SAMETYPE","SHMPTR",NULL}},
    {"EVP_GetParamIndex", EVP_GetParamIndex, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", {"INTEGER","INTEGER",NULL}},
    {"EVP_CalcValueRatio", EVP_CalcValueRatioString, FALSE, FALSE, NULL, NULL, NULL, "STRING", {"STRING","SCALAR",NULL}},
    {"EVP_CalcValueRatio", EVP_CalcValueRatioEnum, FALSE, FALSE, NULL, NULL, NULL, "ENUM", {"ENUM","SCALAR",NULL}},
    {"EVP_CalcValueRatio", EVP_CalcValueRatioPin, FALSE, FALSE, NULL, NULL, NULL, "PIN", {"PIN","SCALAR",NULL}},
    {"EVP_CalcValueRatio", EVP_CalcValueRatioArray, FALSE, FALSE, NULL, NULL, NULL, "SAMEARRAY", {"SAMEARRAY","SCALAR",NULL}},
    {"EVP_CalcValueRatio", EVP_CalcValueRatio, FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"SAMETYPE","SCALAR",NULL}},
    {"SelectCalID", EVc_SelectCalID, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", {"CalMethod:","INTEGER","INTEGER",NULL}},

		/* Dlog support */
    {"evDlogBits",         dlog_Var,                        FALSE, FALSE, NULL, NULL, NULL, "INTEGER", {"VARIABLE", "SAMETYPE", NULL}},
    {"GetDatalogState",    expr_GetDatalogState,            TRUE,  FALSE, NULL, "",   NULL, "BOOLEAN", {"BOOLEAN",  NULL}},
    {"GetDatalogState",    expr_GetDatalogStateLocal,       TRUE,  FALSE, NULL, "",   NULL, "BOOLEAN", {"BOOLEAN",  "INTEGER", NULL}},
    {"dlog_text",          expr_dlog_text,                  TRUE,  FALSE, NULL, NULL, NULL, "INTEGER", {"STRING",   "HIDDEN_REFERENCE", NULL}},
    {"debug_text",         expr_debug_text,                 TRUE,  FALSE, NULL, NULL, NULL, "INTEGER", {"STRING",   "HIDDEN_REFERENCE", NULL}},

    /* apps support */
    {"Print",  expr_print,  TRUE, FALSE, NULL, NULL, NULL, "INTEGER", {"STRING", "HIDDEN_REFERENCE",NULL}},
    {"Prompt", expr_prompt, TRUE, FALSE, NULL, NULL, NULL, "BOOLEAN", {"STRING", "BOOLEAN", "STRING","HIDDEN_REFERENCE",NULL}},
    {"CheckOverride",      expr_CheckOverride,  TRUE, FALSE, NULL, "", NULL, "BOOLEAN", {NULL}},
    {"CategoryLookup",     expr_CategoryLookup, TRUE, FALSE, NULL, "", NULL, "INTEGER", {"STRING", "STRING", NULL}},

    {"VoltElement", GetElem, FALSE, FALSE, NULL, NULL, GetElemCastRetType, "V", {"ARRAY", "VARIABLE", "INTEGER", NULL}},
    {"AmpElement",  GetElem, FALSE, FALSE, NULL, NULL, GetElemCastRetType, "A", {"ARRAY", "VARIABLE", "INTEGER", NULL}},
    {"TimeElement", GetElem, FALSE, FALSE, NULL, NULL, GetElemCastRetType, "S", {"ARRAY", "VARIABLE", "INTEGER", NULL}},
    {"FreqElement", GetElem, FALSE, FALSE, NULL, NULL, GetElemCastRetType, "Hz", {"ARRAY", "VARIABLE", "INTEGER", NULL}},
    {"NumElements", NumElem, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", {"ARRAY", NULL}},
    {"GetElement",  GetElem, FALSE, FALSE, NULL, NULL, GetElemRetType, "UNTYPED", {"ARRAY", "VARIABLE", "INTEGER", NULL}},
    {"SetElement",  SetElem, FALSE, FALSE, NULL, NULL, SetElemRetType, "UNTYPED", {"ARRAY", "VARIABLE", "UNTYPED", NULL}},
    {"SetIndexStep",  SetIndexValue, FALSE, FALSE, NULL, NULL, SetIndexRetType, "ARRAY", {"ARRAY", "SAMETYPE", "SAMETYPE", NULL}},
    {"evDefPower", ev_DefPower, FALSE, FALSE, NULL, NULL, NULL, "A", {"PIN", NULL }},
    {"evDefVcc", ev_DefVcc, FALSE, FALSE, NULL, NULL, NULL, "V", {"PIN", NULL }},
    {"evSafeT1", ev_SafeT1, FALSE, FALSE, NULL, NULL, NULL, "S", {"F", "Ohm", NULL }},
    {"evSafeT2", ev_SafeT2, FALSE, FALSE, NULL, NULL, NULL, "S", {"F", "INTEGER", "SCALAR", "A", "INTEGER", NULL }},
    {"evSafeGain", ev_SafeGain, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", {"F", "INTEGER", "HighPowerType:", "A", "INTEGER", NULL }},
    {"evSafeGain", ev_SafeGain, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", {"F", "INTEGER", "PowerType:", "A", "INTEGER", NULL }},
    {"FailingMinorId", FailingMinorId, TRUE, TRUE, NULL, "", NULL, "INTEGER", {"HIDDEN_REFERENCE",NULL}},
    {"FLMIndex", evFLMIndex, FALSE, FALSE, NULL, NULL, NULL, "INTEGER", {"INTEGER","INTEGER","INTEGER","BOOLEAN",NULL}},
    {"NonNullPins", NonNullPins,	FALSE, FALSE,	NULL, "", NULL, "PIN",		{"PIN", NULL}},
    {"Configured", Configured,   FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},
    {"GCD", ev_GCD,FALSE, FALSE, NULL, "", NULL, "SAMETYPE",{"VARIABLE", "SAMETYPE", NULL}},
    {"LCM", ev_LCM,FALSE, FALSE, NULL, "", NULL, "SAMETYPE",{"VARIABLE", "SAMETYPE", NULL}},
    {"PeriodOfFrame", ev_PerOfFrame,FALSE, FALSE, NULL, "", NULL, "S",{"S", "VARIABLE", "S", NULL}},
    {"HardwarePeriodOf", WFC_HardwarePeriodOf, FALSE, FALSE, NULL, NULL, NULL, "s", {"s", NULL}},
    {"AutoRelatePeriodOfFrame", ev_AutoRelatePerOfFrame,FALSE, FALSE, NULL, "", NULL, "S",{"INTEGER", "S", "S", "INTEGER", "VARIABLE", "UNTYPED", NULL}},
    {"MasterClock", utl_MasterClock,FALSE, FALSE, NULL, "", NULL, "SCALAR",{"VARIABLE", "S", NULL}},
    {"ActualPeriod", utl_HardwarePeriod,FALSE, FALSE, NULL, "", NULL, "S",{"SCALAR", "S", "INTEGER", NULL}},
    {"MTDMasterClock", utl_MasterClockMTD,FALSE, FALSE, NULL, "", NULL, "SCALAR",{"VARIABLE", "S", NULL}},
    {"MTDActualPeriod", utl_HardwarePeriodMTD,FALSE, FALSE, NULL, "", NULL, "S",{"SCALAR", "S", "S", "INTEGER", NULL}},
    {"MinPer", utl_MinPer,FALSE, FALSE, NULL, "", NULL, "S",{"S", NULL}},
    {"MasterClockPeriod", utl_ClockPeriod,FALSE, FALSE, NULL, "", NULL, "S",{"SCALAR", NULL}},
    {"MasterClockFrequency", utl_ClockFrequency,FALSE, FALSE, NULL, "", NULL, "Hz",{"SCALAR", NULL}},
    { "evHsioClkPeriod",      ev_HsioClkPeriod,      FALSE, FALSE, NULL, "", NULL, "S",       { "VARIABLE", "UNTYPED", NULL } },
    { "evHsioMNSubRate",      ev_HsioMNSubRate,      FALSE, FALSE, NULL, "", NULL, "INTEGER", { "VARIABLE", "UNTYPED", NULL } },
    { "evHsioHardwarePeriod", ev_HsioHardwarePeriod, FALSE, FALSE, NULL, "", NULL, "S",       { "S",        "INTEGER", NULL } },
    { "evHsioRatioPeriod",    ev_HsioRatioPeriod,    FALSE, FALSE, NULL, "", NULL, "S",       { "S",        "S",       "S", NULL } },
    { "evSerdesProcessSyncWord",ev_SerdesProcessSyncWord,FALSE, FALSE, NULL, "", NULL, "INTEGER", { "VARIABLE", "UNTYPED", NULL } },
    {"DriverBasedExpr", utl_DriverFunc, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", { "INTEGER", "INTEGER", "VARIABLE", "SAMETYPE", NULL } },
    {"WFCDriverBasedExpr", utl_WFCDriverFunc, FALSE, FALSE, NULL, "", NULL, "SAMETYPE", { "INTEGER", "INTEGER", "INTEGER", "VARIABLE", "SAMETYPE", NULL } },
    {"evMaxTerminationClamp", ev_MaxTermClamp,FALSE, FALSE, NULL, "", NULL, "V",{"V", NULL}},
    {"evMinTerminationClamp", ev_MinTermClamp,FALSE, FALSE, NULL, "", NULL, "V",{"V", NULL}},
    {"DiagPinOfFreqMode", evDiagPinOfFreqMode, FALSE, FALSE, NULL, "", NULL, "PIN", {"INTEGER", "PIN", NULL}},
    {"DiagAnyOfFreqMode", evDiagAnyOfFreqMode, FALSE, FALSE, NULL, "", NULL, "BOOLEAN", {"INTEGER", "PIN", NULL}},
    {"PassingSites", PassingSites, TRUE, TRUE, NULL, "", NULL, "BOOLEAN", { NULL }},
    {"ContinueOnFail", ContinueOnFail, TRUE, TRUE, NULL, "", NULL, "BOOLEAN", { "BOOLEAN", "BOOLEAN", "STRING", NULL }},
    {"ContinueOnFail", ContinueOnFail1, TRUE, TRUE, NULL, "", NULL, "BOOLEAN", { "BOOLEAN", "STRING", NULL }},
    {"evConvertToFrequency", evConvertToFreq, FALSE, FALSE, NULL, "", NULL, "Hz", { "S",  NULL }},
    {"evConvertToPeriod",    evConvertToPer,  FALSE, FALSE, NULL, "", NULL, "S",  { "Hz", NULL }},
    {"SameTimingValues", utl_SameTimingValues,FALSE, FALSE, NULL, "", NULL, "S",{"SCALAR", "VARIABLE", "S", NULL}},

    // Added these two functions for even and odd pins.  -mpb- 2004/02/18
    {"EvenChannelOf", EvenChannelOf,FALSE, FALSE, NULL, "", NULL, "PIN", {"INTEGER", "INTEGER", NULL}},
    {"OddChannelOf", OddChannelOf,	 FALSE, FALSE, NULL, "", NULL, "PIN", {"INTEGER", "INTEGER", NULL}},
    {"GetDigitalType", evGetDigitalTypePin, FALSE, FALSE, NULL, "", NULL, "Dig:", {"PIN", NULL}},
    {"GetDigitalType", evGetDigitalTypeSlot, FALSE, FALSE, NULL, "", NULL, "Dig:", {"INTEGER", NULL}},
    {"GetClampLoMin", evGetMinTerminationClampPin, FALSE, FALSE, NULL, "", NULL, "V", {"PIN", NULL}},
    {"GetClampLoMin", evGetMinTerminationClampSlot, FALSE, FALSE, NULL, "", NULL, "V", {"INTEGER", NULL}},
    {"GetClampHiMax", evGetMaxTerminationClampPin, FALSE, FALSE, NULL, "", NULL, "V", {"PIN", NULL}},
    {"GetClampHiMax", evGetMaxTerminationClampSlot, FALSE, FALSE, NULL, "", NULL, "V", {"INTEGER", NULL}},
    {"GetHWBaseline", evGetHWBaselineDig, FALSE, FALSE, NULL, "", NULL, "INTEGER", {"Dig:", NULL}},
    {"GetHWBaseline", evGetHWBaselineStr, FALSE, FALSE, NULL, "", NULL, "INTEGER", {"STRING", NULL}},
    {"PinGroupOf", evPinGroupOf,   FALSE, FALSE,   NULL, "", NULL, "PIN",          {"PIN", NULL}},

    /* Routines for internal tests (not intended for customer usage). These entries have the
       function pointer field NULLed out (otherwise these functions always need to be linked). Test
       routines that intend to use these function entries must stuff the correct procedure pointer
       in the NULLed field. */
    {"is_volatile", NULL /* ev_test_volatile */ , TRUE, FALSE, NULL, NULL, NULL, "SCALAR", {NULL}},
    {"isnt_volatile", NULL /* ev_test_volatile */ , FALSE, FALSE, NULL, NULL, NULL, "SCALAR", {NULL}},

    {"all_variable", NULL /* ev_all_variable */ , FALSE, FALSE, NULL, NULL, NULL, "SCALAR", {"VARIABLE", "SCALAR", NULL}},
    {"v_to_a_variable", NULL /* ev_all_variable */ , FALSE, FALSE, NULL, NULL, NULL, "A", {"VARIABLE", "V", NULL}},
    {"fixed_variable", NULL /* ev_fixed_variable */ , FALSE, FALSE, NULL, NULL, NULL, "SAMETYPE", {"SCALAR", "VARIABLE", "SAMETYPE", NULL}},
    {"", NULL}			       /* Null marks the end of this list */
};				       /* func_table */

int sizeof_tr_func_table( void ) { return ( sizeof( tr_func_table )); }

/*-------------------------------------------
	tr_chk_func_table()
  -------------------------------------------*/
#include "tr_sw_test.h"
int
tr_chk_func_table (boolean)
{
    /* Integrity tests for tr_func_table */
    int failures = 0;

    void tr_init_func_table (boolean);  // implementation in func_param_stack.cxx
    tr_init_func_table (FALSE);
    int jj = 0;
    int ii = 0;
    for (ii = 0; ii < (sizeof (tr_func_table) / sizeof (struct func_table_t)) - 1; ii++) {
	ASSERT (isalpha (tr_func_table[ii].name[0]));
	ASSERT (strlen (tr_func_table[ii].name) < 30 /* arbitrary */ );
	for (jj = 0; tr_func_table[ii].name[jj]; jj++)
	    ASSERT (isalnum (tr_func_table[ii].name[jj]) || (tr_func_table[ii].name[jj] == '_'));
	ASSERT (tr_func_table[ii].func != NULL);

	int same_cnt = 0;

	ASSERT (tr_func_table[ii].return_type != NULL);

	// Make sure that we don't return untyped data
	// NOTE: If there is a return type function, then we have to accept this risk to
	// allow for proper functionality.
	ASSERT (strcmp (tr_func_table[ii].return_type, "UNTYPED") != 0 ||
	    tr_func_table[ii].return_type_func != NULL );

        // D. Snitily - 9/97
        // Changed this so the sametype count is only checked if the return
        // type is SAMETYPE. It is ok to have 1 sametype for a function whose
        // parameters are (VARIABLE, SAMETYPE) and that does not return the SAMETYPE.
	if (strcmp (tr_func_table[ii].return_type, "SAMETYPE") == 0) {
	    same_cnt++;
            for (jj = 0; jj < MAX_NUM_PARAMETERS; jj++) {
                if (tr_func_table[ii].parameters[jj] == NULL)
                    break; 		       /* NULL marks end of parameter list */
                if (strcmp (tr_func_table[ii].parameters[jj], "SAMETYPE") == 0)
                    same_cnt++;
            }			       /* for jj */
            ASSERT (same_cnt != 1);    /* should be 0 or 2 or more */
        }

        // same check for SAMEARRAY
        if (strcmp (tr_func_table[ii].return_type, "SAMEARRAY") == 0) {
	    same_cnt++;
            for (jj = 0; jj < MAX_NUM_PARAMETERS; jj++) {
                if (tr_func_table[ii].parameters[jj] == NULL)
                    break;		       /* NULL marks end of parameter list */
                if (strcmp (tr_func_table[ii].parameters[jj], "SAMEARRAY") == 0)
                    same_cnt++;
            }			       /* for jj */
            ASSERT (same_cnt != 1);    /* should be 0 or 2 or more */
        }
    }				       /* for ii */

    ii = (sizeof (tr_func_table) / sizeof (struct func_table_t)) - 1;	/* Last entry should be
									   NULL */
    ASSERT (tr_func_table[ii].name[0] == '\0');
    ASSERT (tr_func_table[ii].func == NULL);

    return failures;

}				       /* tr_int_func_table() */


/*-------------------------------------------
	Expr::MaxBuiltInFunctionIndex()
  -------------------------------------------*/
int Expr::
MaxBuiltInFunctionIndex()
{
    int function_index = -1;
    for (int table_index = 0; tr_func_table[table_index].name[0]; table_index++) {
	if (tr_func_table[table_index].HyperLink != NULL)
	    function_index++;
    }
    return function_index;
};					/* Expr::MaxBuiltInFunctionIndex() */

/*-------------------------------------------
	Expr::GetBuiltInFunction()
  -------------------------------------------*/
const char* Expr::
GetBuiltInFunction(int index)
{
    int function_index = -1;
    for (int table_index = 0; tr_func_table[table_index].name[0]; table_index++) {
	if (tr_func_table[table_index].HyperLink != NULL) {
	    function_index++;
	    if (function_index == index)
		return tr_func_table[table_index].name;
	}
    }
    return NULL;
};					/* Expr::GetBuiltInFunction() */




/*-------------------------------------------
	ev_install_func()
  -------------------------------------------*/
 /* This is temporary - I need to install a way that customers can add their own functions. This
    routine is used so ART test routines can. */
void
ev_install_func (const char *name, fptr fp)
{
    for (int ii = 0; tr_func_table[ii].name[0]; ii++)
	if (strcmp (name, tr_func_table[ii].name) == 0)
	    tr_func_table[ii].func = fp;
}







