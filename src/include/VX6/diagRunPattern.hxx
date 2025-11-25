// Run Diagnostic Pattern


#ifndef diagRunPattern_hxx
#define diagRunPattern_hxx


#include "stdint.h"
#include "climits"
#include "diagNotation.h"
#include "diagPinInfo.hxx"



//  The fail status read from the TSFS register

enum  DiagFailStatus {
  NilFailStatus    =        0,
  Instruction_Stop = 0x080000,  // Indicates pattern was stopped on a stop instruction
  Dpm_Load_Error   = 0x040000,  // DPM LDA/LAA Error
  Instruction_Fail = 0x020000,  // Indicates a Stop Fail micro-instruction was execute
  Functional_Fail  = 0x010000,  // Functional Fail at the DUT
  Segment_3_Fail   = 0x000008,  // IGEN segment 3 fail status = IF|FF
  Segment_2_Fail   = 0x000004,  // IGEN segment 2 fail status = IF|FF
  Segment_1_Fail   = 0x000002,  // IGEN segment 1 fail status = IF|FF
  Segment_0_Fail   = 0x000001   // IGEN segment 0 fail status = IF|FF
  };

// Contains infomation passing from test method to classes

struct DiagNormalRun {

// Input attributes to the run -- must be supplied by caller

int           headX;

BaseSymbol*                    preExecMicroFlow; // Execute just before pattern is executed
BaseSymbol*                    postExecMicroFlow;// Execute just after pattern is executed
int                            column;           // For error messages when executing uFlows

int32                          SeqMatch;     // Sequential Match mode and mask
int32                          SeqMatchMask;
dcv_ExecMode                   ExecutionMode;
dcv_DlogMode                   logMode;     // Log Mode -- determines which registers may be
                                            // used and which format the registers are in
                                            // during perusal of the logs
  DiagNormalRun(BaseSymbol* PreExecMicroFlow, BaseSymbol* PostExecMicroFlow);
  DiagNormalRun();
 ~DiagNormalRun() {};

  boolean start(int32 timeout = 0x3000);

  boolean startContinuous(void);
  boolean stopPatternContinuous(void);

  };


// Check for result by examining the response log
// More comments to come.

boolean responseLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
                                      DCV::DiagCriteriaInt& criteria, int& noTests, int& noFails,
                         boolean Debuglog = FALSE, int bd = 0);

boolean ApgresponseLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
                                      DCV::DiagCriteriaInt& criteria, int &noTests, int &noFails,
                                      int startcount, int stopcount, boolean Debuglog = FALSE, int bd = 0);

boolean patternLogCheck(int32* expectedLog, int headX, DiagPinInfo& pinInfo, int32 Stopcnt,
                            dcv_DlogMode logMode, DCV::DiagCriteriaInt& criteria,
                                      int &noTests, int &noFails, boolean Debuglog = FALSE, int bd = 0);

boolean PLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,int stopCnt,
                            DCV::DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                                      int &noTests, int &noFails, boolean Debuglog = FALSE, int bd = 0);

boolean responseMuxLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo, int stopCnt,
                            DCV::DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                            int &noTests, int &noFails, boolean Debuglog = FALSE, int startCnt = 0, int bd = 0);

void waveformCaptureLogSkip(DiagPinInfo& pinInfo,int* WFlgSkip, int bd = 0);

boolean CheckWaveFormLog(const char* expectedFileName, DiagPinInfo& pinInfo, int WFSampleSkip,
                         int* WFlgSkip, DCV::DiagCriteriaInt& Criteria, int &noTests,  int &noFails, int bd = 0);

#endif
