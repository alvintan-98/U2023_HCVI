/*
 Copyright (C) Trillium A Division of LTX 1995
               ALL RIGHTS RESERVED

 Author: Anh Luong
 Module: Patterns.hxx
 Created: May 01, 1995
 Description:  Defined class AllPatternsA
 History:
 05/08/95  -AL-  Created.
 09/16/97  -AL-  Added DNT pattern execution
 01/27/98  -jmd- Added useHFM to SetupPeriod( )
 09/16/99  -deg- Added DPROExecution() to support DPRO testing
 02/10/00  -htc- Added VX500 TG markers 
*/


#ifndef Patterns_hxx
#define Patterns_hxx


#include "DiagDatalog.hxx"
#include "DiagPTParseLib.hxx"
#include "ExprEnums.1"
#include "register_names.h"
#include "tester_config.h"
#include "tr_typedefs.h"


#define  BLOCK_WRITE_SIZE 1000

//temp
#define  DIAG_SECURITY    90125


enum {MaxFARM = PINS_PER_TPA / PINS_PER_FARM};


// Used only in Frequency Measurement, definitions in Patterns.cxx

class AllPatterns
{
  private:
    int32 Inst;
      ev_tpa_num TpaNum;

      void EnableFrequencyCounter( );
      void DisableFrequencyCounter( );
    
  public:
    int32 Tests, Fails, Dump;
    
    AllPatterns(int32 Instance, ev_tpa_num Tpa);
    
/* TSEQ supportive functions */
    void ExecOn();
    void ExecOff();
    void WriteReg(reg_names Name, int32 Data);
    int32 ReadReg(reg_names Name, int32 Mask);
    void ExternalTriggers(reg_names LogName, int32 InputData);
      int SetupPeriod( double Period,
                       const boolean useHFM = FALSE,
                       const boolean debug = FALSE);
    double Perbw(int cnt, double inpVar);
    void PerClk(int32 TST1MVal, int32 TST2MVal);
    void SetUpMeas(int32 Input);
    void SetUpIGENP(int Limit);
    void IgnoreFails();
    int32 RdBackReg(int32 RdMask, int32 OtherMask, int32 ExpectedData, DiagDatalog *DataLog);

      void ResetFrequencyCounter( );
};



enum DriveFormatType {RZ_t, RO_t, NRZ_t, SBC_t, RTC_t};


enum IoFormatType { NO_ACTION_t = 0,
                    ARZ_t       = 1,
                    FRZ_t       = 2,
                    ANRZ_t      = 3
                    };


//  The fail status read from the TSFS register

enum  dcv_FailType
{
   NO_FAIL_t       = 0x00000000,
   DPM_LOAD_t      = 0x00040000,  // DPM LDA/LAA Fail
   INSTRUCTION_t   = 0x00020000,  // Instruction Fail
   FUNCTIONAL_t    = 0x00010000,  // Functional Fail
   PINS_768_1023_t = 0x00004000,  // System fail from pins 768 to 1023
   PINS_512_767_t  = 0x00002000,  // System fail from pins 512 to 767
   PINS_256_511_t  = 0x00001000,  // System fail from pins 256 to 511
   FLMY_128_A_t    = 0x00000800,  // FLMY fail bit A for pins 128 to 255
   FLMY_128_B_t    = 0x00000400,  // FLMY fail bit B for pins 128 to 255
   FARM_128_A_t    = 0x00000080,  // FARM fail bit A for pins 128 to 255
   FARM_128_B_t    = 0x00000040,  // FARM fail bit B for pins 128 to 255
   FLMY_0_A_t      = 0x00000020,  // FLMY fail bit A for pins 0 to 127
   FLMY_0_B_t      = 0x00000010,  // FLMY fail bit B for pins 0 to 127
   FARM_0_A_t      = 0x00000002,  // FARM fail bit A for pins 0 to 127
   FARM_0_B_t      = 0x00000001,  // FARM fail bit B for pins 0 to 127
   ANY_t           = 0x10000000   // A "don't care" fail status
};


struct dcv_ExpectedStatus
{
      int32         testCounterAValue;  // TSTCA value
      int32         testCounterBValue;  // TSTCB value
      dcv_FailType  failType;           // TSFS read data
      boolean       checkCounterA;
      boolean       checkCounterB;
      boolean       checkFailType;

      dcv_ExpectedStatus() : testCounterAValue( 0 ), testCounterBValue( 0 ), 
                             failType( NO_FAIL_t ),  checkCounterA( FALSE ),
                             checkCounterB( FALSE ), checkFailType( FALSE ) {};
};



// Contains infomation passing from test method to classes

struct ExecutionStruct {
      int                 PatternIndex;
      int32               StartAddress;
      int32               DpmStartAddress;
      int32               StopMode;
      int32               StopAddress;
      int32               StopCount;
      int32               IFailMode;
      int32               IFAddress;
      int32               IFCount;
      int32               SeqMatch;
      int32               SeqMatchMask;

      int                 PinNum;
      boolean             FarmCheck;
      boolean             UseCrate0[MaxFARM/8];
      boolean             UseCrate1[MaxFARM/8];

      dcv_ExecMode        ExecutionMode;
      float               ShmooUpperLimit;
      float               ShmooLowerLimit;
      float               ShmooStep;
      boolean             SkipPatternLoad;
      boolean             SkipCheckLog;
      int32               *ExpectedLog;
      boolean             UseDiagDataLog;
      DiagDatalog         *Logger;
      int                 Column;
      int32               LogMask;
      dcv_ExpectedStatus  expectedStatus;
      boolean             debug;
      int32               *ExpectedOddLog;
      boolean             FCountALog_Enable;
      boolean             FCountBLog_Enable;
      int32               expectedFCountLog;
      int32               *ExpectedAddressLog;
      int32               *ExpectedLtsaLog;
      int32               *ExpectedExtendedLog;
      int32               *ExpectedOddExtendedLog;
      int32               Apg_Mode;
      int32               Apg_IREG;
      boolean             Apg_PreLoad_BackGnd_Reg;
      int32               ApgBitToTest;
      boolean             UseFile;
      boolean             UseHFM;
      boolean             NoCal;
      boolean             PresetOnHigh;
      int32               TrigMode;
      int32               TrigAddress;
      int32               TrigCount;
      boolean             WalkingOnes;
#if 0
      int32               ExpectedSSLog[128][1056];
#else
      int32               ExpectedSSLog[16][1056];
#endif
      int32               gateTime;
      int32               freqSource;
      int32               dCompSource;
      int32               dCompOutput;
      int32               jsri;
      int32               WaveFormSampleRate;
      int32               WaveFormVern;
      int32               WaveFormSource;
      boolean             failcounterenable;
      int32               failcount;
      int32               flag;
      int32               loopAddr;
      int32               LoopMode;
      int32               LoopAddress;
      int32               LoopCount;
      int32               *ExpectedExpandedLog;
      int32               *ExpectedExpandedOddLog;
      boolean             FarmRequired;
      int32               FATGSPAN;
      boolean             execflag;      //--mk
      boolean             wirediagload;  //--mk
      ExecutionStruct(); 
};




// Contains DNT global fail

struct dcv_FailStruct
{
      boolean   TsintInstalled;
      int       TsintInstant;
      int32     FailMask;
      int32     ReadBackFail;
};


static struct dcv_FailStruct dcv_FailInfo[] =
{
   { FALSE, 0,   0xF, 0x0 },
   { FALSE, 256, 0xF, 0x0 },
   { FALSE, 512, 0xF, 0x0 },
   { FALSE, 768, 0xF, 0x0 }
};


//=======================================================================================
// Base Class for tester types
//=======================================================================================

class dcv_TesterTypes {

int32*              dcv_FarmHeader;
FILE*               dcv_PatternFileName;

protected:

ExecutionStruct*    dcv_ExecutionInfo;

char*               dcv_PatternPath;
const char*         dcv_FileName;
boolean             dcvLoaded;
boolean             dcv_DirtyI;
evc_Pgid            dcv_TestPins;

char*               dcv_PatternFile;

BaseDiagPTDataObj*  dcv_PatternObj;
BaseDiagPTDataObj*  dcv_TimingObj;

int32               dcv_NumPins;
int32*              dcv_PinHeader;                  // pin array for loading
int32*              dcv_PinPgid;                    // pin pgid array for loading
int32               dcv_LoadAddress;

// load only instructions and period data, skips loading of vector data, does not call 
// assert if no FARMS are installed.

boolean             loadPatternDataEnabled;         // default is FALSE

boolean             useDpm;
boolean             dcv_Debug;

  boolean IsValidFile();
  int     StringToPGID(const char *sp_expr);

public:

  dcv_TesterTypes( );
  dcv_TesterTypes(evc_Pgid PinConfig);
  
  virtual ~dcv_TesterTypes();
  
  virtual boolean PatternExecuted(char* Name, ExecutionStruct* PattExecute) = 0;
  int     noPins() {return dcv_NumPins;}

  void    SetPatternObj(BaseDiagPTDataObj* patObj) {dcv_PatternObj = patObj;};
  void    SetTimingObj( BaseDiagPTDataObj* tmgObj) {dcv_TimingObj  = tmgObj;};

  boolean SetTestPins(const evc_Pgid& dcv_TestPinsIn);
  
  void    EnableSkipVectorDataLoad() {loadPatternDataEnabled = FALSE;};
  
  void    SetDebug(const boolean dcv_DebugIn = FALSE) {dcv_Debug = dcv_DebugIn;};

private:

  void    CreatePinHeader( );
  void    CreateFarmHeader( );
  
  boolean IsPinIndex_In_PinGroup( const int PinIndexIn );
  boolean InitializePins( );
  };


//=======================================================================================
// Interface Class between test method and library
//=======================================================================================

class dcv_PatternsExecution {
  
dcv_TesterTypes* TesterType;

public:

  dcv_PatternsExecution() {TesterType = 0;}             // Default constructor
  dcv_PatternsExecution(evc_Pgid TestPins);             // Initialize with pins
 ~dcv_PatternsExecution() {delete TesterType;}
  
  void initialize(evc_Pgid TestPins);                   // Initialize with pins

  int noPins() {return TesterType ? TesterType->noPins() : 0;}

  boolean PatternExecuted(char* Name, ExecutionStruct* args) 
                                           {return TesterType->PatternExecuted(Name, args);}

};


extern double ProcessPeriodList(double PreferredUserPeriod, double* period_list, 
                                                                           int num_periods);
#endif


