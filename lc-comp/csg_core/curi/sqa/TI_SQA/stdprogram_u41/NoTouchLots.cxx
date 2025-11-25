
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : NoTouchLots.cxx                
        VERSION NO.     : 1.10
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 10/31/11 13:05:34
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.NoTouchLots.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  NoTouchLots.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     04/05/11    Code to manage NoTouchLot rules and  ***/
/***                            decide if Rule10 can be skipped      ***/
/***  dvo   1.2     04/07/11    Do not skip Rule 10 if multiple GOOD ***/
/***                            bins                                 ***/
/***  dvo   1.3     05/03/11    Add InitializeHandlerNoTouchRules,   ***/
/***                            CheckFirstUnitTested                 ***/
/***  dvo   1.4     05/16/11    Improve fail output                  ***/
/***  dvo   1.5     05/19/11    Log NoTouch results to error log     ***/
/***  dvo   1.6     06/14/11    Log NoTouchStatus and NoTouchFlag    ***/
/***  dvo   1.7     08/25/11    Reduce NoTouchLots log output        ***/
/***  dvo   1.8     09/03/11    Change arg in GetStatusNoTouchRules  ***/
/***                            from boolean to int                  ***/
/***  dvo   1.9     09/22/11    Add breaks to case statements in     ***/
/***                            CheckOEEEventRule function           ***/
/***  phb   1.10    10/05/11    Coverity fix - init FirstUnitTested  ***/
/***                            to FALSE in NoTouchLots::NoTouchLots ***/
/***                                                                 ***/
/***********************************************************************/

#include "NoTouchLots.hxx"
#include "TestFlags.hxx"

extern void SummaryBinGetArray(SummaryBinType summbinarray[BINSIZE]);

void LogError(const char * fmt, ...);

//
// This MUST BE IN SYNC WITH NoTouchRules in NoTouchLots.hxx
//
const char* NoTouchLots::NoTouchRulesText[LastNoTouchRule+1] = {
    "FirstNoTouchRule",

    "R12FirstPassUTTExactMatch",
    "R28SortExactMatch", 
    "NoJams",
    "NoDoorsOpened",
    "NoHandlerStop",
    "NoHandlerInputEmpty",
    "NoHandlerDiagnostics",
    "NoHandlerInitialize",
    "NoHandlerGoneToRetest",    
    "NoOperatorMenu",
    "NoDataCheck",
    "GoodBinCheck",

    "LastNoTouchRule"
};


NoTouchLots::NoTouchLots()
{
  FirstUnitTested = FALSE;
  for (int ii=FirstNoTouchRule+1; ii < LastNoTouchRule; ii++)
  {
    NoTouchRuleSummary[ii] = FALSE;
  }
  strcpy(NoTouchRuleString, "");
}

NoTouchLots::~NoTouchLots()
{
}

char* NoTouchLots::GetNoTouchStatusString()
{
  strcpy(NoTouchRuleString, "");
  for (int ii=FirstNoTouchRule+1; ii < LastNoTouchRule; ii++)
  {
    if (GetStatusNoTouchRules(FALSE))
    {
      strcat(NoTouchRuleString, "1");
    }
    else
    {
      strcat(NoTouchRuleString, "0");
    }
  }
  return NoTouchRuleString;
}

void NoTouchLots::FailNoTouchRule(int rule)
{
  if ((rule > FirstNoTouchRule) && (rule < LastNoTouchRule))
  {
    NoTouchRuleSummary[rule] = FALSE;
  }
  else
  {
    LogError("Illegal NoTouchRule use attempted: %d", rule);
  }
}

void NoTouchLots::PassNoTouchRule(int rule)
{
  if ((rule > FirstNoTouchRule) && (rule < LastNoTouchRule))
  {
    NoTouchRuleSummary[rule] = TRUE;
  }
  else
  {
    LogError("Illegal NoTouchRule use attempted: %d", rule);
  }
}

void NoTouchLots::CheckOEEEventRule(TIOEEEventType evt)
{
  switch (evt)
  {
    case HANDLER_JAM_EVENT          : FailNoTouchRule(NoJams); break;
    case HANDLER_STOPPED_EVENT      : FailNoTouchRule(NoHandlerStop); break;
    case HANDLER_INPUT_EMPTY_EVENT  : FailNoTouchRule(NoHandlerInputEmpty); break;
    case HANDLER_DIAGNOSTICS_EVENT  : FailNoTouchRule(NoHandlerDiagnostics); break;
    case HANDLER_INITIALIZE         : FailNoTouchRule(NoHandlerInitialize); break;
    case GONE_TO_RETEST_FULL_EVENT  : FailNoTouchRule(NoHandlerGoneToRetest); break;
    case DATACHECK_EVENT            : FailNoTouchRule(NoDataCheck); break;
    default: ;
  }
}

boolean NoTouchLots::VerifyGoodBins()
{
  SummaryBinType summbinarray[BINSIZE];
  int goodbincount = 0;
  SummaryBinGetArray(summbinarray);
  for (int hardbinindex = 1; hardbinindex <= MAXHARDBIN; hardbinindex++) 
  {
    if (summbinarray[hardbinindex] == GoodBin)
    {
      goodbincount += 1;
    }
  }
  if (goodbincount > 1) { return FALSE; }
  return TRUE;
  
}

void NoTouchLots::InitializeNoTouchRules()
{
  for (int ii=FirstNoTouchRule; ii <= LastNoTouchRule; ii++)
  {
    PassNoTouchRule(ii);
  }
  FirstUnitTested = FALSE;
}

void NoTouchLots::InitializeHandlerNoTouchRules()
{
  PassNoTouchRule(NoJams);
  PassNoTouchRule(NoDoorsOpened);
  PassNoTouchRule(NoHandlerStop);
  PassNoTouchRule(NoHandlerInputEmpty);
  PassNoTouchRule(NoHandlerDiagnostics);
  PassNoTouchRule(NoHandlerInitialize);
  PassNoTouchRule(NoHandlerGoneToRetest);
}

boolean NoTouchLots::GetStatusNoTouchRules(int logresult)
{
  boolean rtnstat = TRUE;
  for (int ii=FirstNoTouchRule+1; ii < LastNoTouchRule; ii++)
  {
    if (!NoTouchRuleSummary[ii])
    {
      if (logresult)
      {
        fprintf(stdout, "FAILED NoTouchLot Rule %d : %s. TestSPC Rule 10 will be required for this lot.\n", ii, NoTouchRulesText[ii]);
        LogError("FAILED NoTouchLot Rule %d : %s. TestSPC Rule 10 will be required for this lot.\n", ii, NoTouchRulesText[ii]);
      }
      rtnstat = FALSE;
    }
  }
  if (!VerifyGoodBins()) 
  {
    rtnstat = FALSE;
  }
  if (rtnstat) 
  {
    LogError("PASSED NoTouchLot Rules. TestSPC Rule 10 will be skipped.");
  }
  return rtnstat;
}

void NoTouchLots::CheckFirstUnitTested()
{
  if (!FirstUnitTested)
  {
    FirstUnitTested = TRUE;
    InitializeHandlerNoTouchRules();
  }
}
