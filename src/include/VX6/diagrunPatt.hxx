// Run Diagnostic Pattern


#ifndef diagrunPatt_hxx
#define diagrunPatt_hxx


#include "diagCriteria.hxx"
#include "diagPinInfo.hxx"



//  The fail status read from the TSFS register

enum  diagFailStatus {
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
struct regstruct { reg_names      dialr_register;
                   reg_names      dialg_register;
                   const char*          dialr_name;
                   const char*          dialg_name;
                   int            wp;
                 };

struct diagNorRun {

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
  diagNorRun(BaseSymbol* PreExecMicroFlow, BaseSymbol* PostExecMicroFlow);
  diagNorRun();
 ~diagNorRun() {};

  boolean start(int32 timeout);
  };

// More comments to come.

boolean SetupLog( dcv_ResultMode resultMode, dcv_DlogMode logMode, GenEnum source, GenEnum1 gate, const char* reponseFileName, const char* patternFileName,
                  DiagPinInfo& pinInfo, int32& counter_A, int32& counter_B, int32& failcount, int32 Stopcnt, int bd = 0);
void CheckLog( dcv_ResultMode resultMode, dcv_DlogMode logMode, GenEnum source, GenEnum1 gate, const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
               DCV::DiagCriteriaInt& criteria, int& noTests, int& noFails, int* WFlgSkip, int WFSampleSkip,
               int32 Stopcnt, int32 counter_A, int32 counter_B, int32 failcount,diagNorRun& execStruct, boolean Debuglog = FALSE, int bd = 0 );

// Check for result by examining the response log

boolean dcv_responseLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
                                      DCV::DiagCriteriaInt& criteria, int& noTests, int& noFails,
                         boolean Debuglog = FALSE, int bd = 0);
boolean dcv_patternLogCheck(int32* expectedLog, int headX, DiagPinInfo& pinInfo, int32 Stopcnt,
                            dcv_DlogMode logMode, DCV::DiagCriteriaInt& criteria,
                        int &noTests, int &noFails, boolean Debuglog = FALSE, int bd = 0);

boolean dcv_PLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,int stopCnt,
                            DCV::DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                  int &noTests, int &noFails, boolean Debuglog = FALSE, int bd = 0);

boolean dcv_responseMuxLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,int stopCnt,
                            DCV::DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                            int &noTests, int &noFails, boolean Debuglog = FALSE, int startCnt = 0, int bd = 0);

boolean dcv_cycleCounterABCheck(int headX, int32 counter_A, int32 counter_B, DCV::DiagCriteriaInt& criteria, DiagPinInfo& pinInfo,
                            int &noTests,  int &noFails, int bd = 0);
boolean dcv_failCounterCheck(int headX, int32 failcount, DCV::DiagCriteriaInt& criteria, DiagPinInfo& pinInfo,
                         int &noTests,  int &noFails, int bd = 0);

// Check the Test Cycle Counter
// headX    - head index, e.g. 0, 1
// A_Counter- Reads all A counters when true, else reads all B counters
// expected - expected value (all counters should contain the same value!)
// criteria - pointer to criteria object or zero (to check quietly)
//
//  Note:  Only the Pex boards in the configuration are checked.  All counters are tested.

boolean dcv_cycleCounterCheck(int headX, boolean counter_A, int32 expected, int pex,
                                       DCV::DiagCriteriaInt& criteria, int &noTests,  int &noFails);


boolean dcv_InitFreqCounter(GenEnum InputSource, GenEnum1 Gatetime);

boolean dcv_CheckFreqCounter(DiagPinInfo& pinInfo, GenEnum InputSource, GenEnum1 Gatetime, int lowlim, int hilim, int ExpectedCount,
                         DCV::DiagCriteriaInt& criteria, diagNorRun& execStruct, int bd = 0);
boolean dcv_CheckWaveFormLog(const char* expectedFileName, DiagPinInfo& pinInfo, int WFSampleSkip,
                         int* WFlgSkip, DCV::DiagCriteriaInt& Criteria, int &noTests,  int &noFails, int bd = 0);

boolean dcv_loadlogmem(dcv_DlogMode logMode, DiagPinInfo& pinInfo,const char* responseFile, const char* patternFile, int32 stopCnt, int bd = 0);

void dcv_checklogstatus(int headX, DiagPinInfo& pinInfo, DCV::DiagCriteriaInt& criteria, int &noTests,  int &noFails, boolean Debuglog = FALSE, int bd = 0);

#endif
