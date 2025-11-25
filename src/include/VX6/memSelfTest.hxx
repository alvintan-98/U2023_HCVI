/*****************************************************************************************

  Module : memSelfTest.hxx
  Purpose: Self Test Memory -- Part of the memory diagnostics
  Author: Harrison Chu
  Date:  10/19/04

 *****************************************************************************************/


#ifndef memSelfTest_hxx
#define memSelfTest_hxx


#include "memDiagContext.hxx"
#include "breakOnFail.hxx"
#include "include/RunTimeData.hxx"
#include "breakInTest.hxx"


void domemSelfTest(memDiagContext& Ctx);


class memSelfTest {
memDiagContext&    ctx;                     // Must be first to be useful in other 
                                            // initializers.
int                column;                  // Needed in initializers.
int&               head;

const DiagRegInfo* addressRegInfo;
const DiagRegInfo* writeDataRegInfo;
const DiagRegInfo* readDataRegInfo;

// Arrays indexed by column

int&               firstPin;                // First pin to test
int&               endPin;                  // Last pin to test plus one (most useful 
                                            // in loops)
boolean* const     present;                 // True when pin is present.

tm_rslt&           testResult;              // Test result entity in Test Tool
int&               noOfMemoriesTested;
int&               noOfFailedMemories;

DCV::DiagCriteriaInt&   criteria;
memDiagArgsTpa&    args;

NewString          PatternFile;
NewString          TimingFile;

BreakOnFail*       breakOnFail;
BreakInTest*       breakInTest;

int&               endWordAddress;

public:

  memSelfTest(memDiagContext& Ctx);
 ~memSelfTest() {}


  void execute();

private:

  void    clearInstMemory();
  void    loadTargetMemory(reg_names memReg);
  boolean loadPattern();
  void    oneSelfTest(int pin);
  void    reportFailures();
  void    displayPatternSelected();
  };
      
#endif
