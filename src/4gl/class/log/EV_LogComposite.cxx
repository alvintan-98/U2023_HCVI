/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

    Module: EV_LogComposite.cxx - class to provide measurement data container

    Created: Jim Ward, Mar. 15, 1991

    Purpose: See comments in .hxx file.

    History:
        Prototype: JRW 3/15/91

 ***************************************************************************/

#include "EV_LogComposite.hxx"

/*-------------------------------------------
        EV_LogComposite()
  -------------------------------------------*/
EV_LogComposite::
EV_LogComposite() : BaseSharedObject() /* assumes everything will be setup via lower level methods */
{
    TR_DEBUG0 (LOG,BIT_1,0,
	       "ENTER EV_LogComposite::EV_LogComposite ()");

    tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);

    CompositeInit();

    TR_DEBUG0 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::EV_LogComposite ()");
};

/*-------------------------------------------
        EV_LogComposite()
  -------------------------------------------*/
EV_LogComposite::
EV_LogComposite( double value, const ExprType &etype, int meas_result, int meas_color_index )  : BaseSharedObject()
{
    TR_DEBUG0 (LOG,BIT_1,0,
	       "ENTER EV_LogComposite::EV_LogComposite (double value, ExprType etype, int meas_result, int meas_color_index)");
    TR_DEBUG3 (LOG,BIT_1,0,
	       "value = %f, meas_result = %d, meas_color_index = %d",value,meas_result,meas_color_index);

    tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);

    CompositeInit(EVS_TYPE_EXPR);
    SetCompositeData( value, etype, meas_result, meas_color_index);

    TR_DEBUG0 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::EV_LogComposite (double value, ExprType etype, int meas_result, int meas_color_index)");
};

/*-------------------------------------------
        EV_LogComposite()
  -------------------------------------------*/
EV_LogComposite::
EV_LogComposite( int value, int meas_result, int meas_color_index )  : BaseSharedObject()
{
    TR_DEBUG0 (LOG,BIT_1,0,
	       "ENTER EV_LogComposite::EV_LogComposite (int value, int meas_result, int meas_color_index)");
    TR_DEBUG3 (LOG,BIT_1,0,"value = %d, meas_result = %d, meas_color_index = %d",value,meas_result,meas_color_index);

    tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);

    CompositeInit(EVS_TYPE_INT);
    SetCompositeData( value, meas_result, meas_color_index);

    TR_DEBUG0 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::EV_LogComposite (char *str, int meas_result, int meas_color_index)");
};

/*-------------------------------------------
        EV_LogComposite()
  -------------------------------------------*/
EV_LogComposite::
EV_LogComposite( const char *str, int meas_result, int meas_color_index )  : BaseSharedObject()
{
    TR_DEBUG0 (LOG,BIT_1,0,
	       "ENTER EV_LogComposite::EV_LogComposite (char *str, int meas_result, int meas_color_index)");
    TR_DEBUG3 (LOG,BIT_1,0,"str = %s, meas_result = %d, meas_color_index = %d",str,meas_result,meas_color_index);

    tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);

    CompositeInit(EVS_TYPE_STRING);
    SetCompositeData( str, meas_result, meas_color_index);

    TR_DEBUG0 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::EV_LogComposite (char *str, int meas_result, int meas_color_index)");
};

/*-------------------------------------------
        ~EV_LogComposite()
  -------------------------------------------*/
EV_LogComposite::
~EV_LogComposite ()
{
    TR_DEBUG0 (LOG,BIT_1,0,
	       "ENTER EV_LogComposite::~EV_LogComposite ()");

    ClearComposite();

    TR_DEBUG0 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::~EV_LogComposite ()");
};

/*-------------------------------------------
        CompositeInit()
  -------------------------------------------*/
void EV_LogComposite::
CompositeInit (evs_basic_type init_type)
{
    TR_DEBUG0 (LOG,BIT_1,0, "ENTER EV_LogComposite::CompositeInit ()");
    data_type = init_type;
    switch (data_type)
    {
      case EVS_TYPE_EXPR:
	meas_expr = TR_NO_FLOAT;
	break;
      case EVS_TYPE_INT:
	meas_int = TR_NO_INT;
	break;
      case EVS_TYPE_STRING:
	meas_string();
	break;
      default: 
	meas_expr = TR_NO_FLOAT;
	data_type	   = EVS_TYPE_EXPR;
	break;
    }	
				  //expr_type = new ExprType(EXPR_NONE);
    expr_type.SetType(EXPR_NONE);
    result	= EVS_LOG_RESULT_UNKNOWN;
    color_index	= EVS_LOG_COLOR_NONE;
    TR_DEBUG0 (LOG,BIT_1,0, "EXIT EV_LogComposite::CompositeInit ()");
};

/*-------------------------------------------
        SetCompositeData()
  -------------------------------------------*/
boolean EV_LogComposite::
SetCompositeData(double value, const ExprType &etype,int meas_result, int meas_color_index )
{
    boolean ret_val = TRUE;

    TR_DEBUG0 (LOG,BIT_1,0,
	       "ENTER EV_LogComposite::SetCompositeData (double value, ExprType etype,int meas_result, int meas_color_index)");
    TR_DEBUG3 (LOG,BIT_1,0,"value = %f, meas_result = %d, meas_color_index = %d",
	       value,meas_result,meas_color_index);
    if (!SetCompositeResult(meas_result))
       	ret_val	= FALSE;
    else
    {
       	if (!SetCompositeColorIndex(meas_color_index))
	    ret_val = FALSE;
	else
	{
            if (!ValidFundementalType(etype.GetType()))
                ret_val	= FALSE;
            else
            {
		expr_type = etype;
		SetCompositeDataType (EVS_TYPE_EXPR);
		meas_expr = value;
	    }
	}
    }
    TR_DEBUG1 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::SetCompositeData (double value, ExprType etype, int meas_result, int meas_color_index) ret_val = %d",ret_val);
    return ret_val;
};

/*-------------------------------------------
        SetCompositeData()
  -------------------------------------------*/
boolean EV_LogComposite::
SetCompositeData(int value, int meas_result, int meas_color_index)
{
    boolean ret_val = TRUE;

    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::SetCompositeData (int value, int meas_result, int meas_color_index)");
    TR_DEBUG3 (LOG,BIT_1,0,"value = %d, meas_result = %d, meas_color_index = %d",value,meas_result,meas_color_index);
    if (!SetCompositeResult(meas_result))
       	ret_val	= FALSE;
    else
    {
       	if (!SetCompositeColorIndex(meas_color_index))
	    ret_val = FALSE;
	else
	{
	    SetCompositeDataType (EVS_TYPE_INT);
	    meas_int = value;
	}
    }
    TR_DEBUG1 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::SetCompositeData (int value, int meas_result, int meas_color_index) ret_val = %d",ret_val);
    return ret_val;

};

/*-------------------------------------------
        SetCompositeData()
  -------------------------------------------*/
boolean EV_LogComposite::
SetCompositeData(const char* str, int meas_result, int meas_color_index)
{
    boolean ret_val = TRUE;

    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::SetCompositeData (char* str, int meas_result, int meas_color_index)");
    TR_DEBUG3 (LOG,BIT_1,0,"str = %s, meas_result = %d, meas_color_index = %d",str,meas_result,meas_color_index);
    if (str == NULL)
	ret_val	= FALSE;
    else
    {
	if (!SetCompositeResult(meas_result))
	    ret_val = FALSE;
	else
	{
	    if (!SetCompositeColorIndex(meas_color_index))
		ret_val	= FALSE;
	    else
	    {
		SetCompositeDataType (EVS_TYPE_STRING);
		meas_string.strcpy(str, BASE_SHARED_SHMINFO);
	    }
	}
    }
    TR_DEBUG1 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::SetCompositeData (char* str, int meas_result, int meas_color_index) ret_val = %d",ret_val);
    return ret_val;
};

/*-------------------------------------------
        SetCompositeResult()
  -------------------------------------------*/
boolean EV_LogComposite::
SetCompositeResult (int meas_result)
{
    boolean ret_val = TRUE;
    TR_DEBUG0(LOG,BIT_1,0,
	      "ENTER EV_LogComposite::SetCompositeResult (int meas_result)");
    TR_DEBUG1(LOG,BIT_1,0, "meas_result = %d",meas_result);
    
    if ((meas_result >= EVS_LOG_RESULT_UNKNOWN)
	&& (meas_result < EVS_LOG_RESULT_LAST))
	result = meas_result;
    else
	result = ret_val = FALSE;
    
    TR_DEBUG1(LOG,BIT_1,0,
	      "EXIT EV_LogComposite::SetCompositeResult (int meas_result): "
	      "ret_val = %d",ret_val);
    return ret_val;
};

/*-------------------------------------------
        SetCompositeColorIndex()
  -------------------------------------------*/
boolean EV_LogComposite::
SetCompositeColorIndex (int meas_color_index)
{
    boolean ret_val = TRUE;
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::SetCompositeColorIndex (int meas_color_index)");
    TR_DEBUG1 (LOG,BIT_1,0,"meas_color_index = %d",meas_color_index);

    if ((meas_color_index > EVS_LOG_COLOR_NONE) && (meas_color_index < EVS_LOG_COLOR_LAST))
	color_index = meas_color_index;
    else
	ret_val	= FALSE;

    TR_DEBUG1 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::SetCompositeColorIndex (int meas_color_index) ret_val = %d",ret_val);
    return ret_val;
};

/*-------------------------------------------
        SetCompositeDataType()
  -------------------------------------------*/
boolean EV_LogComposite::
SetCompositeDataType (evs_basic_type type_data)
{
    boolean ret_val = TRUE;
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::SetCompositeDataType (evs_basic_type type_data)");
    TR_DEBUG1 (LOG,BIT_1,0,"type_data = %d",type_data);

    switch (type_data)
    {
      case EVS_TYPE_EXPR:
      case EVS_TYPE_INT:
      case EVS_TYPE_STRING:
	data_type = type_data;
	break;
      default: ret_val = FALSE;
    }

    TR_DEBUG1 (LOG,BIT_1,0,
	       "EXIT EV_LogComposite::SetCompositeDataType (evs_basic_type type_data) ret_val = %d",ret_val);
    return ret_val;
};

/*-------------------------------------------
        SetCompositeExprType()
  -------------------------------------------*/
void EV_LogComposite::
SetCompositeExprType (const ExprType &etype)
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::SetCompositeExprType (ExprType etype)");

    expr_type = etype;
    TR_DEBUG1 (LOG,BIT_1,0,"ExprFundementalType  = %d",expr_type.GetType());
    TR_DEBUG1 (LOG,BIT_1,0,"Expr Unit  = %s",expr_type.PrintUnit());
    TR_DEBUG0 (LOG,BIT_1,0,"EXIT EV_LogComposite::SetCompositeExprType (ExprType etype)");

};

/*-------------------------------------------
        ClearComposite()
  -------------------------------------------*/
void EV_LogComposite::
ClearComposite()		/* Descard all data, leave undefined. */
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::ClearComposite()");
    switch (data_type)
    {
      case EVS_TYPE_EXPR:
	meas_expr = 0.0;
	break;
      case EVS_TYPE_INT:
	meas_int = 0;
	break;
      case EVS_TYPE_STRING:
	{
		meas_string();
		
	}
	break;
    }
    data_type	= EVS_TYPE_NONE;
    result	= EVS_LOG_RESULT_UNKNOWN;
    color_index	= EVS_LOG_COLOR_NONE;
    expr_type.SetType(EXPR_NONE);
	
    TR_DEBUG0 (LOG,BIT_1,0,"EXIT EV_LogComposite::ClearComposite()");
};


/*-------------------------------------------
        GetCompositeDataType()
  -------------------------------------------*/
evs_basic_type EV_LogComposite::
GetCompositeDataType()       /* returns data type */ 
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeDataType()");
    TR_DEBUG1 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeDataType() return = %d",data_type);
    return data_type;
};

/*-------------------------------------------
        GetCompositeExprFundamentalType()
  -------------------------------------------*/
ExprFundementalType EV_LogComposite::
GetCompositeExprFundamentalType()       /* returns expression fundamental type */
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeExprFundamentalType()");
    ExprFundementalType etype = expr_type.GetType();
    TR_DEBUG1 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeExprFundamentalType() return = %d",etype);
    return etype;
};

/*-------------------------------------------
        GetCompositeMeasValue()
  -------------------------------------------*/
char *EV_LogComposite::
GetCompositeMeasValue()      /* returns correctly formatted string representing measured value */
			/* assumes data_type has been defined already */
{
#define WRAP_DEPTH 8               /* How many calls to this routine, before a previous output */
			/* is overwritten. Must be a power of 2. */

    static char buffer[WRAP_DEPTH][50];
    int static buffer_index = 0;

    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeMeasValue()");
    buffer_index = (buffer_index + 1) & (WRAP_DEPTH - 1);

    switch (data_type)
    {
      case EVS_TYPE_EXPR:
      {
	  Expr local_expr;           /* Used to do the formatting. */
	  double value = meas_expr;
	  TR_DEBUG1 (LOG,BIT_2,0,"Unit = %s",expr_type.PrintUnit());
	  local_expr.FixType (expr_type);

	  // D. Snitily, LTXun02633 - add code to call value conversion function
	  // before jamming. This assumes that this log object is only created from
	  // test methods which are passed argument values in their external format.
	  // But jam requires assumes values are in their internal format. For
	  // instance, dBVs are converted and stored internally as volts in order to
	  // make them more easily combinable with volts. But if specified as a test
	  // method argument, the test method receives the value converted back into
	  // dBV - and the test method would pass that dBV as the log value.
	  local_expr.Jam (expr_type.ConvertMethodValueToInternal(value));
	  
	  strcpy (buffer[buffer_index], local_expr.GetValue (NATURAL_FORMAT,6)); // 6 significant digits

	  TR_DEBUG1 (LOG,BIT_1,0,
		     "EXIT EV_LogComposite::GetCompositeMeasValue(): return = %s",buffer[buffer_index]);
	  return buffer[buffer_index];
      }
      case EVS_TYPE_INT:
      {
	  int value = meas_int;
	  sprintf (buffer[buffer_index], "%d", value);
	  TR_DEBUG1 (LOG,BIT_1,0,
		     "EXIT EV_LogComposite::GetCompositeMeasValue(): return = %s",buffer[buffer_index]);
	  return buffer[buffer_index];
      }
      case EVS_TYPE_STRING:
      {
	  return meas_string();
      }
      default:
	tr_error_handler( EVERROR, LOG, TR, "ERROR_1_STR",
			  0,__FILE__,__LINE__, "EV_LogComposite::GetCompositeMeasValue Error: Invalid data type");
	TR_DEBUG0 (LOG,BIT_1,0,
		   "EXIT EV_LogComposite::GetCompositeMeasValue(): return = NULL");
	return NULL;	
    }
};

/*-------------------------------------------
        GetCompositeExprMeasValue()
  -------------------------------------------*/
double EV_LogComposite::
GetCompositeExprMeasValue()  /* returns expression measured value */
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeExprMeasValue()");

    if (data_type == EVS_TYPE_EXPR)
    {
    	TR_DEBUG1 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeExprMeasValue() return %f",meas_expr);
	return meas_expr;
    }
    else
    {
        tr_error_handler( EVERROR, LOG, TR, "ERROR_1_STR",
			  0,__FILE__,__LINE__, "EV_LogComposite::GetCompositeExprMeasValue Error: data_type != EVS_TYPE_EXPR");
	TR_DEBUG0 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeExprMeasValue() return TR_NO_FLOAT");
	return TR_NO_FLOAT;
    }
};

/*-------------------------------------------
        GetCompositeIntMeasValue()
  -------------------------------------------*/
int EV_LogComposite::
GetCompositeIntMeasValue()   /* returns integer measured value */
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeIntMeasValue()");

    if (data_type == EVS_TYPE_INT)
    {
        TR_DEBUG1 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeIntMeasValue() return %d",meas_int);
        return meas_int;
    }
    else
    {
        tr_error_handler( EVERROR, LOG, TR, "ERROR_1_STR",
			  0,__FILE__,__LINE__, "EV_LogComposite::GetCompositeIntMeasValue Error: data_type != EVS_TYPE_INT");
        TR_DEBUG0 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeIntMeasValue() return TR_NO_INT");
        return TR_NO_INT;
    }
};

/*-------------------------------------------
        GetCompositeStringMeasValue()
  -------------------------------------------*/
char *EV_LogComposite::
GetCompositeStringMeasValue()/* returns string measured value */
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeStringMeasValue()");

    if (data_type == EVS_TYPE_STRING)
    {
	return meas_string();
    }
    else
    {
        tr_error_handler( EVERROR, LOG, TR, "ERROR_1_STR",
			  0,__FILE__,__LINE__, "EV_LogComposite::GetCompositeStringMeasValue Error: data_type != EVS_TYPE_STRING");
        TR_DEBUG0 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeStringMeasValue() return NULL");
        return NULL;
    }
};

/*-------------------------------------------
        GetCompositeResult()
  -------------------------------------------*/
int EV_LogComposite::
GetCompositeResult()         /* returns result integer */
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeResult()");
    TR_DEBUG1 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeResult(): return = %d",result);
    return result;
};

/*-------------------------------------------
        GetCompositeColorIndex()
  -------------------------------------------*/
int EV_LogComposite::
GetCompositeColorIndex()     /* returns color index integer */
{
    TR_DEBUG0 (LOG,BIT_1,0,"ENTER EV_LogComposite::GetCompositeColorIndex()");
    TR_DEBUG1 (LOG,BIT_1,0,"EXIT EV_LogComposite::GetCompositeColorIndex(): return = %d",color_index);
    return color_index;
};

