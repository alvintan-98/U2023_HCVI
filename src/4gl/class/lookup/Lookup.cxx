/*************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: <name and brief description>

	Created: <date and author>

	Purpose: <a description for someone who doesn't know what
		this module does, or why it was developed>

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/


#include <stdlib.h>
#include <Levels.hxx>
#include <EVO_Option.hxx>

#define NEW_EXPR_SYNTAX (tr_sp->new_expr_name_syntax)


ExprPtr Levels::
Lookup__vtl (char *resource, char *title, char *, char *, char *)
{
    TR_DEBUG1 (LOOKUP, BIT_5, 0, "ENTER Levels::Lookup__vtl(),this=%s", Id ());

    if ((title != NULL) && (resource != NULL)) {
	int ii = 0, jj = 0;
	int size = Column.GetSize ();
	boolean done = FALSE;

	while ((ii < size) && !done) {
	    LevelsColumn *cc = Column[ii].dref ();

	    EVResource evr ((EVResource::EVResourceTypes) cc->GetColumnType ());
	    jj = evr.GetResourceLabelIndex (resource);

	    if ((cc != NULL) && (jj >= 0)) {
		char *temp = (char *) cc -> GetTitle ();

		if (temp != NULL)
		    if (strcmp (title, temp) == 0)
			done = TRUE;
		    else
			ii++;
		else
		    ii++;
	    }
	    else
		ii++;
	}
	if ((done) && (ii >= 0) && (jj >= 0))
	    return ExprPtr (*GetCell (ii, jj));
	else
	    return ExprPtr::SHMNULL();
    }
    return ExprPtr::SHMNULL();
}

ExprPtr Loadboard::
Lookup__vtl (char *, char *, char *, char *, char *)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG1 (LOOKUP, BIT_5, 0, "ENTER Loadboard::Lookup__vtl(),this=%s", Id ());
    return ExprPtr(AllPins.dref());
}

ExprPtr EVO_Pin::
Lookup__vtl (char *, char *, char *, char *, char *)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG1 (LOOKUP, BIT_5, 0, "ENTER EVO_Pin::Lookup__vtl(),this=%s", Id ());
    return Pin;
}

ExprPtr EVO_PinGroup::
Lookup__vtl (char *, char *, char *, char *, char *)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG1 (LOOKUP, BIT_5, 0, "ENTER EVO_PinGroup::Lookup__vtl(),this=%s", Id ());
    return ExprPtr(PinExpr.dref());
}

ExprPtr EVO_Option::
Lookup__vtl (char *, char *, char *, char *, char *)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG1 (LOOKUP, BIT_5, 0, "ENTER EVO_Option::Lookup__vtl(),this=%s", Id ());
    Expr *cell = GetContent ();
    if (cell != NULL)
	return ExprPtr (*cell);
    else
	return ExprPtr::SHMNULL();
}

/*-------------------------------------------
    internal_Lookup()
  -------------------------------------------*/
static ExprPtr
internal_Lookup (char *q0, char *q1, char *q2, char *q3, char *q4, char *q5)
{
    ExprPtr rval = ExprPtr::SHMNULL();
    char *aa= NULL;
    char *bb= NULL;
    char *cc= NULL;
    char *dd= NULL;
    char *ee= NULL;			       /* aa,bb,cc,dd,ee are used to position the arguments correctly for
				          a call to Lookup__vtl() which is a virtual function on a
				          base symbol */
    BaseSymbol *symbol = TR_FindSymbol (q0, EV_NOTHING);

	if (NEW_EXPR_SYNTAX) {
		aa = q1;
		bb = q2;
		cc = q3;
		dd = q4;
		ee = q5;
	} else { /* Old way */
		if ((symbol == NULL) || (symbol -> GetType () == EV_RESERVED_WORD)) {
			symbol = TR_FindSymbol (q2, EV_NOTHING);
			if ((symbol != NULL) && (symbol -> GetType () != EV_RESERVED_WORD)) {
				aa = q0;
				bb = q1;
				cc = q3;
				dd = q4;
				ee = q5;
			}
		} else {
			aa = q1;
			bb = q2;
			cc = q3;
			dd = q4;
			ee = q5;
		}
	}	/* if NEW_EXPR_SYNTAX else Old way */

    TR_DEBUG7 (LOOKUP, BIT_5, 0, "\tIn Lookup(%s,%s,%s,%s,%s,%s): symbol=%s",
	       q0, q1, q2, q3, q4, q5, symbol ? symbol -> Id () : NULL);
    if ((symbol != NULL) && (symbol -> GetType () != EV_RESERVED_WORD)) {
		TR_DEBUG1 (LOOKUP, BIT_5, FALSE, "\tLOOKING UP %s", symbol -> Id ());
		rval = symbol -> Lookup (aa, bb, cc, dd, ee);
	}
    TR_DEBUG1 (LOOKUP, BIT_5, FALSE, "EXIT  internal_Lookup()=%s\n", rval.to_cmd_line ());
    return rval;
}

ExprPtr
Lookup (char *q0, char *q1, char *q2, char *q3, char *q4, char *q5)
{

    TR_DEBUG6 (LOOKUP, BIT_2, 0, "Enter Lookup(%s,%s,%s,%s,%s,%s)", q0, q1, q2, q3, q4, q5);

    ExprPtr ptr = internal_Lookup (q0, q1, q2, q3, q4, q5);

    if (TR_DEBUG (LOOKUP, BIT_3, FALSE)) {
	if (ptr.dref () != NULL) {
	    fprintf (stderr, "\n");
	    (ptr.dref ()) -> DebugDump (stderr);
	    fprintf (stderr, "\n");
	}
	else
	    fprintf (stderr, "\treturned expression is SHMNULL\n");
    }

    TR_DEBUG7 (LOOKUP, BIT_2, 0, "Exit  Lookup(%s,%s,%s,%s,%s,%s)=%s", q0, q1, q2, q3, q4, q5, ptr.to_cmd_line ());
    return ptr;
}

