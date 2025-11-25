//******************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Description: The Jsr diagnostic is composed of four separate tests run at two different
//              speeds plus one more test to evaluate the Jsr at startup of the pattern
//              execution.  The test descriptions follow:
//
//                1.  Execute 32 Jsr instructions and determine if the address log contains
//                    the correct addresses and the Jsr Stack (32 deep) contains the correct
//                    return addresses.  No Return instructions are performed.
//
//                2.  Perform the above test ensuring that each address bit of the Cpm is
//                    used in the Jsr addresses and Jsr Return stack.
//
//                3.  Perform Jsr's followed by Ret instructions to determine if Return
//                    instructions work.  Do test using all Cpm address bits in at least one
//                    Jsr address and Return stack.  Examine the address log and the Jsr
//                    Stack to determine if if the test performed correctly.
//
//                4.  Do the above test but ensure that all bits below (except for perhaps
//                    the least significant bit) appear in the Jsr address and the return
//                    stack address.  Examine the address log and the Jsr Stack to determine
//                    if if the test performed correctly.
//
//              Startup of the execution of a pattern involves filling a pipeline that is
//              at least 38 instructions deep.  All of the above tests will be performed at
//              the specified speed by placing a rpt 50 in the first instruction so that the
//              pipeline is completely full and the Instruction Generator is operating at
//              the designated period in the test.
//
//              In addition to the above, perform one test at the highest speed that
//              executes JSR's and Ret's in the first 50 pattern execution cycles and verify
//              that it performed correctly by examining the address log.
//
//              The test uses the LCR1 <value> (i.e. load counter 1 with value) instruction
//              to test the saving and restoring of counter 1.  No attempt is made to verify
//              that the load counter instruction works properly herein.
//
// Author:      Harrison Chu
// Module:      MicroInstructions.hxx
// Created:     03/10/2007
// Description: Module containing the EX Microinstruction tests
//
//******************************************************************************************

#ifndef MICROINSTRUCTIONS_HXX
#define MICROINSTRUCTIONS_HXX


#include "vx6DiagTestObjectBase.hxx"

// Call to create object and execute diagnotic
void ExecuteMicroIn(Vx6DiagContext& ctx);

class MicroInst : public Vx6DiagTestObjectBase
{
   private:
      boolean CheckExpectedResult(int, int, int StartCount = 0, int EndCount = 1024);
      boolean CheckJsrStack();
      boolean CheckCycleCounter();
      boolean CheckStopOnFail();
      boolean CheckCONT();
      boolean CheckRPTP();
      boolean CheckLoopCounter(int WhichLC);
      boolean startContMode();
      boolean startJSRI(DiagNormalRun &PatternStruct);
      boolean CpmCallingDpm(DiagNormalRun &PatternStruct);
      void    setupMask();
      void    resetMask();
      void    setupMode(dcv_ExecMode mode);
      void    LoadFile(const char* filename, List& list);
      int     simErr();

   public:
      MicroInst(Vx6DiagContext& Ctx) : Vx6DiagTestObjectBase(Ctx) {}
     ~MicroInst() {};
      void ExecuteTest();

};


#endif  // end MICROINSTRUCTIONS_HXX
