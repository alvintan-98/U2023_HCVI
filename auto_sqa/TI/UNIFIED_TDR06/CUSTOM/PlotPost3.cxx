//******************************************************************************
//
//  Module : PlotPost3.cxx
//  Purpose: Source file for PlotPost3
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "PlotPost3.hxx"
#include "PlotPost3.mid"
#include <evc_Objects.hxx>

extern ev_SiteNumber ev_ExprSite;               /* Expression processor will stuff this with the
                                                   site that is being executed */

//------------------------------------------------------------------------------

int PlotPost3::
Execute( void )
{
    int PointRes = evc_RunTime::GetVariancePointResult ();
    int Event = evc_RunTime::GetCharEvent ();
    switch (Event) {
	case EVS_CHAR_START_EVENT: 			/* Char engine beginning */
	    evc_RunTime::SetCharOutput (TRUE);		/* Supress Char output */
	    fprintf (stdout, "\n");
	    break;
	case EVS_CHAR_END_EVENT:			/* Char engine ending */
	    evc_RunTime::SetCharOutput (FALSE);		/* Re-enable Char output */
	    break;
	case EVS_CHAR_SETUP_EVENT:			/* Ready of Axis object */
	    break;
	case EVS_CHAR_RESTORE_EVENT:			/* Restor of Axis object */
	    break;
	case EVS_CHAR_EXECUTION:			/* Normal reporting point */
	    {
		double Val = 0.0;
		const char *DepName = evc_RunTime::GetDepAxisName ();
		if (DepName != NULL) {
		    evc_Axis Daxis (evc_RunTime::GetDepAxisName ());
		    Val = Daxis.GetValue(0);
		}
		else {
		     const char *IndName = evc_RunTime::GetIndepAxisName ();
		     if (IndName != NULL) {
			evc_Axis Iaxis (evc_RunTime::GetIndepAxisName ());
		    	Val = Iaxis.GetValue(0);
		    }
	 	}
		fprintf (stdout, "%12sS : %c", feng (Val, 0), PointRes == 0 ? '.' : '*');
        if (PointRes == 0 && Val>8.2e-9) EV_BreakPoint("WE GOT A FAIL");
	    }
	    break;
	default:
	    break;
    }
    return 0;
}

//------------------------------------------------------------------------------
void PlotPost3::
ProgramLoad( void )
{
}

//------------------------------------------------------------------------------
void PlotPost3::
ProgramUnLoad( void )
{
}

//------------------------------------------------------------------------------
void PlotPost3::
ProcessStart( void )
{
}

//------------------------------------------------------------------------------
void PlotPost3::
ProcessEnd( void )
{
}

//------------------------------------------------------------------------------
void PlotPost3::
ResetRecover( void )
{
}

//------------------------------------------------------------------------------
const char* PlotPost3::
CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
}

