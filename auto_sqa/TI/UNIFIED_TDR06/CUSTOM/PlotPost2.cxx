//******************************************************************************
//
//  Module : PlotPost2.cxx
//  Purpose: Source file for PlotPost2
//
//******************************************************************************


// IMPORT LIBRARIES ************************************************************

#include "PlotPost2.hxx"
#include "PlotPost2.mid"
#include <evc_Objects.hxx>
static int mycounter;
extern ev_SiteNumber ev_ExprSite;               /* Expression processor will stuff this with the
                                                   site that is being executed */

//------------------------------------------------------------------------------
int PlotPost2::
Execute( void )
{
    int PointRes = evc_RunTime::GetVariancePointResult ();
    int Event = evc_RunTime::GetCharEvent ();

    switch (Event) {
	case EVS_CHAR_START_EVENT: 			/* Char engine beginning */
	    evc_RunTime::SetCharOutput (TRUE);		/* Supress Char output */
// fprintf (stdout, "StartEvent for site %d : Dep %s, Indep %s\n", ev_ExprSite, 
//		EV_NS (evc_RunTime::GetDepAxisName()),
//		EV_NS (evc_RunTime::GetIndepAxisName()));
	    fprintf (stdout, "\n");
        mycounter=0;
	    break;
	case EVS_CHAR_END_EVENT:			/* Char engine ending */
	    evc_RunTime::SetCharOutput (FALSE);		/* Re-enable Char output */
	    break;
	case EVS_CHAR_SETUP_EVENT:			/* Ready of Axis object */
        mycounter=0;
	    break;
	case EVS_CHAR_RESTORE_EVENT:			/* Restor of Axis object */
	    break;
	case EVS_CHAR_EXECUTION:			/* Normal reporting point */
	    {
    		evR_CharPoint Points = evc_RunTime::GetCharPoints ();
		if (Points.DepPoint == 0) {		/* Start of the row */
		    if (Points.IndepPoint == 0) {	/* Start of the plot */
		    	fprintf (stdout, "\n");
			const char *THname = evc_RunTime::GetThreadName ();
			if (THname != NULL) {
			    evc_Thread Thread (THname);
			    int PatRow = Thread.GetPatternRow ();
			    if (PatRow < 1) {		/* First row or no pat rows */
				fprintf (stdout, "\n");
				evc_Axis Iaxis (evc_RunTime::GetIndepAxisName ());
				const char *IParam = Iaxis.GetSendTo (0, 0);
				evc_Axis Daxis (evc_RunTime::GetDepAxisName ());
				const char *DParam = Daxis.GetSendTo (0, 0);
			    	fprintf (stdout, "Site %d: Plot of %s vs. %s on Thread %s\n", ev_ExprSite,
					EV_NS (IParam), EV_NS (DParam), EV_NS (THname));
			    }
			    if (PatRow >= 0)
				fprintf (stdout, "\nPattern %s", EV_NS (Thread.GetPatRowPatternName (PatRow)));
			}
		    }
		    fprintf (stdout, "\n");
		    if (Points.IndepPoint != 0xFFFF) {	/* Display the Indep parameter */
		    	evc_Axis Iaxis (evc_RunTime::GetIndepAxisName ());
		    	const char *Param = Iaxis.GetSendTo (0, 0);
		    	if (Param != NULL) {
		    	    double Val = Iaxis.GetValue (0);
		    	    const char *AxisTitle = Iaxis.GetTitle ();
			    const char *Units = Iaxis.GetVarianceUnit (0);
			    fprintf (stdout, " %12s%s | ", feng (Val, 0), (Units != NULL) ? Units : "");
			}
		    }
		    else {				/* This is the beginning of a margin, not plot */
		    	fprintf (stdout, "\n");
			const char *THname = evc_RunTime::GetThreadName ();
			if (THname != NULL) {
			    evc_Thread Thread (THname);
			    int PatRow = Thread.GetPatternRow ();
			    if (PatRow < 1) {		/* First row or no pat rows */
				fprintf (stdout, "\n");
				evc_Axis Daxis (evc_RunTime::GetDepAxisName ());
				const char *DParam = Daxis.GetSendTo (0, 0);
			    	fprintf (stdout, "Site %d: Scan of %s on Thread %s\n\n", ev_ExprSite,
					EV_NS (DParam), EV_NS (THname));
			    }
			    if (PatRow >= 0)
				fprintf (stdout, "Pattern %s\n    ", EV_NS (Thread.GetPatRowPatternName (PatRow)));
			}
		    }
		}
        mycounter++;
//        double EndTime = ev_GetTime() + 5e-3; 
//        for (int ii = 0; ii < 100000; ii++) if (ev_GetTime () > EndTime) break;
		fprintf (stdout, ":BP%d/%d:%c", mycounter,WHICH_BREAK_POINT,PointRes == 0 ? '.' : '*');/* ,mycounter */

        if (PointRes == 0 && mycounter==WHICH_BREAK_POINT) EV_BreakPoint("WE GOT A FAIL");
	    }
	    break;
	default:
	    break;
    }
    return 0;
}


//void EV_BreakPoint (char *name)                // forward reference to function 
//
//{        // in your function based on whatever conditions... 
//
//        if (whatever_conditions) 
//                EV_BreakPoint ("Fail Search when I shouldn't"); 
//
//}

//------------------------------------------------------------------------------
void PlotPost2::
ProgramLoad( void )
{
}

//------------------------------------------------------------------------------
void PlotPost2::
ProgramUnLoad( void )
{
}

//------------------------------------------------------------------------------
void PlotPost2::
ProcessStart( void )
{
}

//------------------------------------------------------------------------------
void PlotPost2::
ProcessEnd( void )
{
}

//------------------------------------------------------------------------------
void PlotPost2::
ResetRecover( void )
{
}

//------------------------------------------------------------------------------
const char* PlotPost2::
CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
}

