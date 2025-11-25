//################################################################################
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: vx6GlobalRegister.hxx
// Created: Jan 07, 2004
// Description:  Defined vx6GlobalRegister class
// History:
//
// 01/07/04  -htc- VX6 test for global registers
//
//###############################################################################

#ifndef vx6GlobalRegister_hxx
#define vx6GlobalRegister_hxx

#include "vx6RegisterContext.hxx"
#include "include/RunTimeData.hxx"
#include "breakOnFail.hxx"
#include "breakInTest.hxx"
#include "newString.hxx"               // for class NewString


struct pointerStruct
{
      int32  Pointer;
      int32  Memory;
};

struct VX6GlobalRegisterTest;

void runGlobalRegisterTest(vx6RegisterContext& vx6reg);
void runGlobalSingleRegisterTest(vx6RegisterContext& vx6reg);

// Local function

extern const char* BoardNames[];
extern int32 WriteProtectIgnoredList[];
extern int32 SkipTestGlobalReg[];

struct RegisterConfigStruct
{
      int         NumberOfBoard;
      char        Board[8];
      int32       BoardMaxItem;
      int32       TestedRegs;
      int32       Inst;
      ev_tpa_num  Tpa;
};

struct RegisterStruct
{
      int32  RegName;
      int32  RegMaxItem;
      int32  RegFormat;
      int32  FormatRatio;
      int32  WriteProtect;
      int32  ReadMask;
      int32  WriteMask;
      int32  WriteData;
      int32  ReadData;
      int32  WriteRestored;
      int32  ReadRestored;
      int32  WriteInit;
      int32  ReadInit;
      int32  DoubleCount;
};


struct VX6GlobalRegisterTest   {

     vx6RegisterContext&   ctx;

     int                                     col;
     boolean                                 simulateMode;
     int&                                    NumberOfTests;
     int&                                    NumberOfFails;
     int                                     WriteData;
     int                                     BitShift;
     int                                     BitOr;
     VX6_RegisterDiagnostics::RegGenericEnum genericEnum;      // Generic enum for SubTests
     int                                     genericInt;
     boolean&                                DebugMode;
     boolean&                                NotUseSkipList;
     int&                                    TestRegister;
     DCV::DiagCriteriaInt&                        MemLogger;
     BreakOnFail*                            breakOnFail;
     BreakInTest*                            breakInTest;
     NewString                               BoardName;
     int32   dcv_SizeTestArray; //contains number of tested registers of a board type
     int32   dcv_InstancesSize; //contains number of installed instances registers of a board type
     int     dcv_ReadLoop;

     int32       dcv_Instance;  //tested instance
     ev_tpa_num  dcv_Tpa; //read back instance
     int32       dcv_BdInst;  //read back instance


     int32   dcv_BoardIndex;  //index to board type structure
     int32   dcv_RegIndex;  //index to register

     //[board type][register of board type] structure

     struct  RegisterStruct dcv_AllRegInfo[VX6_MAX_BOARD_TYPE][VX6_MAX_NUMBER_REGISTER];

     //[board type][installed instances board type] structure
     struct  RegisterConfigStruct dcv_ConfigInfo[VX6_MAX_BOARD_TYPE][MAX_TESTER_PINS_ARRAYSIZE];



      VX6GlobalRegisterTest(vx6RegisterContext& vx6reg);
      ~VX6GlobalRegisterTest();

      void SetupExecute();
      boolean SkipTestReg(int32 Reg);
      boolean WriteProtectIgnored(int32 Reg);
      boolean CrossTalkExceptionReg(int32 Reg, int32 Reg1);         // test if register is to be tested for crosstalk
      boolean GetWriteData();
      void GetBoards();  //check for config
      void GetTestableReg();  //check for testable register

      void TestAllReg();
      void TestSingleReg();
      void TestCrossTalkOnBoard();
      void RegistersReset();
      void Display(const int32 indexIn, int32 Instance);

      void InitRegData();  //store the register value before tested
      // write and read back the a instance of a register
      void CheckReg(char *Buffer = NULL); //test all applicable registers
      void ClearOutAllReg();  //reset all registers of all board types
      void InitTestedReg(int32 InitData);  //initialize the register data structure
      void WritePointer(int32 Reg);  //reset the pointer of memory register
      void WriteReg(char *Buffer = NULL);
      void ReadReg(char *Buffer = NULL);
      void ReadInternalReg(char *Buffer = NULL); //read all registers on board


      // write and read back the register as well as read back all other registers on board to check for cross talk
      void CheckCrossTalkOnBoardReg();
      void TestSingleRegisterCrossTalkOnBoard();
      const char* name_from_regname(reg_names reg);
};

#endif

