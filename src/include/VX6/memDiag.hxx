/*****************************************************************************************

  Module : memDiag.hxx
  Purpose: A Single Memory Diagnostic, does one column -- Part of the memory diagnostics
  Author: Harrison Chu
  Date:  10/19/04

 *****************************************************************************************/


#ifndef memDiag_hxx
#define memDiag_hxx


#include "memDiagContext.hxx"
#include "breakOnFail.hxx"
#include "include/RunTimeData.hxx"
#include "breakInTest.hxx"


void domemDiag(memDiagContext& Ctx);


class memDiag {
memDiagContext&    ctx;                     // Must be first to be useful in other 
                                            // initializers.
int                column;                  // Needed in initializers.

// Arrays indexed by column

int&               patternSelection;        // Pattern to use in test.
boolean&           useAllPinWrite;          // use all pin write when true
boolean* const     present;                 // True when pin is present.
                                                
                                                
tm_rslt&           testResult;              // Test result entity in Test Tool
int&               noOfMemoriesTested;
int&               noOfFailedMemories;
               
int const          noDataElements;          // Number of data elements in data_00

int&               data_00;

const DiagRegInfo* addressRegInfo;
const DiagRegInfo* writeDataRegInfo;
const DiagRegInfo* readDataRegInfo;

int&               mask;
const int          pinIncrement;

const char*        readMemoryReg;

DCV::DiagCriteriaInt&   criteria;
memDiagArgsTpa&    args;
BreakOnFail*                            breakOnFail;
BreakInTest*                            breakInTest;

int&               firstPin;                // First pin to test

boolean            simulateErrors;

public:

  memDiag(memDiagContext& Ctx);
 ~memDiag() {}

  void execute();

  void displayPatternSelected();
  };
      
#endif

