 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogPatternSuite.cxx                
        VERSION NO.     : 1.11
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 09/04/08 11:36:57
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogPatternSuite.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogPatternSuite.cxx     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     03/06/02    First Release of PatternSuite support***/
/***  dvo   1.2     05/23/02    Fix sprintf bug in SuiteDefinition   ***/
/***  dvo   1.3     06/10/02    Remove commas from PatternSuite data,***/
/***                            put [] brackets around PatternSuite  ***/
/***                            values, fix sprintf in SuiteData     ***/
/***  dvo   1.4     06/10/02    Implement limit of 200 pattern fails ***/
/***                            in a Suite Data list                 ***/
/***  dvo   1.5     07/31/03    Log contiguous pattern numbers in the***/
/***                            suite definition with num..num       ***/
/***  dvo   1.6     05/16/04    Avoid null-return crash and notify   ***/
/***                            user when thread setup error inhibits***/
/***                            successful datalog                   ***/
/***  dvo   1.7     07/25/04    Ensure name is not null before using ***/
/***  dvo   1.8     06/29/05    Add missing square bracket ([) in sd ***/
/***  dvo   1.9     07/31/05    Turn off logging sd and su values    ***/
/***  dvo   1.10    09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***  dvo   1.11    10/04/08    Changes for R15.2.0 compatibility    ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWPDLDataLogPatternSuite.cxx
//  Purpose: Source file for TWPDLDataLogPatternSuite
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWPDLDataLogPatternSuite.hxx"
#include "TWPDLDataLogPatternSuite.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

//------------------------------------------------------------------------------

boolean TWPDLDataLogPatternSuite::LogPatternSuiteDefinition(evc_Log *dataptr, int nfails, int thsize, VIntArray &storage)
{
  char namestr[200];
  char valstr[50000];
  int contigstart;
  int contigstop;
  int contigprev;
  boolean contigfound;
  char numstr[20];
  const char* tname;

  tname = evc_RunTime::GetThreadName();
  if (tname != NULL) {
    sprintf(valstr, "[%s", tname);
    sprintf(namestr, "%s_sd", name);
    if (nfails != 0) {
      strcat(valstr, ":");
      ev_ThreadConfig *patinfo = (ev_ThreadConfig *) storage.GetArray();
      contigfound = FALSE;
      for (int ii=0; ii < thsize; ii++) {
        if (!contigfound)
        {
          contigstart = patinfo[ii].Pid;
          contigprev = contigstart;
          contigfound = TRUE;
        }
        else if ((patinfo[ii].Pid - contigprev) == 1)
        {
          contigprev = patinfo[ii].Pid;
        }
        else
        {
          contigstop = contigprev;
          contigfound = FALSE;
        }

        if (!contigfound)
        {
          if (contigstop > contigstart)
            sprintf(numstr, "%d..%d", contigstart, contigstop);
          else
            sprintf(numstr, "%d", contigstart);
          strcat(valstr, numstr);
          if (ii < thsize-1)
            strcat(valstr, ",");
          contigstart = patinfo[ii].Pid;
          contigprev = contigstart;
          contigfound = TRUE;
        }
      }
      contigstop = contigprev;
      if (contigstop > contigstart)
        sprintf(numstr, "%d..%d", contigstart, contigstop);
      else
        sprintf(numstr, "%d", contigstart);
      strcat(valstr, numstr);
    }
    strcat(valstr, "]");
//    LogData(dataptr, namestr, valstr, (int) TWdatatype, NULL, ev_ExprSite);
    return TRUE;
  }
  else { return FALSE; }
}

//------------------------------------------------------------------------------

void TWPDLDataLogPatternSuite::LogPatternSuiteSetup(evc_Log *dataptr)
{
  char namestr[200];
  char valstr[200];
  sprintf(namestr, "%s_su", name);
  sprintf(valstr, "[%s]", evc_RunTime::GetTestObjectName());
//  LogData(dataptr, namestr, valstr, (int) TWdatatype, NULL, ev_ExprSite);
}

//------------------------------------------------------------------------------

boolean TWPDLDataLogPatternSuite::LogPatternSuiteData(evc_Log *dataptr, int nfails, int thsize, VIntArray &storage)
{

  const int TWPatternSuiteLength = 200;
  int dloop;

  char namestr[200];
  char valstr[500] = {'\0'};

    if (nfails == 0) 
    {
      sprintf(namestr, "%s_ps", name);
      strcpy(valstr, "[P]");
      return LogData(dataptr, namestr, valstr, (int) TWdatatype, NULL, ev_ExprSite);
    }
    else 

    {
      ev_ThreadConfig *patinfo = (ev_ThreadConfig *) storage.GetArray();
      boolean rtnval = TRUE;
      int lastloop = (int) (thsize/TWPatternSuiteLength);
      for (int jj = 0; jj <= lastloop; jj++)
      {
        dloop = (jj == lastloop) ? (thsize % TWPatternSuiteLength) : TWPatternSuiteLength;
        if (dloop > 0) 
        {
          if (jj == 0)
            sprintf(namestr, "%s_ps", name);
          else
            sprintf(namestr, "%s_ps_%d", name, jj);
          strcpy(valstr, "[");

          const char *rsstr = "2";
          for (int ii=0; ii < dloop; ii++) {
            int index = jj*TWPatternSuiteLength + ii;
            rsstr = (patinfo[index].Stat == FAIL) ? "0" : (patinfo[index].Stat == PASS) ? "1" : "2";
            strcat(valstr, rsstr);
          }
          strcat(valstr, "]");
          rtnval = rtnval && LogData(dataptr, namestr, valstr, (int) TWdatatype, NULL, ev_ExprSite);
        }
      }
      return rtnval;
    }
}

//------------------------------------------------------------------------------
boolean TWPDLDataLogPatternSuite::Execute( void )
{
  VIntArray Storage;
  int nfails;
  int thsize;

  if (name != NULL) 
  {

    nfails = evc_RunTime::GetFailingPatterns(Storage, ev_ExprSite);                   // Get num failing patterns and 
    if (nfails > 0)                                                                   // execution record if needed, 
      if ((thsize=evc_RunTime::GetExecutionRecord(Storage, ev_ExprSite)) == 0)        // return FALSE if fails
        return FALSE;

    int rowindexoffset = (int) lastTWDataType;       /* Number of TWDataTypes in list, will point to row numbers of "OK" values */

    evc_Log ControlLog (TWPDLControlName, TRUE);    /* get a pointer to the control record             */
    TWPDLControlData = &ControlLog;

    evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
    TWPDLData = &Log;

    if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue)                      /* If columns are built, record is ready for use */
      if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWdatatype+rowindexoffset, ev_ExprSite))) == 1) {        /* OK to log */
  
        if  (LogPatternSuiteDefinition(TWPDLData, nfails, thsize, Storage))
        {
          LogPatternSuiteSetup(TWPDLData);
          return LogPatternSuiteData(TWPDLData, nfails, thsize, Storage);
        }
        else
        {
          fprintf(stdout, "ERROR in Pattern Thread defintion. TWPDLDataLogPatternSuite did not log.\n");
        }

      }
  }
  else
  {
    fprintf(stdout, "ERROR in NAME. Must not be a NULL string.\n");
  }

  return FALSE;

} // TWPDLDataLogPatternSuite::Execute */

//------------------------------------------------------------------------------
void TWPDLDataLogPatternSuite::ResetRecover( void )
{
} // TWPDLDataLogPatternSuite::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLDataLogPatternSuite::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLDataLogPatternSuite::CompileDate */

