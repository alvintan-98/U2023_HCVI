//******************************************************************************
//
//  Module : ReturnPatName.cxx
//  Purpose: Source file for ReturnPatName
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "ReturnPatName.hxx"
#include "ReturnPatName.mid"

extern ev_SiteNumber ev_ExprSite;               /* Expression processor will stuff this with the
                                                   site that is being executed */
char *PatName1;
  
//------------------------------------------------------------------------------
char* ReturnPatName::Execute( void )
{
  VIntArray Storage;
  int nfails = 0, block = 0;
  if (Fails_Only) {
	nfails = evc_RunTime::GetFailingPatterns (Storage, ev_ExprSite);
	int *pids = Storage.GetArray ();
    ev_ThreadConfig *Info = (ev_ThreadConfig *) Storage.GetArray ();
    for (int ii = 0; ii < nfails; ii++) {
	  const char *PatName = evc_RunTime::GetPatternName (pids[ii]);
	  if ((PatName != NULL) && (Info[ii].EBlock) && (block == BlockNumber)) PatName1 = (char *)PatName;
      if (Info[ii].EBlock) block++;
    }
  } else {
    int show_num = evc_RunTime::GetExecutionRecord (Storage, ev_ExprSite);
    if (show_num > 0) {
      ev_ThreadConfig *Info = (ev_ThreadConfig *) Storage.GetArray ();
      for (int ii = 0; ii < show_num; ii++) {
        const char *PatName = evc_RunTime::GetPatternName (Info[ii].Pid);
        if (Info[ii].Stat == FAIL) nfails++;
	    if ((PatName != NULL) && (Info[ii].EBlock)&& (block == BlockNumber)) PatName1 = (char *)PatName;
        if (Info[ii].EBlock) block++;
      }
    }
  }
return (PatName1);
} // ReturnPatName::Execute */

//------------------------------------------------------------------------------
void ReturnPatName::ProgramLoad( void )
{
} // ReturnPatName::ProgramLoad */

//------------------------------------------------------------------------------
void ReturnPatName::ProgramUnLoad( void )
{
} // ReturnPatName::ProgramUnLoad */

//------------------------------------------------------------------------------
void ReturnPatName::ProcessStart( void )
{
} // ReturnPatName::ProcessStart */

//------------------------------------------------------------------------------
void ReturnPatName::ProcessEnd( void )
{
} // ReturnPatName::ProcessEnd */

//------------------------------------------------------------------------------
void ReturnPatName::ResetRecover( void )
{
} // ReturnPatName::ResetRecover */

//------------------------------------------------------------------------------
const char* ReturnPatName::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // ReturnPatName::CompileDate */

