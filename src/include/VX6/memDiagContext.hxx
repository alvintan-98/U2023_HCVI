/*****************************************************************************************

  Module : memDiagContext.hxx
  Purpose: friend class of the memory diagnostics. Memory Diagnostic Test Method Context Block
  Author: Harrison Chu
  Date:  10/19/04

 *****************************************************************************************/


#ifndef memDiagContext_hxx
#define memDiagContext_hxx



#include "VX6MemDiags.hxx"
#include "diagContextBase.hxx"
#include "diagCriteria.hxx"
#include "diagPinInfo.hxx"
#include "registers_diagnostic.h"
#include "memDiagTpaPort.hxx"


enum {PinsPerTpa      = 40*32/*PINS_PER_TPA*/,        // Force compile time computation. Worst case is Phx where we can have 40 slots max on a system
      WriteOperation  = 1,                            // Write first, then
      ReadOperation,                                  // Read
      EndOperation                                    // End of operations
      };

const char *const BdNames[] = {"PEC", "PEC16", "PECFX", "PECHV", "PECHS", "PECFX2"};

extern int whichType( char* board);

struct memDiagContext : public DiagContextBase {

VX6MemDiags& md;                          // Must be first so that data is 
                                                // useful in constructor initializers

// Local variables common to diagnostics in this test method

int                number_of_columns;           // Number of argument columns
               
int                head;                        // Head number (must be before pinInfo)
DiagPinInfo        pinInfo;
boolean            fullTest;                    // Major Carry when false, Full when true

// Arrays indexed by column

boolean* const     useAllPinWrite;              // Use all pin write if true
boolean* const     uniquePinMemWrite;           // When true, write unique values into
                                                // adjacent pin memories at the same address
boolean            autoIncrement;               // Increment manually if true
int                noVectPerWord;               // Value to increment by if above true
int                majorCarrySpan;              // when Major Carry mode, span of memory
                                                // centered on integral powers of two to 
                                                // test (plus one)
           
int*     const     patternSelection;            // Pattern to use in test.
           
tm_rslt* const     testResult;                  // Test result entity in Test Tool
int*     const     noOfMemoriesTested;
int*     const     noOfFailedMemories;
EV_String*  const PatternFile;
EV_String*  const TimingFile;
boolean*    const PeriodStepEnable;
tr_float_t* const PeriodStart;
tr_float_t* const PeriodStop;
tr_float_t* const PeriodStep;
                   
int&               firstWordAddress;
int&               endWordAddress;
boolean&           useInstalledForConfig;

const DiagRegInfo* addressRegInfo;
const DiagRegInfo* writeDataRegInfo;
const DiagRegInfo* readDataRegInfo;

int&               addressRegProtectBits;
int&               writeProtectBits;
int&               mask;
int                pinIncrement;
const char*        idReg;
NewString          BdName;
                   
BaseSymbol**       PreExecMicroFlow;            // Microflow executed just 
                                                // before pattern is executed
BaseSymbol**       PostExecMicroFlow;           // Microflow executed just 
                                                // after pattern is executed
boolean            simulateErrors;              

int* const         noDataElements;              // Number of Data Elements per column

// Pattern data if data is used

int* const data_00;   int* const data_01;   int* const data_02;   int* const data_03;
int* const data_04;   int* const data_05;   int* const data_06;   int* const data_07;
int* const data_08;   int* const data_09;   int* const data_10;   int* const data_11;
int* const data_12;   int* const data_13;   int* const data_14;   int* const data_15;
int* const data_16;   int* const data_17;   int* const data_18;   int* const data_19;
int* const data_20;   int* const data_21;   int* const data_22;   int* const data_23;
int* const data_24;   int* const data_25;   int* const data_26;   int* const data_27;
int* const data_28;   int* const data_29;   int* const data_30;   int* const data_31;


// Some shared data structures and variables

DCV::DiagCriteriaInt     criteria;

int                 firstPin;                   // First pin to test
int                 endPin;                     // Last pin to test plus one (most useful 
                                                // in loops)
boolean             present[PinsPerTpa];        // True when pin is present.

int                 loopStart;                  // Inidicates operations to be performed in
int                 endLoop;                    // One beyond the last operation to be 
                                                // performed
memDiagTpaPort      tpaIntfc;
memDiagArgsTpa&     args;

  // Constructor
	memDiagContext(const char* TestMethodName);//Overloaded for HSIO Memory test

  memDiagContext(const char* TestMethodName, VX6MemDiags& MD);

 ~memDiagContext() {}

  reg_names findRegId(const char* name);

  void      determineTargetMemoryRange();

  void      findPinsPresent();

  void      patternToArgs();

  boolean   sendCommand(boolean& tested);         // succeeds if test was performed and
  };                                              // test was successful, else fails.
                                                  // tested is false when no tests performed 
#endif

