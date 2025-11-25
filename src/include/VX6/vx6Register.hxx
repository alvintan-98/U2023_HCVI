//################################################################################
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: vx6Register.hxx
// Created: Jan 7, 2004
// Description:  Defined vx6Register class
// History:
//
// 01/07/04  -htc- clone for VX6 from RegisterTest.hxx
//
//###############################################################################

#ifndef vx6Register_hxx
#define vx6Register_hxx

#include "vx6RegisterContext.hxx"
#include "include/RunTimeData.hxx"
#include "breakOnFail.hxx"
#include "breakInTest.hxx"
#include "newString.hxx"               // for class NewString

const int  MAX_DIGITAL_BOARD = 65;
const int  MAX_PER_BOARD_INSTANCE = PINS_PER_PE;

extern const char* Boards[];
extern int32 BoardIds[];
extern int32 DoubleReg[];
extern int32 IgnoreWriteProtect[];
extern int32 SkipTestReg[];
extern int32 FxpecReg[];
extern int32 BaseLine6Reg[];
extern int32 FormatTwoReg[];
extern int32 NoBUFArray[];

struct boardInfo
{
  char BIds[8];
  char Board[8];
};

struct reg_and_name
{
      char   regName[50];
      int32  reg;
};
struct dcv_PointerStruct
{
      int32  Pointer;
      int32  Memory;
      int32  PtrMask;
      boolean allPinWrite;
};

//forward declarations
struct dcv_VX6RegisterTest;


struct RegConfigStruct
{
      char        Board[8];
      int32       BoardMaxItem;
      int32       InstalledBoards;
      int32       TestedRegs;
      int32       Inst;
      int32       Fxpec;
      int32       BdRev;
      int32       PeRev;
      ev_tpa_num  Tpa;
};

struct RegStruct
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
      int32  WriteInit;
      int32  ReadInit;
      int32  DoubleCount;
};

void runRegisterTest(vx6RegisterContext& vx6reg);

void runTestSingleReg(vx6RegisterContext& vx6reg);
void runTestCrossTalkOnBoard(vx6RegisterContext& vx6reg);
void runTestSingleRegCrossTalkOnBoard(vx6RegisterContext& vx6reg);
void runTestCrossTalkOneBoardType(vx6RegisterContext& vx6reg);
void runTestSingleRegCrossTalkOneBoardType(vx6RegisterContext& vx6reg);
void runTestCrossTalkWithThisBoard(vx6RegisterContext& vx6reg);
void runTestCrossTalkWithAllBoards(vx6RegisterContext& vx6reg);

struct dcv_VX6RegisterTest   {

     vx6RegisterContext&   ctx;

     int                                     col;
     boolean                                 simulateMode;
     int&                                    NumberOfTests;
     int&                                    NumberOfFails;
     DiagPinInfo&                            pinInfo;              // Pin Group and derived
     int                                     WriteData;
     int                                     BitShift;
     int                                     BitOr;
     VX6_RegisterDiagnostics::RegGenericEnum genericEnum;          // Generic enum for SubTests
     int                                     genericInt;
     boolean&                                DebugMode;
     int&                                    TestRegister;
     boolean&                                Loop;
     boolean&                                WriteOrRead;
     boolean&                                NotUseSkipList;
     int32&                                  BoardId;             //tester board ID
     int32&                                  BoardRev;             //tester board ID
     int32&                                  CrossTalkBoardId;    //tester board ID
     NewString                               Board;             //tester board ID
     NewString                               CrossTalkBoard;    //tester board ID
     DCV::DiagCriteriaInt&                        MemLogger;
     BreakOnFail*                            breakOnFail;
     BreakInTest*                            breakInTest;
     int32                                   dcv_SizeTestArray; //contains number of tested registers of a board type
     int32                                   dcv_InstancesSize; //contains number of installed instances registers of a board type
     int                                     dcv_ReadLoop;

     int32                                   dcv_Instance;  //tested instance
     ev_tpa_num                              dcv_Tpa;       //read back instance
     int32                                   dcv_BdInst;    //read back instance


     int32                                   dcv_BoardIdMaxItem;
      int                                    bd;   //index to board
     int32                                   dcv_RegIndex;     //index to register

     //[board type][register of board type] structure
      struct  RegStruct *dcv_AllRegInfo; // One board type at the time

     //[board type][installed instances board type] structure
      struct  RegConfigStruct *dcv_ConfigInfo;



      dcv_VX6RegisterTest(vx6RegisterContext& vx6reg);
      ~dcv_VX6RegisterTest();

      void SetupExecute();
      void FillVXBUFregisterArray();
      boolean NotTestReg(int32 Reg);
      boolean NotTestRegBdType(int32 Reg, int type);
      boolean NotRevReg(char* regrev, int rev, int hwrev, int perev);
      boolean IgnoreTheWriteProtect(int32 Reg);
      boolean FormatTwo(int32 Reg);
      boolean DoubleRegisters(int32 Reg);
      boolean CrossTalkExceptionReg(int32 Reg);         // test if register is to be tested for crosstalk
      boolean GetWriteData();
      void GetInstalledBoards();                        //check for config
      void GetInstalledBoardsHSIO();                        //HSIO specific to find the slots selected.
      void GetTestedReg();                              //check for testable register
      void TestReg();
      void TestSingleReg();
      void TestCrossTalkOnBoard();
      void TestSingleRegCrossTalkOnBoard();
      void TestCrossTalkOneBoardType();
      void TestSingleRegCrossTalkOneBoardType();
      void TestCrossTalkWithThisBoard();
      void TestCrossTalkWithAllBoards();
      void RegistersReset();
      void Display(const int32 indexIn, int32 Instance);

      void WriteMemPointer(int32 regname, int inst);  //write memory pointer to 0 value before read or write
      void InitRegData();                             //restore the register value before tested
      void CrossTalkRegisters();                      //set to the same values for all cross talk registers
      void ClearOutAllReg();                          //reset all registers of all board types
      void InitTestedReg(int32 InitData);             //initialize the register data structure
      void RestoreTestedReg();                        //restore the tested register data
      void WritePointer(int32 Reg);                   //reset the pointer of memory register
      void WriteReg(char *Buffer = NULL);
      void ReadReg(char *Buffer = NULL);
      void SetHdTgMode(int32 RegName);
      void UnsetHdTgMode(int32 RegName);
      // write and read back the a instance of a register
      void CheckReg();            //test all applicable registers

      // write and read back the register as well as read back all other registers on board to check for cross talk
      void CheckCrossTalkOnBoardReg();

      // write and read back the register as well as read back other instances register across a board type
      void CheckCrossTalkAcrossBoardsReg();

      // write and read back the register as well as read back all registers of a defined board type
      void CheckCrossTalkOnOtherBoards();

      // write and read back the register as well as reading back all registers of all board types
      void CheckCrossTalkAllOtherBoards();

      void ReadInternalReg(char *Buffer = NULL);       //read all registers on board
      void ReadOtherBoardsReg(char *Buffer = NULL);    //read all registers of a defined board type
      void ReadExternalReg(char *Buffer = NULL);       //read all registers across boards
      void ReadAllOtherBoardsReg(char *Buffer = NULL); //read all registers of all board types
      const char* getname_from_regname(reg_names reg);

      boolean isHSIOPinAvailable (int32 hsioPin); // for HSIO Only
};

#endif


