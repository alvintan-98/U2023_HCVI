
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : DataCheck.hxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 10/06/11 11:07:38
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.DataCheck.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  DataCheck.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     11/06/08    First release of DataCheck.hxx       ***/
/***  dvo   1.2     11/14/08    Distinguish OK, NonSPC, and SPC check***/
/***  dvo   1.3     11/17/08    Add TDCODE_ERROR_WAIT                ***/
/***  dvo   1.4     12/08/08    Return OK when SPCRulesEnabled FALSE ***/
/***  dvo   1.5     12/29/08    Fix for SPCRulesEnableEnabled in     ***/
/***                            TIHandler                            ***/
/***  dvo   1.6     04/23/09    Add ReadTdcodeErrorNumber            ***/
/***  dvo   1.7     04/24/09    Finish debug and checkout of code to ***/
/***                            handle DataChecks                    ***/
/***  phb   1.8     10/05/11    Corrected -Wall warnings             ***/
/***                                                                 ***/
/***********************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
const int TDCODE_ERROR_WAIT = 500; // 500 ms wait to retry reading Tdcode errors
inline int ReadTdcodeStatusString(char* &datacheckstring)
{
static char dcstr1[] = "OK";
static char dcstr2[] = "NonSPC DataCheck";
static char dcstr3[] = "Site to Site Yield Failure";
static char dcstr4[] = "Integrity Test Failure";
static char dcstr5[] = "Unknown SPC DataCheck Rule Failure";

#ifdef LINUX
const char* TdcodeStatusCheck   = "/bin/csh -cf 'unsetenv TESTER; source ~testware/.cshrc; mon_upd -n 1 -R msg1 | /u/TI_apps/enVision/stdprogram/TestSPCDataCheckRead.linux'";
#else
const char* TdcodeStatusCheck   = "/bin/csh -cf 'unsetenv TESTER; source ~testware/.cshrc; mon_upd -n 1 -R msg1 | /u/TI_apps/enVision/stdprogram/TestSPCDataCheckRead.solaris'";
#endif

#ifdef _TIHandler_HXX_
  const boolean SPCRulesEnabled = TRUE;
#endif
int rtnstatus;
int spcrule;
if (SPCRulesEnabled)
{
  rtnstatus = system(TdcodeStatusCheck);
  spcrule=WEXITSTATUS(rtnstatus);
  switch (spcrule)
  {
    case 0  : datacheckstring = dcstr1; break;
    case 1  : datacheckstring = dcstr2; break;
    case 13 : datacheckstring = dcstr3; break;
    case 26 : datacheckstring = dcstr4; break;
    default : datacheckstring = dcstr5; 
  }
}
else
{
  spcrule = 0;
  datacheckstring = dcstr1;
}
return spcrule;
}

inline int ReadTdcodeErrorNumber()
{
  const char* GetTdcodeErrNum  = "/bin/csh -cf 'unsetenv TESTER; source ~testware/.cshrc; mon_upd -n 1 -R failing_dchk'";
  int errornumber;
  int rtnstatus;
  rtnstatus = system(GetTdcodeErrNum);
  errornumber=WEXITSTATUS(rtnstatus);
  return errornumber;
}

inline void IgnoreTdcodeError(int errornumber)
{
  const char* ClearTdcodeError = "/bin/csh -cf 'unsetenv TESTER; source ~testware/.cshrc; mon_upd -n 1 -S failing_dchk=-1, state=0 -d";
  char clearerror[200];
  sprintf(clearerror, "%s %d'", ClearTdcodeError, errornumber);
  system(clearerror);
}

inline void ClearTdcodeErrorFlag()
{
  const char* ClearTdcodeError = "/bin/csh -cf 'unsetenv TESTER; source ~testware/.cshrc; mon_upd -n 1 -e0'";
  system(ClearTdcodeError);
}

inline void ContinueTdcode()
{
  const char* ClearTdcodeError = "/bin/csh -cf 'unsetenv TESTER; source ~testware/.cshrc; put_pipe Hc'";
  system(ClearTdcodeError);
}
