//******************************************************************************
//
//  Module : DlogFunction2.cxx
//  Purpose: Source file for DlogFunction2
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "DlogFunction2.hxx"
#include "DlogFunction2.mid"
#include <ev_datalog.hxx>

//------------------------------------------------------------------------------
void DlogFunction2::
Setup(EV_SetupDlog&, FILE*, boolean, void*)
{
}

//------------------------------------------------------------------------------
void DlogFunction2::
ProgramLoad( void )
{
}

//------------------------------------------------------------------------------
void DlogFunction2::
ProgramUnLoad( void )
{
}

//------------------------------------------------------------------------------
void DlogFunction2::
ProcessStart( void )
{
}

//------------------------------------------------------------------------------
void DlogFunction2::
ProcessEnd( void )
{
}

//------------------------------------------------------------------------------
void DlogFunction2::
ResetRecover( void )
{
}

//------------------------------------------------------------------------------
void DlogFunction2::
DefaultFmt(EV_DlogType dltype, EV_DlogBase &dlog, FILE *fout, boolean, void *)
{
    switch(dltype) {
	case EV_DLSetup:                                 /* EV_SetupDlog class */
	case EV_DLExecStart:                             /* EV_ExecStartDlog class */
	case EV_DLExecEnd:                               /* EV_ExecEndDlog class */
	case EV_DLStartTest:                             /* EV_TestDlog class */
	case EV_DLEndTest:                               /* EV_EndOfTestDlog class */
	case EV_DLReset:                                 /* EV_ResetDlog class */
	case EV_DLSummary:                               /* EV_SummaryDlog class */
	case EV_DLWafer:                                 /* EV_WaferDlog class */
	case EV_DLCharacterize:                          /* EV_CharacterizeDlog class */
	case EV_DLRelease:                               /* EV_ReleaseDlog class */
	case EV_DLTestVoltagePMU:                        /* EV_VoltagePMUDlog class */
	case EV_DLTestVoltageADC:                        /* EV_VoltageAdcDlog class */
	case EV_DLTestCurrentPMU:                        /* EV_CurrentPMUDlog class */
	case EV_DLTestCurrentPS:                         /* EV_CurrentPSDlog class */
	case EV_DLTestCurrentPSPattern:                  /* EV_CurPSPatDlog class */
	case EV_DLTestPatterns:                          /* EV_PatsDlog class */
	case EV_DLTestPins:                              /* EV_PinsDlog class */
	case EV_DLTestPinsSeq:                           /* EV_PSeqDlog class */
	case EV_DLTestPinType:                           /* EV_PinsTypeDlog class */
	case EV_DLTestFloat:                             /* EV_FloatDlog class */
	case EV_DLTestInt:                               /* EV_IntDlog class */
	case EV_DLTestCapacitance:                       /* EV_CapacitanceDlog class */
	case EV_DLText:                                  /* EV_TextDlog class */
	case EV_DLTestLinearity:                         /* EV_LinearityDlog class */
	case EV_DLTestFrequency:                         /* EV_FrequencyDlog class */
	case EV_DLTestRedundancy:                        /* EV_RedundancyDlog class */
	default:				/* catch any future events */
	    {
		EV_DlogCustomStr *CS = (EV_DlogCustomStr *)dlog.GetCustomData();
		if ((CS != NULL) && (dlog.GetDLogSiteNum() == dlog.GetDLogSiteInfo().GetMaxSite()))
		    CS -> Print(fout);
	    }
	    break;
    }
} 

//------------------------------------------------------------------------------
static unsigned64 TotalCycles[ev_MaxSite+1] = { 0 };

void DlogFunction2::
GenericEvent(EV_DlogType dltype, EV_DlogBase &dlog, FILE *, boolean)
{
    ev_SiteNumber site = dlog.GetDLogSiteNum();
    switch(dltype) {
	case EV_DLSetup:                                 /* EV_SetupDlog class */
	case EV_DLExecStart:                             /* EV_ExecStartDlog class */
	case EV_DLExecEnd:                               /* EV_ExecEndDlog class */
	case EV_DLReset:                                 /* EV_ResetDlog class */
	case EV_DLSummary:                               /* EV_SummaryDlog class */
	case EV_DLWafer:                                 /* EV_WaferDlog class */
	case EV_DLRelease:                               /* EV_ReleaseDlog class */
	    break;
	case EV_DLStartTest:                             /* EV_TestDlog class */
	    TotalCycles[site] = 0;
	    break;
	case EV_DLEndTest:                               /* EV_EndOfTestDlog class */
	    {
		EV_DlogCustomStr *CS = (EV_DlogCustomStr *)dlog.GetCustomData();
		if (CS == NULL) {
		    CS = new EV_DlogCustomStr();
		    dlog.AddCustomData(*CS);
		}
		if (CS != NULL) {
		    ev_SiteIterator Iter(dlog.GetDLogSiteInfo());
		    boolean first = TRUE;
		    for (int sn = Iter.Start(); !Iter.Done(); sn = Iter.Next()) {
			if (first)
		    	    CS -> FmtPrint("Event %20s, Site %d, TotalCycles = %lld\n", EV_DlogTypeName(dltype), sn, TotalCycles[sn]);
			else
		    	    CS -> FmtPrint("      %20s, Site %d, TotalCycles = %lld\n", "", sn, TotalCycles[sn]);
			first = FALSE;
		    }
		}
	    }
	    break;
	case EV_DLTestPatterns:                          /* EV_PatsDlog class */
	    {
		EV_DlogCustomStr *CS = (EV_DlogCustomStr *)dlog.GetCustomData();
		if (CS == NULL) {
		    CS = new EV_DlogCustomStr();
		    dlog.AddCustomData(*CS);
		}
		if (CS != NULL) {
		    CS -> FmtPrint("Event %20s, Site %2d, Test %30s\n", EV_DlogTypeName(dltype),
					site, EV_NS(evc_RunTime::GetTestObjectName()));
		    EV_PatsDlog *ptr = (EV_PatsDlog *)dlog;	/* use casting operator */
		    if (ptr != NULL) {			/* will be NULL on a mistake */
			unsigned64 cycles = ptr -> GetCount();
			CS -> FmtPrint("    PatternSequence %20s, Thread %20s, Cycles = %lld\n",
				EV_NS(evc_RunTime::GetPatternSequenceName()),
				EV_NS(evc_RunTime::GetThreadName()), cycles);
			TotalCycles[site] += cycles;
		    }
		}
	    }
	    break;
	case EV_DLTestFloat:                             /* EV_FloatDlog class */
	case EV_DLTestInt:                               /* EV_IntDlog class */
	case EV_DLText:                                  /* EV_TextDlog class */
	    {				/* these events can be called in the background if they
					   originate from a background Cadence queued event. */
		EV_DlogCustomStr *CS = (EV_DlogCustomStr *)dlog.GetCustomData();
		if (CS == NULL) {
		    CS = new EV_DlogCustomStr();
		    dlog.AddCustomData(*CS);
		}
		if (CS != NULL) {
		    if (dlog.InExecutionThread()) 	/* Safe to do foreground operations */
		    	CS -> FmtPrint("Event %20s, Site %2d, Test %30s\n", EV_DlogTypeName(dltype),
					site, EV_NS(evc_RunTime::GetTestObjectName()));
		    else 				/* use a background safe technique 
							   or don't do the job */
		    	CS -> FmtPrint("Event %20s, Site %2d, TestId %30s\n", EV_DlogTypeName(dltype),
					site, EV_NS(dlog.GetTestIdStr()));
		}
	    }
	    break;
	case EV_DLCharacterize:                          /* EV_CharacterizeDlog class */
	case EV_DLTestVoltagePMU:                        /* EV_VoltagePMUDlog class */
	case EV_DLTestVoltageADC:                        /* EV_VoltageAdcDlog class */
	case EV_DLTestCurrentPMU:                        /* EV_CurrentPMUDlog class */
	case EV_DLTestCurrentPS:                         /* EV_CurrentPSDlog class */
	case EV_DLTestCurrentPSPattern:                  /* EV_CurPSPatDlog class */
	case EV_DLTestPins:                              /* EV_PinsDlog class */
	case EV_DLTestPinsSeq:                           /* EV_PSeqDlog class */
	case EV_DLTestPinType:                           /* EV_PinsTypeDlog class */
	case EV_DLTestCapacitance:                       /* EV_CapacitanceDlog class */
	case EV_DLTestLinearity:                         /* EV_LinearityDlog class */
	case EV_DLTestFrequency:                         /* EV_FrequencyDlog class */
	case EV_DLTestRedundancy:                        /* EV_RedundancyDlog class */
	default:				/* catch any future events */
	    {
		EV_DlogCustomStr *CS = (EV_DlogCustomStr *)dlog.GetCustomData();
		if (CS == NULL) {
		    CS = new EV_DlogCustomStr();
		    dlog.AddCustomData(*CS);
		}
		if (CS != NULL) {
		    CS -> FmtPrint("Event %20s, Site %2d, Test %30s\n", EV_DlogTypeName(dltype),
					site, EV_NS(evc_RunTime::GetTestObjectName()));
		}
	    }
	    break;
    }
}

//------------------------------------------------------------------------------
const char* DlogFunction2::
CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
}

