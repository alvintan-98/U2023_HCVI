/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: InstantExpr.cxx -  the expression class.

	Created: Don Organ  May 22, 1991

// 05-05-05  JT Getting value using the site number given ERT#99815
 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <expr.hxx>

/* See the comments in the .hxx file. */

/*-------------------------------------------
	InstantExpr()
  -------------------------------------------*/
boolean 
InstantExpr (const char *expression, const ExprType & new_type, double &result,
             char *result_str, int string_len, ev_SiteNumber sn )
{
    Expr expr;
    expr.FixType(new_type);
    if (expr.Change (expression) == TRUE) {
        result = expr.GetValue ( sn );
        if (result_str != NULL)
            strncpy (result_str, expr.GetValue (NATURAL_FORMAT, sn), string_len);
        return TRUE;
    }				       /* if Change() */
    return FALSE;
};				       /* InstantExpr() */

