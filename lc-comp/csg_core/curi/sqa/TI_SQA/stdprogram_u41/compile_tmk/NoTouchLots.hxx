
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : NoTouchLots.hxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 09/03/11 20:39:59
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.NoTouchLots.hxx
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
/***  dvo   1.2     05/03/11    Add InitializeHandlerNoTouchRules,   ***/
/***                            CheckFirstUnitTested                 ***/
/***  dvo   1.3     05/16/11    Improve fail output                  ***/
/***  dvo   1.4     06/14/11    Log NoTouchStatus and NoTouchFlag    ***/
/***  dvo   1.5     08/25/11    Reduce NoTouchLots log output        ***/
/***  dvo   1.6     09/03/11    Change arg in GetStatusNoTouchRules  ***/
/***                            from boolean to int                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/


#ifndef _NoTouchLots_HXX_
#define _NoTouchLots_HXX_

#include <stdlib.h>
#include <stdio.h>
#include "std_globs.hxx"
#include "TITypes.hxx"

class NoTouchLots
{
public:

//
// This MUST BE IN SYNC WITH NoTouchRules in NoTouchLots.hxx
//
  enum NoTouchRules 
  {
    FirstNoTouchRule,

    R12FirstPassUTTExactMatch,
    R28SortExactMatch, 
    NoJams,
    NoDoorsOpened,
    NoHandlerStop,
    NoHandlerInputEmpty,
    NoHandlerDiagnostics,
    NoHandlerInitialize,
    NoHandlerGoneToRetest,    
    NoOperatorMenu,
    NoDataCheck,
    GoodBinCheck,

    LastNoTouchRule
  };

    
    
//
// Constructor and Destructor
//
  NoTouchLots();
  virtual ~NoTouchLots();

//
// Functions
//

  char* GetNoTouchStatusString();
  void PassNoTouchRule(int rule);
  void FailNoTouchRule(int rule);
  void CheckOEEEventRule(TIOEEEventType evt);
  boolean VerifyGoodBins();
  void InitializeNoTouchRules();
  void InitializeHandlerNoTouchRules();
  boolean GetStatusNoTouchRules(int logresult);
  void CheckFirstUnitTested();


protected:
//

  boolean FirstUnitTested;
  boolean NoTouchRuleSummary[LastNoTouchRule];
  char NoTouchRuleString[LastNoTouchRule];
  static const char* NoTouchRulesText[LastNoTouchRule+1];
};

#endif	// _HandlerDriver_HXX_
