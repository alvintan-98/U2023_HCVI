 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogPatternFail.cxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 09/14/07 22:31:28
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogPatternFail.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogPatternFail.cxx      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  msh   1.0     04/21/05    First Release of PatternFail support ***/
/***  dvo   1.1     07/27/05    Release to SCCS at TI                ***/
/***  dvo   1.2     09/27/05    Switch from #include TWPDLexterns.cxx***/
/***                            to TWPDLexterns.cxx in the .tmk file ***/
/***  msh   1.3     08/09/06    Fix virtual call from destructor.    ***/
/***                            TW_Parm... classes to TWParmCacheLog.***/
/***                            AddData to TWPDLexterns.             ***/
/***  dvo   1.4     06/10/07    Debug code for temporary release     ***/
/***  msh   1.5     08/20/07    Fix to send value in each partial    ***/
/***                            message                              ***/
/***  dvo   1.6     08/22/07    Fix assignment of NO_DC_MASK_STR to  ***/
/***                            twp2, it was assigned to twp1 (AC)   ***/
/***  dvo   1.7     09/14/07    Remove no_frame from last loop of    ***/
/***                            PatternSuite; Remove double-quote    ***/
/***                            frame from PinNumber                 ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWPDLDataLogPatternFail.cxx
//  Purpose: Source file for TWPDLDataLogPatternFail
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "hash_table.hxx"
#include "TWPDLDataLogPatternFail.hxx"
#include "TWPDLDataLogPatternFail.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"
#include "TWParmCache.hxx"



// pattern execution record characters
const char FAIL_CHAR    = '0';
const char PASS_CHAR    = '1';
const char NO_TEST_CHAR = '2';
const char UNDEF_CHAR   = '?';

// Note: To identify AC and DC masks, since enVision does not explicitly differentiate,
// a naming convention must be enforced. The AC masks must contain the AC_MASK_ID_STR
// string and likewise the DC masks must contain the DC_MASK_ID_STR string.
const char* AC_MASK_ID_STR = "AC";	// mask names containing this will be assumed to be AC masks
const char* DC_MASK_ID_STR = "DC";	// mask names containing this will be assumed to be DC masks
const char* NO_AC_MASK_STR = "NO_AC_SELECTION"; // string returned when there was no match trying to identify the AC mask
const char* NO_DC_MASK_STR = "NO_DC_SELECTION"; // string returned when there was no match trying to identify the DC mask
const char* NO_DATA_STR    = "NO_DATA";         // string returned when there was no data in other cases

inline const char* tw_ns(const char* s)
{
	return (s && *s != '\0') ? s : NO_DATA_STR;
}

const size_t PMSG_NO_MULTIPART_SIZE = 1000000; 	// large size to prevent multipart messages; it will be handled by TIHandler
const size_t PMSG_D_PARM_NAME_HASH_TABLE_SIZE  = 8000; 	// large to provide speed


static  string_hash_table	DParmNameHash(PMSG_D_PARM_NAME_HASH_TABLE_SIZE); // should be a member but mid files are a pain



//------------------------------------------------------------------------------
ostream& TWPDLDataLogPatternFail::Error()
{
	return cerr << "ERROR: TWPDLDataLogPatternFail: " << evc_RunTime::GetTestObjectName() << ": " << name << ":\n\t";
}



//------------------------------------------------------------------------------
boolean TWPDLDataLogPatternFail::GeneratePMessages()
{
	DBG_FUNC("TWPDLDataLogPatternFail::GeneratePMessages");
	zstr err_intro;
	err_intro << "ERROR: TWPDLDataLogPatternFail: TW_P_ParmCache: " << tw_ns(evc_RunTime::GetTestObjectName()) << ": " << name << ":\n\t";
	TW_P_ParmCache twp1(TWPDLPRecordName, err_intro);
	TW_P_ParmCache twp2(TWPDLPRecordName, err_intro);
	twp1.body_capacity(PMSG_NO_MULTIPART_SIZE);
	twp2.body_capacity(PMSG_NO_MULTIPART_SIZE);
	if (twp1.is_error() || twp2.is_error())
	{	Error() << "PMsg Log interface down\n";
		return FALSE;
	}
	
	twp1.parm("PATDEF_STENM_LST", name, ':') << tw_ns(evc_RunTime::GetTestObjectName()) << ';';
	const char *thread_name = evc_RunTime::GetThreadName();
	if (thread_name)
	{
		twp1.parm("PATDEF_TSTNM_LST", name, ':') << tw_ns(thread_name) << ';';
		twp1.parm("PATDEF_STEDEF_LST", name, ':');
		evc_Thread thread(thread_name);
		int npats = thread.GetNumExecPatterns();
		if (npats)
                {   for (int ipat = 0; ipat < npats; ++ipat)
		    {	twp1.separator(',') << tw_ns(thread.GetExecPatName(ipat));
		    }
		}
		else
		{	twp1 << NO_DATA_STR;
		}
		twp1 << ';';
	}

	twp1.parm("PATDEF_AC_LST", name, ':');
	twp2.parm("PATDEF_DC_LST", name, ':');

	int total_specs = evc_RunTime::GetNumSpecs();	// number of specs for the whole program
	int nmasks = evc_RunTime::GetNumTestMasks();	// number of masks for current test object
	bool found_ac_mask = false;
	bool found_dc_mask = false;
	DBG_VAL(nmasks);
	for (int imask = 0; imask < nmasks; ++imask)
	{	int nmaskspecs = evc_RunTime::GetNumTestMasks();	// number of specs affected by this mask
		for (int imaskspec = 0; imaskspec < nmaskspecs; ++imaskspec)
		{	int ispec = evc_RunTime::GetSpecsOfMask(imask, imaskspec);	// spec for this obj associated with mask
			if (ispec >= 0)
			{	const char* mask_name = tw_ns(evc_RunTime::GetMaskName(ispec));
				const char* spec_name = tw_ns(evc_RunTime::GetSpecName(ispec));
				const char* cat_name  = tw_ns(evc_RunTime::GetCatName(ispec));
				DBG(cerr << "mask.spec.cat = " << mask_name << '.' << spec_name << '.' << cat_name << "\n");
				if (strstr(mask_name, AC_MASK_ID_STR))
				{	twp1.separator(',') << mask_name << '.' << spec_name << '.' << cat_name;
					found_ac_mask = true;
				}
				else if (strstr(mask_name, DC_MASK_ID_STR))
				{	twp2.separator(',') << mask_name << '.' << spec_name << '.' << cat_name;
					found_dc_mask = true;
				}
			}
		}
	}
	if (!found_ac_mask) { twp1 << NO_AC_MASK_STR; }
	if (!found_dc_mask) { twp2 << NO_DC_MASK_STR; }
	twp1 << ';';
	twp2 << ';';

	return twp1.parm_end().is_ok() && twp2.parm_end().is_ok();
}



//------------------------------------------------------------------------------
boolean TWPDLDataLogPatternFail::Execute()
{
	DBG(cerr << "TWPDLDataLogPatternFail: Site " << ev_ExprSite << ", Object " << evc_RunTime::GetTestObjectName() << ", Name " << name << ", TWDataType " << TWdatatype << '\n');
	if (!name || *name == '\0')
	{	Error() << "Parameter name must be specified.\n";
		return FALSE;
	}
	boolean log_status = TRUE;

	// if the name has not been seen before then we need to do the P messages
	if (!DParmNameHash.find(name))
	{	log_status = GeneratePMessages();
		if (log_status)
		{	DParmNameHash.enter(name, "ok");
		}
	}

	zstr err_intro;
	err_intro << "ERROR: TWPDLDataLogPatternFail: TW_ParmCache: " << evc_RunTime::GetTestObjectName() << ": " << name << ":\n\t";
	TW_ParmCache twd(TWPDLRecordName, err_intro);
	if (twd.is_error())
	{	Error() << "DMsg Log interface down\n";
		return FALSE;
	}
//!!! does not work
//	if (!twd.is_enabled(static_cast<int>(TWdatatype))) // cast because unfortunately these enums are recreated for every TWPDL
//	{	DBG_MSG3("Data type ", TWdatatype, " disabled");
//		return FALSE;
//	}
	
	twd.site(ev_ExprSite);
	twd.frame('[', ']');
	twd.parm_prefix(name);
	twd.parm("_ps");

	VIntArray fail_pat_pids;
	// GetFailingPatterns returns zero on passing pattern execution. Stuffs failing pattern's
	// PID (pattern id, see GetPatternName) into VIntArray and returns number of fails.
    int nfails = evc_RunTime::GetFailingPatterns(fail_pat_pids, ev_ExprSite); // Get num failing patterns 
	if (nfails == 0) 
	{	twd << 'P';
		return twd.parm_end().is_ok();
	}

	// we have pattern failure(s)
	// GetExecutionRecord returns Thread config with NoTest, Pass, Fail status. If there are 
	// any faults, it will return zero and not stuff VIntArray. It will stuff VIntArray with an array
	// of ev_ThreadConfig structs (Pid and Status (tm_rslt) representing the Thread that was executed.
	// Each Status will be updated to be either PASS, FAIL, or NO_TEST. The  number of patterns in
	// the Thread will be returned.
	// Note: GetExecutionRecord is a kludge function that is very unlike C++ and forces ugly scary
	// C-style cast, since static_cast will not even allow this cast.
	VIntArray thr_cfg_storage;
	int npats = evc_RunTime::GetExecutionRecord(thr_cfg_storage, ev_ExprSite);
	if (npats == 0)
	{	Error() << "Cannot obtain pattern info for site " << ev_ExprSite << "; " << nfails << " pattern failures reported\n";
		twd << FAIL_CHAR; // report at least one failure to TW
		return FALSE;
	}
	ev_ThreadConfig *patinfo = (ev_ThreadConfig*)thr_cfg_storage.GetArray(); // too dangerous for static_cast!!
	for (int ipat = 0; ipat < npats; ++ipat)
	{	switch (patinfo[ipat].Stat)
		{	case FAIL   : twd << FAIL_CHAR;    break;
			case PASS   : twd << PASS_CHAR;    break;
			case NO_TEST: twd << NO_TEST_CHAR; break;
			default     : twd << UNDEF_CHAR;   break;
		}
	}

	evc_ExecPatternInfo PI; // get pat info

	boolean stat = PI.Resolve(ev_ExprSite);
	boolean pass = PI.GetStatus();
	DBG(cerr << "TWPDLDataLogPatternFail: site " << ev_ExprSite << " " << BooleanName(stat) << ", Status " << BooleanName(pass) << '\n');
	if (stat && !pass)
	{
		int offset = 0, evo_line = 0;
		twd.parm("_px") << PI.GetPid(offset); 			// pattern index
//		twd.parm("_??") << offset;						// number of vectors into pattern
		twd.parm("_cc") << PI.GetCount(); 				// outer (thread)  cycle count at first fail
//		twd.parm("_ic") << ??; 							// inner (pattern) cycle count at first fail
		twd.parm("_fn") << tw_ns(PI.GetSourceFile(evo_line)); // pattern file name
		twd.parm("_vl") << evo_line;					// pattern source file line of first failing vector
//		twd.parm("_rc") << ??;							// repeat count of failing vector
//		twd.parm("_lc") << ??;							// loop count of failing vector
		if (PI.IsScan())
		{	twd.parm("_sl") << PI.GetScanReg();			// scan chain number
			twd.parm("_sc") << PI.GetScanBit();			// scan count (position in chain which failed)
		}
		int npins = PI.GetNumPins();
		DBG_VAL(npins);
		if (npins > 0)
		{	// build comma separated list of failing pins
		    for (int pin = 0; pin < npins; ++pin)
			{	// note: GetPinFail returns false for fail!
				if (!PI.GetPinFail(pin))
				{	// this pin failed (GetPinFail false), so get info
					evc_Pgid pgid = PI.GetPin(pin);
					if (pgid.Valid()) { twd.separator(',') << tw_ns(pgid.GetName()); }
					else
					{	Error() << "Invalid evc_Pgid for pin " << pin << '\n';
						log_status = FALSE;
					}
				}						
		    }
		}
	}

	return twd.parm_end().is_ok() && log_status;
} // TWPDLDataLogPatternFail::Execute



//------------------------------------------------------------------------------
void TWPDLDataLogPatternFail::ResetRecover()
{
}



//------------------------------------------------------------------------------
const char* TWPDLDataLogPatternFail::CompileDate()
{
   return( __DATE__ " " __TIME__ );
}

