// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Expr.cxx                                              *
// *                                                                               *
// *  Created:  06/30/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library EXPRESSION menu API.*
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R10   06/30/98  CEA    LTXsj21787 - Create an expression API to    *
// *                                   support operator and system variables.      *
// *********************************************************************************

#include "enVaccessLib.hxx"
#include "Log.hxx"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include "include/sts.hxx"

static const char *EAL_convert_lot_status_test(const char *string)
{
    struct LotStatusTestExprXForm {
        const char *from;
        const char *to;
    };
    static LotStatusTestExprXForm LotStatusTestXForm[] = {
        { "EV_LOT_TEST:EV_NEW_TEST",		"'NewTest'" },
        { "EV_LOT_TEST:EV_RETEST",		"'ReTest'" },
        { "EV_LOT_TEST:EV_UNKNOWN_TEST",	"'UnKnownTest'" }
    };

    if ((string != NULL) && (*string != '\0')) 
        for (int ii = 0; ii < EV_DIM(LotStatusTestXForm); ii++)
            if (strstr(string, LotStatusTestXForm[ii].from) != NULL)
                return LotStatusTestXForm[ii].to;
    return string;
}

// =================================================================================
// =                                                                               =
// =                       System and Operator Variables                           =
// =                                                                               =
// =================================================================================

boolean EAL_set_expression( const char *expr_name, const char *expr_value, STS &sts )
{
  SharedMemory::lock shmLock;

  char *result_string = NULL;
  double result = 0;
  boolean status;

  Expr *our_expression = BaseSymbol::ExprLookup( expr_name );
  TR_DEBUG1(ENVIF, BIT_8, 0, "set_expression: our_expression=%s", our_expression==NULL?"NULL":our_expression->Id()); 

  if( our_expression != NULL )
  {
    if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(our_expression))
        return TRUE;

    const char *vexpr_value = expr_value;
    if ((strcmp(expr_name, "TestProgData.LotStatusTest") == 0) && (expr_value != NULL) && (strstr(expr_value, "EV_LOT_TEST:") != NULL))	// ERT 170321 - need to translate this to string
        vexpr_value = EAL_convert_lot_status_test(expr_value);
    // If the expression is an output expression, always use Jam() instead of Change().
    // Using Jam() because we want to reserved HAS_POUND
    if (our_expression->IsStatusFlagSet (OUTPUT_EXPR) &&
        our_expression->IsStatusFlagSet( HAS_POUND ))
    {

      switch (our_expression->GetFundementalType())
      {
      case EXPR_STRING:
      {
         EV_String value( vexpr_value );
         if(( value[0] == '\'' ) && ( value[value.length()-1] == '\'' ))
         {
            value.removeHead( 1 );
            value.removeTail( 1 );
         }
	  our_expression->JamString( value );
	  break;
      }
      default:
	  Expr e;
	  e.Change( vexpr_value );

          // SPR112154 -- because expression has not type set yet, but the
          // expr_value is of type EXPR_STRING, we need to cover that part.
          if( e.GetFundementalType() == EXPR_STRING )
             our_expression->JamString( e.GetValue( NATURAL_FORMAT ));
          else
	      our_expression->SetNeedsParse();  //SPR 125829
	      our_expression->Jam( e.GetValue( NATURAL_FORMAT ) );
	  break;
      }	  
    }
    else
    {
      our_expression->Change( vexpr_value );
    }

    status = TRUE;
    return status;
  }
  else
  {   
    sts.error(STS_ERROR,"The expression '%s' cannot be found in the system.",expr_name);
    status = FALSE;
    return status;
  }
}//end EAL_set_expression()


//------------------------------------------------------------------------------
boolean EAL_get_expression( const char *expr_name, ev_ExprDisplayMode display_mode, const char *&expr_value, STS &sts )
{
  SharedMemory::lock shmLock;

  boolean status;

  Expr *our_expression = BaseSymbol::ExprLookup( expr_name );
  TR_DEBUG1(ENVIF, BIT_8, 0, "get_expression: our_expression=%s", our_expression==NULL?"NULL":our_expression->Id());

    if( our_expression != NULL )
    {
      if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(our_expression))
        return TRUE;

      expr_value = our_expression->DisplayCell(display_mode);

      if(expr_value == NULL)
	expr_value = "";

      status = TRUE;
      return status;
    }//end if( our_expression != NULL )

    sts.error(STS_ERROR,"The expression '%s' cannot be found in the system.",expr_name);
    expr_value = "";
    status = FALSE;
    return status;
}//end EAL_set_expression()


//------------------------------------------------------------------------------
boolean EAL_set_expression(const std::string &exprName, const std::vector<std::string> &exprValues, STS &sts)
{
  SharedMemory::lock shmLock;

  ev_SiteInfo &SelectedSites = EV_CURTP -> GetSelectedSites ();
  ev_SiteNumber LastSite = SelectedSites.GetMaxSite () + 1;

  boolean status(FALSE);

  if (LastSite > exprValues.size())
  {
      sts.error(STS_ERROR,"The expression '%s' has exprValues of size %d. Need number of selected sites (%d).",exprName.c_str(), exprValues.size(), LastSite);
      return status;
  }

  const char *expr_name = exprName.c_str();
  Expr *our_expression = BaseSymbol::ExprLookup( expr_name );
  TR_DEBUG1(ENVIF, BIT_8, 0, "set_expression: our_expression=%s", our_expression==NULL?"NULL":our_expression->Id()); 

  if( our_expression != NULL )
  {
    if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(our_expression))
      return TRUE;

    bool firstSite(false);
    ev_SiteIterator Iter (SelectedSites);
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
    {
      const char *expr_value = exprValues[site].c_str();
      const char *vexpr_value = expr_value;
      if ((strcmp(expr_name, "TestProgData.LotStatusTest") == 0) && (expr_value != NULL) && (strstr(expr_value, "EV_LOT_TEST:") != NULL))	// ERT 170321 - need to translate this to string
        vexpr_value = EAL_convert_lot_status_test(expr_value);
      // If the expression is an output expression, always use Jam() instead of Change().
      // Using Jam() because we want to reserved HAS_POUND
      if (our_expression->IsStatusFlagSet (OUTPUT_EXPR) &&
        our_expression->IsStatusFlagSet( HAS_POUND ))
      {
        // We need to make sure that any write to PartText causes a change of the expression so the value
        // does not get cleared in the start of test event. If the same values are sent in which can happen
        // in a retest situation, the expression will not realize a change.
        if (strstr(expr_name, "PartText") == NULL)
            firstSite = true; 
	  
	switch (our_expression->GetFundementalType())
	{
	case EXPR_STRING:
	  {
	    EV_String value( vexpr_value );
	    if(( value[0] == '\'' ) && ( value[value.length()-1] == '\'' ))
	    {
	      value.removeHead( 1 );
	      value.removeTail( 1 );
	    }
            if (firstSite == false) {	// This block insures the PartText expression changes during a retest (same data)
                our_expression->JamString( "", site );
                firstSite = true;
            }
	    our_expression->JamString( value, site );
	    break;
	  }
	default:
	  Expr e;
	  e.Change( vexpr_value );

          // SPR112154 -- because expression has not type set yet, but the
          // expr_value is of type EXPR_STRING, we need to cover that part.
          if( e.GetFundementalType() == EXPR_STRING )
	      our_expression->JamString( e.GetValue( NATURAL_FORMAT ), site );
          else
	  {
	    our_expression->SetNeedsParse();  //SPR 125829
	    our_expression->Jam( e.GetValue( NATURAL_FORMAT ), site );
	  }
	  break;
	}	 
      } 
      else
      {
	if (firstSite == false)
	{
	  our_expression->Change( vexpr_value );
	  firstSite = true;
	}

	// Create a new expression for each site data.
	// then JamString or Jam the temp expression value into the new expression 
	Expr e;
	e.Change( vexpr_value );
	if( e.GetFundementalType() == EXPR_STRING )
	    our_expression->JamString( e.GetValue( NATURAL_FORMAT ), site );
	else
	{
	  our_expression->SetNeedsParse();  //SPR 125829
	  our_expression->Jam( e.GetValue( NATURAL_FORMAT ), site );  // JPHELP should this be within else?
	}
      }		
    }
    status = TRUE;
  }
  else
  {   
    sts.error(STS_ERROR,"The expression '%s' cannot be found in the system.",exprName.c_str());
    status = FALSE;
  }
  return status;
}


//------------------------------------------------------------------------------
int EAL_isLogDefined( const char* the_name )
{
   SharedMemory::lock shmLock;
   return( TR_FindSymbol( the_name, EV_LOG ) != NULL );
} // EAL_isLogDefined */

//------------------------------------------------------------------------------
int EAL_LogNumColumns( const char* the_name )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? ( log->GetMaxColumnIndex() + 1 ) : 0 );
} // EAL_LogNumColumns */

//------------------------------------------------------------------------------
int EAL_LogNumRows( const char* the_name, int the_col )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? ( log->GetMaxRowIndex( the_col ) + 1 ) : 0 );
} // EAL_LogNumRows */

//------------------------------------------------------------------------------
int EAL_LogGetIntData( const char* the_name, int  the_col, int the_row,
		       int         the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->GetIntValue( the_col, the_row, the_site ) : -1 );
} // EAL_LogGetIntData */

//------------------------------------------------------------------------------
double EAL_LogGetDoubleData( const char* the_name, int  the_col, int the_row,
			     int         the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->GetFloatValue( the_col, the_row, the_site ) : TR_NO_FLOAT );
} // EAL_LogGetDoubleData */

//------------------------------------------------------------------------------
char* EAL_LogGetStringData( const char* the_name, int  the_col, int the_row,
			    int         the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( (char *)(log ? log->GetString( the_col, the_row, the_site ) : "" ));
} // EAL_LogGetStringData */

//------------------------------------------------------------------------------
int EAL_LogGetData( const char* the_name,         int the_col, int* the_storage,
		    int         the_storage_size, int the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->GetDataStorage( the_col, the_storage, the_storage_size,
				      the_site ) : 0 );
} // EAL_LogGetData */

//------------------------------------------------------------------------------
int EAL_LogGetData( const char* the_name,         int the_col, double* the_storage,
		    int         the_storage_size, int the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->GetDataStorage( the_col, the_storage, the_storage_size,
				      the_site ) : 0 );
} // EAL_LogGetData */

//------------------------------------------------------------------------------
int EAL_LogGetData( const char* the_name,         int the_col, const char* the_storage[],
		    int         the_storage_size, int the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->GetDataStorage( the_col, the_storage, the_storage_size,
				      the_site ) : 0 );
} // EAL_LogGetData */

//------------------------------------------------------------------------------
int EAL_LogSetData( const char* the_name, int the_col, int the_row,
		    int         the_data, int the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->SetValue( the_col, the_row, the_data, the_site ) : 0 );
} // EAL_LogSetData */

//------------------------------------------------------------------------------
int EAL_LogSetData( const char* the_name, int the_col, int the_row,
		    double      the_data, int the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->SetValue( the_col, the_row, the_data, the_site ) : 0 );
} // EAL_LogSetData */

//------------------------------------------------------------------------------
int EAL_LogSetData( const char* the_name, int the_col, int the_row,
		    char*       the_data, int the_site )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   return( log ? log->SetValue( the_col, the_row, the_data, the_site ) : 0 );
} // EAL_LogSetData */

//------------------------------------------------------------------------------
void EAL_LogResetData( const char* the_name )
{
   SharedMemory::lock shmLock;
   EVO_Log* log = ( EVO_Log* )TR_FindSymbol( the_name, EV_LOG );
   if( log ) log->clear();
} // EAL_LogResetData */

