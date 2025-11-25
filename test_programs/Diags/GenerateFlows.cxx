// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVEDd
//
// Author: Todd Kemmerling
// Module: GenerateFlows.cxx
// Created: Jun 07, 1995
// Description:
//
// 02/15/97 -AL-  Generated DNT flows and sub flows.
// 12/10/99 -deg-  Added PogoVerify as a fourth major flow at request of tech-support
//                allows user to run just PogoVerify, saving time
// 08/13/01  ming LTXun16180: LTX_TESTER_TYPE replaced with TESTER.

/*  The Flows constitute a tree with many branches at each node.  The data structures are
    tables of the Node structure.  The name field will appear in the flow somewhere.  The
    node field is zero to designate that the name is a Test Object that appears in a dcv
    file.  When the node field is non-zero it must the array name of a subflow table
    composed of Node structures.

    The root of the each tree is found in one of the xxxFlows tables:

      calibrationFlows    --  Used for vx250_cal.dcv

                              All the rest are used with vx250_ck.dcv

      diagFlows           --  Standard diagnostics
      unreleasedFlows     --  Diagnostics that are currently available only if environment
                              variable DIAGENGR is equal to "true".

    The tree is constructed upside down.  That is subflow tables with leaves will be listed
    first, then the subflows that include the leaf subflows and so on until the root table
    is listed.  I've tried to keep the tables close together, although tables that are used
    more than once appear before their first reference.  This rule is due to the "define
    before reference" rule of C/C++.

    The subflow string name and table name should be the same to avoid redundant copies of
    the Subflow structure in enVision.  This rule has already been violated once or twice.

    Subflows and Test Objects may be intermixed in a flow/subflow.  There is no inherit
    limitation in this program (although there may be enVision run time limitations).

    To add a new Test Object (arguments to a test method), find the subflow in which it
    should be placed and add a line to the subflow table (with a zero for the node
    argument), for example:

        {"WonderfulNewTestObject",        0},

    Be sure to add WonderfulNewTestObject to the correct dcv file.

    To add a new Subflow, find the parent flow/subflow table and place a subflow descriptor
    in the table.  A subflow descriptor is a line such as the following:

        {"NewSubflow",                    NewSubFlow},

    Then, somewhere before the table in which the above line is placed (best just before or
    after the subflow defined in an adjacent line in the table), create the subflow table
    with the last element being a zero, for example:

        static Node NewSubFlow[] = {
          {"Subflow_1",                   Subflow_1},
          {"ATestObject",                 0},
          {0}
          };

    To create a new flow (Flows terminate with bins, while subflows terminate with ports)
    find one of the flow tables and add a subflow descriptor to it.  The subflow descriptor
    in a flow table defines a flow which will terminate with the trapazoidal bin icons.  The
    flow tables are as follows:

      calibrationFlows    --  Used for vx250_cal.dcv

                              All the rest are used with vx250_ck.dcv

      diagFlows           --  Standard diagnostics
      unreleasedFlows     --  Diagnostics that are currently available only if environment
                              variable DIAGENGR is equal to "true".


    Conditional Tests and Subflows

    Some tests and subflows need to be added based on a "baseline" parameter (or perhaps
    other criteria unknown at the time of this writing).  A function called addSubflow may
    be used to add a test or a subflow to the end of an array containing other tests or
    subflows respectively.  However, if the function is to perform its job correctly, the
    array must contain empty space at the end of the array.  This is easily accomplished by
    adding a sequence of zeros at the end of the array, for example:

      static Node FARMNT_DIAG[] = {
        {"FARMNT_EWM_CPM_TESTS",                  FARMNT_EWM_CPM_TESTS},
        {"FARMNT_EWM_DPM_TESTS",                  FARMNT_EWM_DPM_TESTS},
        {"FARMNT_HFM_CPM_TESTS",                  FARMNT_HFM_CPM_TESTS},
        {"FARMNT_HFM_DPM_TESTS",                  FARMNT_HFM_DPM_TESTS},
        {0}, {0}, {0}, {0}, {0}                           // Empty space for optional tests.
        };

    There should always be one more zero than the maximum number of entities added to the
    array to terminate the list.

    To add a test, one must define a node to be added, for example:

      static Node pecLevelsNode = {"PECHF_Levels", 0};

    Tests always have a second Node field of zero.  The call looks something like the
    following:

      if (mustAddNode)
        addSubflow(&pecLevelsNode, PECHF_DIAG, no_elements(PECHF_DIAG));

    The new test will appear in the PECHF_DIAG subflow if the mustAddNode conditional is
    true.

    A subflow also requires a node declaration as well as a call to addSubflow.  In this
    case the second Node field must be the name of a subflow array (which, of course, must
    be defined before the declaration of the tsintNode_3 node.  For example:

      static Node tsintNode_3 = {"BASELINE_3_TSINT_TESTS",  BASELINE_3_TSINT_TESTS};

    declares a subflow to be added under some condition.  The call:

      if (...) addSubflow(&tsintNode_3, TSINT_DIAG, no_elements(TSINT_DIAG));

    adds the tsintNode_3 to the TSINT_DIAG flow or subflow under some condition.

    By the way, the name addSubflow is slightly misleading and will be changed at some point
    in the future to addEntity.
*/


#include "GenerateFlows.hxx"
#include "AdapterBoard.hxx"
#include "baseline.hxx"
#include "Error.hxx"
#include "EVATrans.hxx"
#include <fstream.h>
#include <stdlib.h>
#include <stdio.h>

#include <rw/ctoken.h>
#include <rw/tvdlist.h>

typedef RWTValDlist<RWCString> TokenList;


// Flow Tree Node Structure
		 

typedef struct Node Node;                       // Prototype

typedef struct Node {                           // Node in Flow Tree
char* name;                                     // Name of Subflow or Test Object (found in
                                                // dcv) which is a leaf in the tree
Node* node;                                     // Address of subflow array or zero for leaf
int   baselineLB;                               // baseline lower bound for entity or zero
int   baselineUB;                               // baseline upper bound for entity or zero
};



// Calibration Flows

static Node DNT_Full_Cal[] = {
  {"CAL_Levels",        0},                     // Name is replaced
  {"CAL_StandardTime",  0},
  {0}
  };


static Node calibrationFlows[] = {
  {"FULL_CAL", DNT_Full_Cal},
  {0}
  };



// Diagnostic Flows

static Node PECHF_DIAG[] = {
  {"PECHF_Diags",        0 },                   // Name is replaced
  {"PECHF_Levels",       0 },                   // Name is replaced
  {0}, {0}, {0}
  };


// Farm Board Subflows

static Node FARMNT_EWM_CPM_TESTS[] = {
  {"FARMNT_CPMVector_SelfTest",             0},
  {"FARMNT_EWM_CPMtoLog400ns_Test",         0},
  {"FARMNT_EWM_CPM_Drive400ns_Tests",       0},
  {"FARMNT_EWM_CPM_Strobe400ns_Tests",      0},
  {"FARMNT_EWM_CPM_400nsFailPerPin_Test",   0},
  {"FARMNT_EWM_CPM_400nsCT1FirstLast_Test", 0},
  {"FARMNT_EWM_CPM_400nsCT2FirstLast_Test", 0},
  {"FARMNT_EWM_CPM_400nsMux_Test",          0},
  {"FARMNT_EWM_CPM_400nsMultisite_Test",    0},
  {"FARMNT_EWM_CPMtoLog40ns_Test",          0},
  {"FARMNT_EWM_CPM_Drive40ns_Tests",        0},
  {"FARMNT_EWM_CPM_Strobe40ns_Tests",       0},
  {"FARMNT_EWM_CPM_TG40ns_Tests",           0},
  {"FARMNT_EWM_CPM_TG4Drive_Tests",         0},
  {"FARMNT_EWM_CPM_40nsFailPerPin_Test",    0},
  {"FARMNT_EWM_CPM_40nsCT1FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_40nsCT2FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_40nsMultisite_Test",     0},
  {0}
  };


static Node FARMNT_EWM_DPM_TESTS[] = {
  {"FARMNT_DPMVector_Memory_Test",          0},
  {"FARMNT_EWM_DPMtoLog400ns_Test",         0},
  {"FARMNT_EWM_DPM_Drive400ns_Tests",       0},
  {"FARMNT_EWM_DPM_Strobe400ns_Tests",      0},
  {"FARMNT_EWM_DPM_400nsMux_Test",          0},
  {"FARMNT_EWM_DPMtoLog40ns_Test",          0},
  {"FARMNT_EWM_DPM_Drive40ns_Tests",        0},
  {"FARMNT_EWM_DPM_Strobe40ns_Tests",       0},
  //  {"FARMNT_EWM_DpmMajorCarry16ns_Tests",    0},
  {0}
  };


static Node FARMNT_HFM_CPM_TESTS[] = {
  {"FARMNT_HFM_CPM_400nsFailPerPin_Test",   0},
  {"FARMNT_HFM_CPM_400nsCT1FL_Test",        0},
  {"FARMNT_HFM_CPM_400nsCT2FL_Test",        0},
  {"FARMNT_HFM_CPM_400nsMultisite_Test",    0},
  {"FARMNT_HFM_CPM_40nsFailPerPin_Test",    0},
  {"FARMNT_HFM_CPM_40nsCT1FL_Test",         0},
  {"FARMNT_HFM_CPM_40nsCT2FL_Test",         0},
  {"FARMNT_HFM_CPM_40nsMultisite_Test",     0},
  //  {"FARMNT_HFM_CPM_Strobe4ns_Tests",        0},
  {0}
  };


static Node FARMNT_HFM_DPM_TESTS[] = {
  {"FARMNT_HFM_DPM_400nsFailPerPin_Test",   0},
  {0}
  };


static Node FARMNT_DIAG[] = {
  {"FARMNT_EWM_CPM_TESTS",                  FARMNT_EWM_CPM_TESTS},
  {"FARMNT_EWM_DPM_TESTS",                  FARMNT_EWM_DPM_TESTS},
  {"FARMNT_HFM_CPM_TESTS",                  FARMNT_HFM_CPM_TESTS},
  {"FARMNT_HFM_DPM_TESTS",                  FARMNT_HFM_DPM_TESTS},
  {0}, {0}, {0}, {0}, {0}
  };


// -- for Fusion-CT --
static Node FARMNT_EWM_CPM_FCT_TESTS[] = {
  {"FARMNT_CPMVector_SelfTest",             0},
  {"FARMNT_EWM_CPMtoLog400ns_Test",         0},
  {"FARMNT_EWM_CPM_Drive400ns_Tests",       0},
  {"FARMNT_EWM_CPM_Strobe400nsFCT_Tests",   0},
  {"FARMNT_EWM_CPM_400nsFailPerPin_Test",   0},
  {"FARMNT_EWM_CPM_400nsCT1FirstLast_Test", 0},
  {"FARMNT_EWM_CPM_400nsCT2FirstLast_Test", 0},
  {"FARMNT_EWM_CPM_400nsMux_Test",          0},
  {"FARMNT_EWM_CPM_400nsMultisite_Test",    0},
  {"FARMNT_EWM_CPMtoLog40ns_Test",          0},
  {"FARMNT_EWM_CPM_Drive40nsFCT_Tests",     0},
  {"FARMNT_EWM_CPM_Strobe40nsFCT_Tests",    0},
  {"FARMNT_EWM_CPM_TG40ns_Tests",           0},
  {"FARMNT_EWM_CPM_TG4DriveFCT_Tests",      0},
  {"FARMNT_EWM_CPM_40nsFailPerPin_Test",    0},
  {"FARMNT_EWM_CPM_40nsCT1FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_40nsCT2FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_40nsMultisite_Test",     0},
  {"FARMNT_EWM_CPMtoLog16ns_Test",          0},
  {"FARMNT_EWM_CPM_Drive16nsFCT_Tests",     0},
  {"FARMNT_EWM_CPM_Strobe16nsFCT_Tests",    0},
  {"FARMNT_EWM_CPM_16nsFailPerPin_Test",    0},
  {"FARMNT_EWM_CPM_16nsCT1FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_16nsCT2FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_16nsMultisite_Test",     0},
  {"FARMNT_EWM_CPMtoLog10ns_Test",          0},
  {"FARMNT_EWM_CPM_Drive8nsFCT_Test",       0},
  {"FARMNT_EWM_CPM_8nsFailPerPinFCT_Test",  0},
  {"FARMNT_EWM_CPM_8nsCT1FirstLastFCT_Test",0},
  {"FARMNT_EWM_CPM_8nsCT2FirstLastFCT_Test",0},
  {"FARMNT_EWM_CPM_FpsRtdCheck_Tests",      0},
  {"FARMNT_HSM_CPM_Drive4ns_Tests",         0},
  {"FARMNT_EMM_CPM_Drive4ms_Tests",         0},
  {"FARMNT_EMM_CPM_Strobe4ms_Tests",        0},
  {0}
  };


static Node FARMNT_EWM_DPM_FCT_TESTS[] = {
  {"FARMNT_DPMVector_Memory_Test",          0},
  {"FARMNT_EWM_DPMtoLog400ns_Test",         0},
  {"FARMNT_EWM_DPM_Drive400ns_Tests",       0},
  {"FARMNT_EWM_DPM_Strobe400nsFCT_Tests",   0},
  {"FARMNT_EWM_DPM_400nsMux_Test",          0},
  {"FARMNT_EWM_DPMtoLog40ns_Test",          0},
  {"FARMNT_EWM_DPM_Drive40nsFCT_Tests",     0},
  {"FARMNT_EWM_DPM_Strobe40nsFCT_Tests",    0},
  {"FARMNT_EWM_DpmMajorCarry16ns_Tests",    0},
  {"FARMNT_EWM_DPMtoLog16ns_Test",          0},
  {"FARMNT_EWM_DPM_Drive16nsFCT_Tests",     0},
  {"FARMNT_EWM_DPM_Strobe16nsFCT_Tests",    0},
  {"FARMNT_EWM_DPMtoLog10ns_Test",          0},
  {"FARMNT_EWM_DPM_Drive8nsFCT_Test",       0},
  {0}
  };


static Node FARMNT_EWM_SPG_FCT_TESTS[] = {
  {"FARMNT_EWM_DPM_Serial_Scan16_Tests",    0},
  {"FARMNT_EWM_DPM_Serial_Scan32_Tests",    0},
  {"FARMNT_EWM_DPM_Serial_Scan64_Tests",    0},
  {"FARMNT_EWM_DPM_Serial_Scan128_Tests",   0},
  {0}
  };


static Node FARMNT_FCT_DIAG[] = {
  {"FARMNT_EWM_CPM_FCT_TESTS",               FARMNT_EWM_CPM_FCT_TESTS},
  {"FARMNT_EWM_DPM_FCT_TESTS",               FARMNT_EWM_DPM_FCT_TESTS},
  {"FARMNT_SPG_CPM_FCT_TESTS",               FARMNT_EWM_SPG_FCT_TESTS},
  {0}, {0}, {0}, {0}, {0}
  };
// -- End for Fuson-CT --


// TSINT Diagnostic Subflows


static Node TSINT_Counters_SubFlow[] = {
  {"TSINT_CPAALP_Counter_Test",             0},
  {"TSINT_DPAIM_Counter_Test",              0},
  {"TSINT_DPM_Shift_Log_Counter_Test",      0},
  {"TSINT_FailCountLog_Counter_Test",       0},
  {"TSINT_DPM_LTSA_Counter_Test",           0},
  {"TSINT_CPM_LTSA_Counter_Test",           0},
  {0}
  };


static Node TSINT_CycleCounters_SubFlow[] = {
  {"TSINT_CycleCounterA_Test",              0},
  {"TSINT_CycleCounterB_Test",              0},
  {0}
  };


static Node TSINT_StopOnMode_SubFlow[] = {
  {"TSINT_StopOnCount_Test",                0},
  {"TSINT_StopOnAddress_Test",              0},
  {"TSINT_StopOnAddrPlusCnt_Test",          0},
  {0}
  };


static Node TSINT_IgnoreFailMode_SubFlow[] = {
  {"TSINT_IgFailOnCount_Test",              0},
  {"TSINT_IgFailOnAddr_Test",               0},
  {"TSINT_IgFailOnAddrPlusCnt_Test",        0},
  {0}
  };


static Node TSINT_PatternMode_SubFlow[] = {
  {"TSINT_StopOnMode_SubFlow",              TSINT_StopOnMode_SubFlow},
  {"TSINT_IgnoreFailMode_SubFlow",          TSINT_IgnoreFailMode_SubFlow},
  {0}
  };


static Node TSINT_Log_SubFlow[] = {
  {"TSINT_CPMA_Log_Test",                   0},
  {"TSINT_DPMA_Log_Test",                   0},
  {"TSINT_LTSA_Log_Test",                   0},
  {0}
  };


static Node TSINT_Instructions_SubFlow[] = {
  {"TSINT_RepeatCounter_Test",              0},
  {"TSINT_JSRStack_Test",                   0},
  {"TSINT_LoopCounterStack_Test",           0},
  {"TSINT_DPMRepeat_Test",                  0},
  {"TSINT_RepeatUntilPass_Test",            0},
  {"TSINT_RepeatUntilPass_FreqTest",        0},
  {0}
  };


static Node TSINT_LoopCounters_SubFlow[] = {
  {"TSINT_LoopCounter1_Test",               0},
  {"TSINT_LoopCounter2_Test",               0},
  {"TSINT_LoopCounter3_Test",               0},
  {"TSINT_LoopCounter4_Test",               0},
  {0}
  };

static Node TSINT_CpmCallingDpm_SubFlow[] =
{
  {"TSINT_Cpm_Calling_Dpm_40ns_Tests",      0},
  {"TSINT_Cpm_Calling_Dpm_16ns_Tests",      0},
  {"TSINT_Cpm_Calling_Dpm_11ns_Tests",      0},
  {"TSINT_Cpm_Calling_Dpm_10ns_Tests",      0},
  {"TSINT_Cpm_Calling_Dpm_09ns_Tests",      0},
  {"TSINT_Cpm_Calling_Dpm_08ns_Tests",      0},
  {0}
};
static Node TSINT_DIAG[] = {
  {"TSINT_Counters_SubFlow",                TSINT_Counters_SubFlow},
  {"TSINT_CycleCounters_SubFlow",           TSINT_CycleCounters_SubFlow},
  {"TSINT_PatternMode_SubFlow",             TSINT_PatternMode_SubFlow},
  {"TSINT_Log_SubFlow",                     TSINT_Log_SubFlow},
  {"TSINT_Instructions_SubFlow",            TSINT_Instructions_SubFlow},
  {"TSINT_LoopCounters_SubFlow",            TSINT_LoopCounters_SubFlow},
  {0}, {0}, {0}, {0}, {0}
  };


static Node DNT_Full_Diag[] = {
  {"PECHF_DIAG",                            PECHF_DIAG},
  {"FARMNT_DIAG",                           FARMNT_DIAG},             // Name is replaced
  {"TSINT_DIAG",                            TSINT_DIAG},
  {0}
  };


// Full Board Diag Subflows

static Node TPATNT_BOARD_DIAG[] = {
  {"TpatRegisters",                         0},
  {"TpatTgenRam",                           0},
  {0}
  };

static Node TLBD_BOARD_DIAG[] = {
  {"TlbdRegisters",                         0},
  {0}
  };


static Node PECHF_BOARD_DIAG[] = {
  {"PECHF_Diags",        0 },                   // Name is replaced
  {"PECHF_Levels",       0 },                   // Name is replaced
  {0}, {0}, {0}
  };


static Node CBIFNT_REGISTER_TEST[] = {
  {"CBIFNT_Registers",                      0},
  {0}
  };


static Node CBIFNT_BOARD_DIAG[] = {
  {"CBIFNT_REGISTER_TEST",                  CBIFNT_REGISTER_TEST},
  {0}
  };


static Node CBIFGL_BOARD_DIAG[] = {
  {"CbifglRegisters",                       0},
  {"CbifglPatternTimingMemory",             0},
  {"CbifglPinAddressMemory",                0},
  {"CbifglStoredStateMemoryEven",           0},
  {"CbifglStoredStateMemoryOdd",            0},
  {0}
  };


static Node DWBFNT_REGISTER_TEST[] = {
  {"DWBFNT_Registers",                      0},
  {0}
  };


static Node DWBFNT_MEMORY_TEST[] = {
  {"DWBFNT_FailCountLog_Memory_Test",       0},
  {"DWBFNT_FarmFailLog_Memory_Test",        0},
  {"DWBFNT_FlmyFailLog_Memory_Test",        0},
  {0}
  };


static Node FULL_DWBFNT_FAILONLY_Subflow[] = {          
  {"DWBF_SystemFailOnly_100ns_Tests",            0},
  {"DWBF_SystemFailOnly_11ns_Tests",             0},
  {"DWBF_SystemFailOnly_10ns_Tests",             0},
  {"DWBF_SystemFailOnly_09ns_Tests",             0},
  {"DWBF_SystemFailOnly_08ns_Tests",             0},
  {0}
  };


static Node DWBFNT_FAILONLY_Subflow[] = {              
  {"DWBF_SystemFailOnly_11ns_Tests",             0},
  {"DWBF_SystemFailOnly_10ns_Tests",             0},
  {"DWBF_SystemFailOnly_09ns_Tests",             0},
  {0}
  };

static Node FULL_DWBFNT_FAILONLY_Subflow[] = {          
  {"DWBF_SystemFailOnly_100ns_Tests",            0},
  {"DWBF_SystemFailOnly_11ns_Tests",             0},
  {"DWBF_SystemFailOnly_10ns_Tests",             0},
  {"DWBF_SystemFailOnly_09ns_Tests",             0},
  {"DWBF_SystemFailOnly_08ns_Tests",             0},
  {0}
  };


static Node DWBFNT_FAILONLY_Subflow[] = {              
  {"DWBF_SystemFailOnly_11ns_Tests",             0},
  {"DWBF_SystemFailOnly_10ns_Tests",             0},
  {"DWBF_SystemFailOnly_09ns_Tests",             0},
  {0}
  };


static Node DWBFNT_BOARD_DIAG[] = {      
  {"DWBFNT_REGISTER_TEST",                  DWBFNT_REGISTER_TEST},
  {"DWBFNT_MEMORY_TEST",                    DWBFNT_MEMORY_TEST},
  {"FULL_DWBFNT_FAILONLY_Subflow",          FULL_DWBFNT_FAILONLY_Subflow, 4},    
  {0}
  };



static Node TSINT_Memory_SubFlow[] = {
  {"TSINT_CPMAddressLog_Memory_Test",       0},
  {"TSINT_DPMControl_Memory_Test",          0},
  {"TSINT_DPMControlA_Memory_Test",         0},
  {"TSINT_DPMControlB_Memory_Test",         0},
  {"TSINT_DPMALog_Memory_Test",             0},
  {"TSINT_DPMShiftLog_Memory_Test",         0},
  {"TSINT_Instruction_Memory_Test",         0},
  {"TSINT_InstData_Memory_Test",            0},
  {"TSINT_Stack_Memory_Test",               0},
  {"TSINT_DPMLTSA_Memory_Test",             0},
  {"TSINT_FailCountA_Memory_Test",          0},
  {"TSINT_FailCountB_Memory_Test",          0},
  {"TSINT_LTSASourceSelect_Memory_Test",    0},
  {"TSINT_Period_Memory_Test",              0},
  {"TSINT_DPM_ScopeSync_Memory_Test",       0},
  {"TSINT_DPMRptCnt0_Memory_Test",          0},
  {"TSINT_DPMRptCnt1_Memory_Test",          0},
  {"TSINT_CPMLTSAA_Memory_Test",            0},
  {"TSINT_CPMLTSAB_Memory_Test",            0},
  {"TSINT_CPMLTSA_Memory_Test",             0},
  {"TSINT_CPMSSA_Memory_Test",              0},
  {"TSINT_CPMSSB_Memory_Test",              0},
  {"TSINT_CPMSS_Memory_Test",               0},
  {0}
  };


static Node TSINT_BOARD_DIAG[] = {
  {"TSINT_Registers",                       0},
  {"TSINT_Memory_SubFlow",                  TSINT_Memory_SubFlow},
  {"TSINT_Counters_SubFlow",                TSINT_Counters_SubFlow},
  {"TSINT_CycleCounters_SubFlow",           TSINT_CycleCounters_SubFlow},
  {"TSINT_PatternMode_SubFlow",             TSINT_PatternMode_SubFlow},
  {"TSINT_Log_SubFlow",                     TSINT_Log_SubFlow},
  {"TSINT_Instructions_SubFlow",            TSINT_Instructions_SubFlow},
  {"TSINT_LoopCounters_SubFlow",            TSINT_LoopCounters_SubFlow},
  {0}, {0}, {0}, {0}, {0}
  };


// Farm Board Subflows

static Node FARMNT_REGISTER_TESTS[] = {
  {"FARMNT_Registers",                      0},
  {"FARMNT_LS_Driver_Test",                 0},
  {"FARMNT_TimingAnalysis",                 0},
  {0}, {0}                       
  };


static Node FARMNT_MEMORY_TESTS[] = {
  {"FARMNT_CPMVectorA_Memory_Test",         0},
  {"FARMNT_CPMVectorB_Memory_Test",         0},
  {"FARMNT_CPMVector_Memory_Test",          0},
  {"FARMNT_RespLog_Memory_Test",            0},
  {"FARMNT_SCPVD_Memory_Test",              0},
  {"FARMNT_TG1Marker_Memory_Test",          0},
  {"FARMNT_TG2Marker_Memory_Test",          0},
  {"FARMNT_TG3Marker_Memory_Test",          0},
  {"FARMNT_TG4Marker_Memory_Test",          0},
  {"FARMNT_TG12Event_Memory_Test",          0},
  {"FARMNT_TG34Event_Memory_Test",          0},
  {"FARMNT_EAM_Memory_Test",                0},
  {0}
  };


static Node FARMNT_BOARD_DIAG[] = {
  {"FARMNT_REGISTER_TESTS",                 FARMNT_REGISTER_TESTS},
  {"FARMNT_MEMORY_TESTS",                   FARMNT_MEMORY_TESTS},
  {"FARMNT_EWM_CPM_TESTS",                  FARMNT_EWM_CPM_TESTS},
  {"FARMNT_EWM_DPM_TESTS",                  FARMNT_EWM_DPM_TESTS},
  {"FARMNT_HFM_CPM_TESTS",                  FARMNT_HFM_CPM_TESTS},
  {"FARMNT_HFM_DPM_TESTS",                  FARMNT_HFM_DPM_TESTS},
  {0}, {0}, {0}, {0}, {0}
  };


static Node DNT_Board_Diag[] = {
  {"TPATNT_BOARD_DIAG",                     TPATNT_BOARD_DIAG},
  {"PECHF_BOARD_DIAG",                      PECHF_BOARD_DIAG},
  {"CBIFNT_BOARD_DIAG",                     CBIFNT_BOARD_DIAG},
  {"DWBFNT_BOARD_DIAG",                     DWBFNT_BOARD_DIAG},
  {"TSINT_BOARD_DIAG",                      TSINT_BOARD_DIAG},
  {"FARMNT_BOARD_DIAG",                     FARMNT_BOARD_DIAG},         // Name is replaced
  {0}
  };


// -- for Fusion-CT --
static Node FARMNT_BOARD_FCT_DIAG[] = {
  {"FARMNT_REGISTER_TESTS",                 FARMNT_REGISTER_TESTS},
  {"FARMNT_MEMORY_TESTS",                   FARMNT_MEMORY_TESTS},
  {"FARMNT_EWM_CPM_FCT_TESTS",              FARMNT_EWM_CPM_FCT_TESTS},
  {"FARMNT_EWM_DPM_FCT_TESTS",              FARMNT_EWM_DPM_FCT_TESTS},
  {"FARMNT_EWM_SPG_FCT_TESTS",              FARMNT_EWM_SPG_FCT_TESTS},
  {0}, {0}, {0}, {0}, {0}
  };
// -- End for Fusion-CT --



// Quick Diagnostic Subflows

static Node FARMNT_EWM_CPM_QTESTS[] = {
  {"FARMNT_CPMVector_SelfTest",             0},
  {"FARMNT_EWM_CPM_Drive400ns_Tests",       0},
  {"FARMNT_EWM_CPM_Strobe400ns_Tests",      0},
  {"FARMNT_EWM_CPM_400nsMux_Test",          0},
  {0}
  };


static Node FARMNT_EWM_DPM_QTESTS[] = {
  {"FARMNT_EWM_DPM_400nsFailPerPin_Test",   0},
  {"FARMNT_EWM_DPM_Drive40ns_Tests",        0},
  {"FARMNT_EWM_DPM_Strobe40ns_Tests",       0},
  {0}
  };


static Node FARMNT_QDIAG[] = {
  {"FARMNT_EWM_CPM_QTESTS",                 FARMNT_EWM_CPM_QTESTS},
  {"FARMNT_EWM_DPM_QTESTS",                 FARMNT_EWM_DPM_QTESTS},
  {0}
  };


static Node DNT_QUICK_DIAG[] = {
  {"PECHF_QLevels",                         0},                   // Name is replaced
  {"FARMNT_QDIAG",                          FARMNT_QDIAG},        // Name is replaced
  {0},
  {0},
  {0}
  };


// -- for Fusion-CT --
static Node FARMNT_EWM_CPM_FCT_QTESTS[] = {
  {"FARMNT_EWM_CPM_Drive16nsFCT_Tests",     0},
  {"FARMNT_EWM_CPM_Strobe16nsFCT_Tests",    0},
  {"FARMNT_EWM_CPM_Drive8nsFCT_Test",       0},
  {"FARMNT_HSM_CPM_Drive4ns_Tests",         0},
  {0}
  };


static Node FARMNT_EWM_DPM_FCT_QTESTS[] = {
  {"FARMNT_EWM_DPM_Drive16nsFCT_Tests",     0},
  {"FARMNT_EWM_DPM_Strobe16nsFCT_Tests",    0},
  {"FARMNT_EWM_DPM_Drive8nsFCT_Test",       0},
  {"FARMNT_EWM_DPM_Serial_Scan_DTests",     0},
  {0}
  };


static Node FARMNT_FCT_QDIAG[] = {
  {"FARMNT_EWM_CPM_FCT_QTESTS",                 FARMNT_EWM_CPM_FCT_QTESTS},
  {"FARMNT_EWM_DPM_FCT_QTESTS",                 FARMNT_EWM_DPM_FCT_QTESTS},
  {0}
  };
// -- End for Fusion-CT --


//Added at tech-supprt's requext--deg

static Node DNT_POGO_VERIFY[] = {
  {"POGO_Verify",                           0},
  {0}
  };




static Node DWBFNT_LOG_TEST[] = {
  {"DWBFNT_Fail_Count_Log_Test",            0},
  {"DWBFNT_Fail_Count_Log_FailsOnly_Test",  0},
  {"DWBFNT_Fail_Farm_Log_Test",             0},
  {"DWBFNT_Fail_Farm_Log_FailsOnly_Test",   0},
  {0}
  };


static Node DWBFNT_DIAG[] = {
  {"DWBFNT_LOG_TEST",                       DWBFNT_LOG_TEST},
  {0}
  };


static Node TESTBAY_BOARD_DIAG[] = {
  //  {"CAL_Levels",                            0},
  {"CAL_StandardTime",                      0},
  {"TSINT_BOARD_DIAG",                      TSINT_BOARD_DIAG},
  {"FARMNT_BOARD_DIAG",                     FARMNT_BOARD_DIAG},
  {"DWBFNT_DIAG",                           DWBFNT_BOARD_DIAG},
  {"CBIFNT_BOARD_DIAG",                     CBIFNT_BOARD_DIAG},
  {0}
  };

static Node diagFlows[] = {
  {"FULL_DIAG",                             DNT_Full_Diag},
  {"FULL_BOARD_DIAG",                       DNT_Board_Diag},
  {"QUICK_DIAG",                            DNT_QUICK_DIAG},
  {"POGO_VERIFY",                           DNT_POGO_VERIFY},
  {"TESTBAY_BOARD_DIAG",                    TESTBAY_BOARD_DIAG},
  {"DWBFNT_DIAG",                           DWBFNT_DIAG},
  {0}
  };


// Baseline 3 Subflows

static Node BASELINE_3_FARMNT_TESTS[] = {
  {"FARMNT_EWM_DPM_400nsRepeat_Test",       0},
  {"FARMNT_EWM_DPM_40nsRepeat_Test",        0},
  {"FARMNT_EWM_CPM_SyncClock_Norm400ns",    0},
  {"FARMNT_EWM_CPM_SyncClockFR400ns",       0},
  {"FARMNT_EWM_CPM_SyncClockNormTSS400ns",  0},
  {"FARMNT_EWM_CPM_SyncClock_Norm40ns",     0},
  {"FARMNT_EWM_CPM_SyncClockFR40ns",        0},
  {"FARMNT_EWM_CPMtoLog16ns_Test",          0},
  {"FARMNT_EWM_CPM_Drive16ns_Tests",        0},
  {"FARMNT_EWM_CPM_Strobe16ns_Tests",       0},
  {"FARMNT_EWM_CPM_16nsFailPerPin_Test",    0},
  {"FARMNT_EWM_CPM_16nsCT1FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_16nsCT2FirstLast_Test",  0},
  {"FARMNT_EWM_CPM_16nsMultisite_Test",     0},
  {"FARMNT_EWM_DPMtoLog16ns_Test",          0},
  {"FARMNT_EWM_DPM_Drive16ns_Tests",        0},
//  {"FARMNT_EWM_DPM_Strobe16ns_Tests",       0},
  {"FARMNT_HFM_CPM_16nsFailPerPin_Test",    0},
  {"FARMNT_HFM_CPM_16nsCT1FL_Test",         0},
  {"FARMNT_HFM_CPM_16nsCT2FL_Test",         0},
  {"FARMNT_HFM_CPM_16nsMultisite_Test",     0},
  {"FARMNT_HFM_CPM_8nsFailPerPin_Test",     0},
  {"FARMNT_HFM_CPM_8nsCT1FL_Test",          0},
  {"FARMNT_HFM_CPM_8nsCT2FL_Test",          0},
  {"FARMNT_HFM_CPM_8nsMultisite_Test",      0},
  {"FARMNT_EWM_CPM_8nsFailPerPin_Test",     0},
  {"FARMNT_EWM_CPM_8nsCT1FirstLast_Test",   0},
  {"FARMNT_EWM_CPM_8nsCT2FirstLast_Test",   0},
  {"FARMNT_EWM_CPM_Switch_Tests",           0},
  {"FARMNT_EWM_CPM_Skew_Test",              0},
  {"FARMNT_EWM_DpmMajorCarry16ns_Tests",    0},
  {"FARMNT_EWM_DPM_Serial_Scan_Tests",      0},
  {0}
  };


static Node TSINT_FLAGS_SubFlow[] = {
  {"TSINT_Flags_Test",                      0},
  {"TSINT_Flags_HFM_Test",                  0},
  {"PLAY_Flags_Test",                       0},
  {"PLAY_Flags_Freq_Test",                  0},
  {0}
  };


static Node TSINT_TCI_SubFlow[] = {
  {"TSINT_TCI_Instr_Test",                  0},
  {"TSINT_TCI_HFM_Test",                    0},
  {0}
  };


static Node TSINT_PAV_Log_SubFlow[] = {
  {"TSINT_PAV_Log_Test",                    0},
  {"TSINT_PAV_Log_Freq_Test",               0},
  {"TSINT_DpmPAVLog_Tests",                 0},
  {0}
  };


static Node TSINT_PATI_SubFlow[] = {
  {"TSINT_LTSACPM_SelfTest",                0},
  {"TSINT_ScopeSyncCPM_SelfTest",           0},
  {"TSINT_LTSADPM_SelfTest",                0},
  {"TSINT_ScopeSyncDPM_SelfTest",           0},
  {0}
  };


static Node BASELINE_3_TSINT_TESTS[] = {
  {"TSINT_CycleCounterA_Ext_Test",          0},
  {"TSINT_CycleCounterB_Ext_Test",          0},
  {"TSINT_CycleCounterA_Freq_Test",         0},
  {"TSINT_CycleCounterB_Freq_Test",         0},
  {"TSINT_LTSA_Log_FreqTest",               0},
  {"TSINT_CPMA_Log_FreqTest",               0},
  {"TSINT_DPMA_Log_FreqTest",               0},
  {"TSINT_LTSA_DPM_Log_Test",               0},
  {"TSINT_LTSA_DPM_Log_FreqTest",           0},
  {"TSINT_LtsaSourceLog_40ns_Tests",        0},
  {"TSINT_LtsaSourceLog_Freq_Tests",        0},
  {"TSINT_FLAGS_SubFlow",                   TSINT_FLAGS_SubFlow},
  {"TSINT_TCI_SubFlow",                     TSINT_TCI_SubFlow},
  {"TSINT_PAV_Log_SubFlow",                 TSINT_PAV_Log_SubFlow},
  {"TSINT_PATI_SubFlow",                    TSINT_PATI_SubFlow},
  // {"TSINT_CpmCallingDpm_SubFlow",           TSINT_CpmCallingDpm_SubFlow},
  {0}
  };


// -- for Fusion-CT --
static Node BASELINE_3_FARMNT_FCT_TESTS[] = {
  {"FARMNT_EWM_DPM_400nsRepeat_Test",       0},
  {"FARMNT_EWM_DPM_40nsRepeat_Test",        0},
  {"FARMNT_EWM_CPM_SyncClock_Norm400ns",    0},
  {"FARMNT_EWM_CPM_SyncClockFR400ns",       0},
  {"FARMNT_EWM_CPM_SyncClockNormTSS400ns",  0},
  {"FARMNT_EWM_CPM_SyncClock_Norm40ns",     0},
  {"FARMNT_EWM_CPM_SyncClockFR40ns",        0},
  {"FARMNT_EWM_CPM_Switch_Tests",           0},
  {"FARMNT_EWM_CPM_Skew_Test",              0},
  {0}
  };
// -- End for Fusion-CT --


// Baseline 5 Subflows

static Node BASELINE_5_FARMNT_TESTS[] = {
  {"FARMNT_EWM_DpmMajorCarry8ns_Tests",     0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_40nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_16nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_11nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_10nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_09nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_08nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_40nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_16nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_11nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_10nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_09nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_08nsTests",       0},
  {"FARMNT_APG_AddrMode_Instr_40ns_Tests",  0},
  {"FARMNT_APG_DataRot_Instr_40ns_Tests",   0},
  {"FARMNT_APG_LShift_Instr_40ns_Tests",    0},
  {"FARMNT_APG_RShift_Instr_40ns_Tests",    0},
  {"FARMNT_APG_AddrMode_Instr_16ns_Tests",  0},
  {"FARMNT_APG_DataRot_Instr_16ns_Tests",   0},
  {"FARMNT_APG_LShift_Instr_16ns_Tests",    0},
  {"FARMNT_APG_RShift_Instr_16ns_Tests",    0},
  {"FARMNT_APG_AddrMode_Instr_08ns_Tests",  0},
  {"FARMNT_APG_DataRot_Instr_08ns_Tests",   0},
  {"FARMNT_APG_LShift_Instr_08ns_Tests",    0},
  {"FARMNT_APG_RShift_Instr_08ns_Tests",    0},
  {"FARMNT_APG_AddrMode_Instr_HFM16ns_Tests", 0},
  {"FARMNT_APG_AddrMode_Instr_HFM08ns_Tests", 0},
  {"FARMNT_APG_DataRot_Instr_HFM16ns_Tests",  0},
  {"FARMNT_APG_DataRot_Instr_HFM08ns_Tests",  0},
  {"FARMNT_APG_LShift_Instr_HFM16ns_Tests", 0},
  {"FARMNT_APG_LShift_Instr_HFM08ns_Tests", 0},
  {"FARMNT_APG_RShift_Instr_HFM16ns_Tests", 0},
  {"FARMNT_APG_RShift_Instr_HFM08ns_Tests", 0},
  {"FARMNT_EWM_CPM_Drive8ns_Test",          0},
  {"FARMNT_EWM_CPM_Drive10ns_Test",         0},
  {"FARMNT_EWM_CPM_Strobe8ns_Test",         0},
  {"FARMNT_EWM_CPM_Strobe10ns_Test",        0},
  {"FARMNT_EWM_DPM_Drive8ns_Test",          0},
  {"FARMNT_EWM_DPM_Drive10ns_Test",         0},
  {"FARMNT_EWM_DPM_Strobe8ns_Test",         0},
  {"FARMNT_EWM_DPM_Strobe10ns_Test",        0},
  {"FARMNT_HFM_CPM_Drive400ns_Tests",       0},
  {"FARMNT_HFM_CPM_Strobe400ns_Tests",      0},
  {"FARMNT_HFM_CPM_Drive40ns_Tests",        0},
  {"FARMNT_HFM_CPM_Strobe40ns_Tests",       0},
  {"FARMNT_HFM_CPM_Drive16ns_Tests",        0},
  {"FARMNT_HFM_CPM_Strobe16ns_Tests",       0},
  {"FARMNT_HFM_DPM_Drive400ns_Tests",       0},
  {"FARMNT_HFM_DPM_Strobe400ns_Tests",      0},
  {"FARMNT_HFM_DPM_Drive40ns_Tests",        0},
  {"FARMNT_HFM_DPM_Strobe40ns_Tests",       0},
  {"FARMNT_HFM_DPM_Drive16ns_Tests",        0},
  {"FARMNT_HFM_DPM_Strobe16ns_Tests",       0},
  {"FARMNT_HFM_CPM_Drive10ns_Tests",        0},
  {"FARMNT_HFM_CPM_Strobe10ns_Tests",       0},
  {"FARMNT_HFM_CPM_Drive08ns_Tests",        0},
  {"FARMNT_HFM_CPM_Strobe08ns_Tests",       0},
  {"FARMNT_HFM_CPM_Drive04ns_Tests",        0},
  {"FARMNT_HFM_CPM_Strobe04ns_Tests",       0},
  {"FARMNT_HFM_DPM_Drive10ns_Tests",        0},
  {"FARMNT_HFM_DPM_Strobe10ns_Tests",       0},
  {"FARMNT_HFM_DPM_Drive08ns_Tests",        0},
  {"FARMNT_HFM_DPM_Strobe08ns_Tests",       0},
  {"FARMNT_HFM_DPM_Drive04ns_Tests",        0},
  {"FARMNT_HFM_DPM_Strobe04ns_Tests",       0},
  {"FARMNT_EWM_CPM_MaxMarker_Tests",        0},
  {"FARMNT_EWM_CPM_VaribleBase_Drive_Tests",      0},
  {"FARMNT_EWM_CPM_VaribleBase_Strobe_Tests",     0},
  {"FARMNT_EWM_CPM_WFCapture_TrigCnt_Test",       0},
  {"FARMNT_EWM_CPM_WFCapture_TrigAddr_Test",      0},
  {"FARMNT_EWM_CPM_FarmNT_FailOnly_RspLog_Tests", 0},
  {"FARMNT_SystemFailOnly_Tests",                 0},  
  {0}
  };


// -- for Fusion-CT --
static Node BASELINE_5_FARMNT_FCT_TESTS[] = {
  {"FARMNT_EWM_DpmMajorCarry8ns_Tests",     0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_40nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_16nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_11nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_10nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_09nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_PatiIncr_08nsTests",      0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_40nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_16nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_11nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_10nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_09nsTests",       0},
  {"FARMNT_EWM_DPM_DpmLoop_DigSend_08nsTests",       0},
  {"FARMNT_APG_AddrMode_Instr_40ns_Tests",  0},
  {"FARMNT_APG_DataRot_Instr_40ns_Tests",   0},
  {"FARMNT_APG_LShift_Instr_40ns_Tests",    0},
  {"FARMNT_APG_RShift_Instr_40ns_Tests",    0},
  {"FARMNT_APG_AddrMode_Instr_16ns_Tests",  0},
  {"FARMNT_APG_DataRot_Instr_16ns_Tests",   0},
  {"FARMNT_APG_LShift_Instr_16ns_Tests",    0},
  {"FARMNT_APG_RShift_Instr_16ns_Tests",    0},
  {"FARMNT_APG_AddrMode_Instr_08ns_Tests",  0},
  {"FARMNT_APG_DataRot_Instr_08ns_Tests",   0},
  {"FARMNT_APG_LShift_Instr_08ns_Tests",    0},
  {"FARMNT_APG_RShift_Instr_08ns_Tests",    0},
  {"FARMNT_EWM_CPM_Strobe8ns_Test",         0},
  {"FARMNT_EWM_CPM_Drive10ns_Test",         0},
  {"FARMNT_EWM_CPM_Strobe10ns_Test",        0},
  {"FARMNT_EWM_DPM_Drive10ns_Test",         0},
  {"FARMNT_EWM_DPM_Strobe8ns_Test",         0},
  {"FARMNT_EWM_DPM_Strobe10ns_Test",        0},
  {"FARMNT_EWM_CPM_MaxMarker_Tests",        0},
  {"FARMNT_EWM_CPM_VaribleBase_Drive_Tests",      0},
  {"FARMNT_EWM_CPM_VaribleBase_Strobe_Tests",     0},
  {"FARMNT_EWM_CPM_WFCapture_TrigCnt_Test",       0},
  {"FARMNT_EWM_CPM_WFCapture_TrigAddr_Test",      0},
  {"FARMNT_EWM_CPM_FarmNT_FailOnly_RspLog_Tests", 0},
  {0}
  };
// -- End for Fusion-CT --



static Node TSINT_LoopOnMode_SubFlow[] = {
  {"TSINT_LoopOnCount_Test",                0},
  {"TSINT_LoopOnCount_Freq_Test",           0},
  {"TSINT_LoopOnAddress_Test",              0},
  {"TSINT_LoopOnAddress_Freq_Test",         0},
  {"TSINT_LoopOnAddressPlusCount_Test",     0},
  {"TSINT_LoopOnAddressPlusCount_Freq_Test",0},
  {"TSINT_LoopOnCount_HFM_Test",            0},
  {0}
  };


static Node TSINT_TriggerMode_SubFlow[] = {
  {"TSINT_TrigOnCnt_Test",                  0},
  {"TSINT_TrigOnCnt_Ext_Test",              0},
  {"TSINT_TrigOnCnt_Freq_Test",             0},
  {"TSINT_TrigOnAddr_Test",                 0},
  {"TSINT_TrigOnAddr_Ext_Test",             0},
  {"TSINT_TrigOnAddr_Freq_Test",            0},
  {"TSINT_TrigOnAddrPlusCnt_Test",          0},
  {"TSINT_TrigOnAddrPlusCnt_Freq_Test",     0},
  {"TSINT_TrigOnCnt_HFM_Test",              0},
  {0}
  };


static Node TSINT_DPSTriggerMode_SubFlow[] = {
  {"TSINT_DPSTrigOnCnt_Test",               0},
  {"TSINT_DPSTrigOnCnt_Freq_Test",          0},
  {"TSINT_DPSTrigOnAddr_Test",              0},
  {"TSINT_DPSTrigOnAddr_Freq_Test",         0},
  {"TSINT_DPSTrigOnAddrPlusCnt_Test",       0},
  {"TSINT_DPSTrigOnAddrPlusCnt_Freq_Test",  0},
  {"TSINT_DPSTrigOnCnt_HFM_Test",           0},
  {0}
  };


static Node TSINT_Triggers_SubFlow[] = {
  {"TSINT_TriggerMode_SubFlow",             TSINT_TriggerMode_SubFlow},
  {"TSINT_DPSTriggerMode_SubFlow",          TSINT_DPSTriggerMode_SubFlow},
  {0}
  };


static Node TSINT_FreqMeas_SubFlow[] = {
  {"TSINT_Frequency_Reset_Test",            0},
  {"TSINT_Frequency_8uS_Gate_Test",         0},
  {"TSINT_Frequency_80uS_Gate_Test",        0},
  {"TSINT_Frequency_800uS_Gate_Test",       0},
  {"TSINT_Frequency_Gate_Test",             0},
  {"TSINT_Frequency_TrigOnAddr_Test",       0},
  {"TSINT_Frequency_TrigOnCount_Test",      0},
  {"TSINT_Frequency_Test",                  0},
  {0}
  };


static Node TSINT_ScopeSyncTrigOnCount_SubFlow[] = {
  {"TSINT_ScopeSyncTrigOnCnt40ns_Tests",    0},
  {"TSINT_ScopeSyncTrigOnCnt16ns_Tests",    0},
  {"TSINT_ScopeSyncTrigOnCnt08ns_Tests",    0},
  {0}
  };


static Node TSINT_ScopeSyncTrigOnAddress_SubFlow[] = {
  {"TSINT_ScopeSyncTrigOnAddr40ns_Tests",   0},
  {"TSINT_ScopeSyncTrigOnAddr16ns_Tests",   0},
  {"TSINT_ScopeSyncTrigOnAddr08ns_Tests",   0},
  {0}
  };


static Node TSINT_ScopeSyncTrigOnAddressPlusCount_SubFlow[] = {
  {"TSINT_ScopeSyncTrigOnAddrPlusCnt40ns_Tests",    0},
  {"TSINT_ScopeSyncTrigOnAddrPlusCnt16ns_Tests",    0},
  {"TSINT_ScopeSyncTrigOnAddrPlusCnt08ns_Tests",    0},
  {0}
  };


static Node TSINT_CPM_ScopeSyncPinChannelTrig_SubFlow[] = {
  {"TSINT_ScopeSyncPinChTrig_40ns_Tests",           0},
  {"TSINT_ScopeSyncPinChTrigLast16_40ns_Tests",     0},
  {"TSINT_ScopeSyncPinChTrig_16ns_Tests",           0},
  {"TSINT_ScopeSyncPinChTrig_08ns_Tests",           0},
  {0}
  };


static Node TSINT_DPM_ScopeSyncPinChannelTrig_SubFlow[] = {
  {"TSINT_DPMScopeSyncPinChTrig_40ns_Tests",    0},
  {"TSINT_DPMScopeSyncPinChTrig_16ns_Tests",    0},
  {"TSINT_DPMScopeSyncPinChTrig_12ns_Tests",    0},
  {"TSINT_DPMScopeSyncPinChTrig_08ns_Tests",    0},
  {0}
  };


static Node TSINT_ScopeSync_SubFlow[] = {
  {"TSINT_ScopeSyncTrigOnCount_SubFlow",        TSINT_ScopeSyncTrigOnCount_SubFlow},
  {"TSINT_ScopeSyncTrigOnAddress_SubFlow",      TSINT_ScopeSyncTrigOnAddress_SubFlow},
  {"TSINT_ScopeSyncTrigOnAddressPlusCount_SubFlow",
                                             TSINT_ScopeSyncTrigOnAddressPlusCount_SubFlow},
  {"TSINT_CPM_ScopeSyncPinChannelTrig_SubFlow", TSINT_CPM_ScopeSyncPinChannelTrig_SubFlow},
  {"TSINT_DPM_ScopeSyncPinChannelTrig_SubFlow", TSINT_DPM_ScopeSyncPinChannelTrig_SubFlow},
  {0}
  };


static Node TSINT_FailOnly_SubFlow[] = {
  {"TSINT_CPMALogFailOnly_Tests",           0},
  {"TSINT_CpmLTSALogFailOnly_Tests",        0},
  {"TSINT_CpmPAVLogFailOnly_Tests",         0},
  {"TSINT_CpmFailQuadLogFailOnly_Tests",    0},
  {"TSINT_DPMALogFailOnly_Tests",           0},
  {"TSINT_DpmLTSALogFailOnly_Tests",        0},
  {"TSINT_DpmPAVLogFailOnly_Tests",         0},
  {"TSINT_DpmFailQuadLogFailOnly_Tests",    0},
  {0}
  };


static Node TSINT_StopOnFailCount_SubFlow[] = {
  {"TSINT_FailCounter_Test",                0},
  {"TSINT_FailCounter_Freq_HFM_Test",       0},
  {"TSINT_FailCounter_Freq_Test",           0},
  {0}
  };


static Node TSINT_Quad_Fail_Log_SubFlow[] = {
  {"TSINT_FailQuadLog_40ns_Tests",          0},
  {"TSINT_FailQuadLog_Freq_Tests",          0},
  {"TSINT_HFM_FailQuadLog_Tests",           0},
  {"TSINT_DPM_FailQuadLog_Tests",           0},
  {0}
  };


static Node TSINT_Fail_Count_Log_SubFlow[] = {
  {"TSINT_FailCountLogA_Tests",             0},
  {"TSINT_Fail_CountA_Log_Test",            0},
  {"TSINT_FailCountLogB_Tests",             0},
  {"TSINT_Fail_CountB_Log_Test",            0},
  {0}
  };


static Node TSINT_SeqMatch_SubFlow[] = {
  {"TSINT_SeqMatch_Test",                   0},
  {"TSINT_SeqMatch_WalkOneLower_Test",      0},
  {"TSINT_SeqMatch_WalkOneUpper_Test",      0},
  {"TSINT_SeqMatch_HFM_Test",               0},
  {"TSINT_SeqMatch_Mask_Test",              0},
  {"TSINT_SeqMatch_HFM_Mask_Test",          0},
  {"TSINT_SeqMatch_Freq_Test",              0},
  {"TSINT_SeqMatch_MakeFail_Freq_Test",     0},
  {"TSINT_SeqMatch_Mask_Freq_Test",         0},
  {0}
  };


static Node TSINT_BranchOn_SubFlow[] = {
  {"TSINT_BranchOnFail_Test",               0},
  {"TSINT_BranchOnPass_Test",               0},
  {0}
  };


static Node TSINT_CPM_FailProcessing_SubFlow[] = {
  {"TSINT_EWM_CPM_CpmFailat_64ns_Tests",    0},
  {"TSINT_EWM_CPM_CpmLastFailTB_Tests",     0},
  {"TSINT_EWM_CPM_CpmFailatCT2_Tests",      0},
  {0}
  };


static Node BASELINE_4_TSINT_TESTS[] = {
  {"TSINT_StopOnAddr_Ext_Test",             0},
  {"TSINT_StopOnCount_Freq_Test",           0},
  {"TSINT_StopOnAddress_Freq_Test",         0},
  {"TSINT_StopOnAddrPlCnt_Freq_Test",       0},
  {"TSINT_StopOnCount_HFM_Test",            0},
  {"TSINT_IgFailOnCount_Freq_Test",         0},
  {"TSINT_IgFailOnAddr_Freq_Test",          0},
  {"TSINT_IgFailOnAddrPlusCnt_Freq_Test",   0},
  {"TSINT_IgnoreFailOnCount_HFM_Test",      0},
  {"TSINT_IgenpFun_Test",                   0},
  {"TSINT_IgenpFun_HFM_Test",               0},
  {"TSINT_DPM_SerialScan_Tests",            0},
  {"TSINT_DPM_SerialScan_Freq_Tests",       0},
  {"TSINT_LoopOnMode_SubFlow",              TSINT_LoopOnMode_SubFlow},
  {"TSINT_Triggers_SubFlow",                TSINT_Triggers_SubFlow},
  {"TSINT_FreqMeas_SubFlow",                TSINT_FreqMeas_SubFlow},
  {"TSINT_ScopeSync_SubFlow",               TSINT_ScopeSync_SubFlow},
  {"TSINT_PeriodSwitching",                 0},
  {"TSINT_SSPeriod_Memory_Test",            0},
  {"TSINT_SSTG12Event_Memory_Test",         0},
  {"TSINT_SSTG1_Memory_Test",               0},
  {"TSINT_SSTG2_Memory_Test",               0},
  {"TSINT_SSTG34Event_Memory_Test",         0},
  {"TSINT_SSTG3_Memory_Test",               0},
  {"TSINT_SSTG4_Memory_Test",               0},
  {"TSINT_LDA_Lower_Tests",                 0},
  {"TSINT_LDA_Upper_Tests",                 0},
  {"TSINT_SystemFailOnly_Tests",            0},
  {"TSINT_CONT_Mode_Tests",                 0},
  {"TSINT_IgFailAlignCnt16and33_Tests",     0},
  {"TSINT_IgFailAlignAddr15and32_Tests",    0},
  {"TSINT_DPM_SerialScan_FailLog40ns_Tests",0},
  {"TSINT_DPM_SerialScan_FailLog16ns_Tests",0},
  {"TSINT_DPM_SerialScan_FailLog09ns_Tests",0},
  {"TSINT_DPM_SerialScan_FailLog08ns_Tests",0},
  {"TSINT_JSRI_Tests",                      0},
  {"TSINT_FailOnly_SubFlow",                TSINT_FailOnly_SubFlow},
  {"TSINT_StopOnFailCount_SubFlow",         TSINT_StopOnFailCount_SubFlow},
  {"TSINT_Quad_Fail_Log_SubFlow",           TSINT_Quad_Fail_Log_SubFlow},
  {"TSINT_Fail_Count_Log_SubFlow",          TSINT_Fail_Count_Log_SubFlow},
  {"TSINT_IgnoreFailInstr_Tests",           0},
  {"TSINT_SeqMatch_SubFlow",                TSINT_SeqMatch_SubFlow},
  {"TSINT_BranchOn_SubFlow",                TSINT_BranchOn_SubFlow},
  {"TSINT_CPM_FailProcessing_SubFlow",      TSINT_CPM_FailProcessing_SubFlow},
  {"TSINT_CpmCallingDpm_SubFlow",           TSINT_CpmCallingDpm_SubFlow},
  {"DWBF_SystemFailOnly_100ns_Tests",            0},
  {"DWBF_SystemFailOnly_11ns_Tests",             0},
  {"DWBF_SystemFailOnly_10ns_Tests",             0},
  {"DWBF_SystemFailOnly_09ns_Tests",             0},
  {"DWBF_SystemFailOnly_08ns_Tests",             0},
  {"DWBF_SystemFailOnly_100ns_DVM_Tests",        0},
  {0}
  };

static Node BASELINE_3_TSINT_TB_TESTS[] = {
   { "FARMNT_EWM_CPM_Switch_Tests",                          0 },
   { "FARMNT_EWM_DpmMajorCarry16ns_Tests",                   0 },
   { "TSINT_StopOnCount_Freq_Test",                          0 },
   { "TSINT_StopOnAddress_Freq_Test",                        0 },
   { "TSINT_StopOnAddrPlCnt_Freq_Test",                      0 },
   { "TSINT_StopOnCount_HFM_Test",                           0 },
   { "TSINT_IgFailOnCount_Freq_Test",                        0 },
   { "TSINT_IgFailOnAddr_Freq_Test",                         0 },
   { "TSINT_IgFailOnAddrPlusCnt_Freq_Test",                  0 },
   { "TSINT_IgnoreFailOnCount_HFM_Test",                     0 },
   { "TSINT_IgFailAlignCnt16and33_Tests",                    0 },
   { "TSINT_IgFailAlignAddr15and32_Tests",                   0 }, 
   { "TSINT_LTSA_Log_FreqTest",                              0 },
   { "TSINT_CPMA_Log_FreqTest",                              0 },
   { "TSINT_DPMA_Log_FreqTest",                              0 },
   { "TSINT_LTSA_DPM_Log_Test",                              0 },
   { "TSINT_LTSA_DPM_Log_FreqTest",                          0 },
   { "TSINT_LtsaSourceLog_40ns_Tests",                       0 },
   { "TSINT_LtsaSourceLog_Freq_Tests",                       0 },
   { "TSINT_IgenpFun_Test",                                  0 },
   { "TSINT_IgenpFun_HFM_Test",                              0 },
   { "TSINT_LDA_Lower_Tests",                                0 },
   { "TSINT_LDA_Upper_Tests",                                0 },
   {"TSINT_LoopOnMode_SubFlow",              TSINT_LoopOnMode_SubFlow},
   {"TSINT_Triggers_SubFlow",                TSINT_Triggers_SubFlow},
   {"TSINT_FreqMeas_SubFlow",                TSINT_FreqMeas_SubFlow},
   {"TSINT_ScopeSync_SubFlow",               TSINT_ScopeSync_SubFlow}, 
   {"TSINT_PeriodSwitching",                                 0 },
   {"TSINT_StopOnFailCount_SubFlow",         TSINT_StopOnFailCount_SubFlow},
   {"TSINT_Quad_Fail_Log_SubFlow",           TSINT_Quad_Fail_Log_SubFlow},
   {"TSINT_Fail_Count_Log_SubFlow",          TSINT_Fail_Count_Log_SubFlow},
   {"TSINT_IgnoreFailInstr_Tests",                           0 },
   {"TSINT_SeqMatch_SubFlow",                TSINT_SeqMatch_SubFlow},
   {"TSINT_BranchOn_SubFlow",                TSINT_BranchOn_SubFlow},
   {"TSINT_CPM_FailProcessing_SubFlow",      TSINT_CPM_FailProcessing_SubFlow},  
   {"TSINT_FLAGS_SubFlow",                   TSINT_FLAGS_SubFlow}, 
   {"TSINT_TCI_SubFlow",                     TSINT_TCI_SubFlow}, 
   {"TSINT_PAV_Log_SubFlow",                 TSINT_PAV_Log_SubFlow},
   {"TSINT_PATI_SubFlow",                    TSINT_PATI_SubFlow},
   { "TSINT_DPM_SerialScan_Tests",                           0 },
   { "TSINT_DPM_SerialScan_Freq_Tests",                      0 },
   { "TSINT_DPM_SerialScan_FailLog40ns_Tests",               0 },
   { "TSINT_DPM_SerialScan_FailLog16ns_Tests",               0 },
   { "TSINT_DPM_SerialScan_FailLog09ns_Tests",               0 },
   { "TSINT_DPM_SerialScan_FailLog08ns_Tests",               0 },
   { "TSINT_CycleCounterA_Ext_Test",                         0 },
   { "TSINT_CycleCounterB_Ext_Test",                         0 },
   { "TSINT_CycleCounterA_Freq_Test",                        0 },
   { "TSINT_CycleCounterB_Freq_Test",                        0 },
   { "TSINT_StopOnAddr_Ext_Test",                            0 },
   //   { "TSINT_CpmCallingDpm_SubFlow",           TSINT_CpmCallingDpm_SubFlow},
  {0}
  };

static Node BASELINE_4_TSINT_TB_TESTS[] = {
   { "TSINT_CONT_Mode_Tests",                0},
   { "TSINT_JSRI_Tests",                     0},
   { "TSINT_FailOnly_SubFlow",               TSINT_FailOnly_SubFlow},
   { "TSINT_SystemFailOnly_Tests",           0},
   { "TSINT_CpmCallingDpm_SubFlow",           TSINT_CpmCallingDpm_SubFlow},
   {"DWBF_SystemFailOnly_100ns_Tests",       0},
   {"DWBF_SystemFailOnly_11ns_Tests",        0},
   {"DWBF_SystemFailOnly_10ns_Tests",        0},
   {"DWBF_SystemFailOnly_09ns_Tests",        0},
   {"DWBF_SystemFailOnly_08ns_Tests",        0},
   {"DWBF_SystemFailOnly_100ns_DVM_Tests",   0},
   {0}
};

// Unreleased Flows

static Node UNRELEASED_FARMNT_EWM_CPM_TESTS[] = {
  {"FARMNT_EWM_CPM_CpmFailat_ATests",       0},
  {"FARMNT_EWM_CPM_CpmFailat_BTests",       0},
  {"FARMNT_EWM_CPM_CpmFailat_CTests",       0},
  {"FARMNT_EWM_CPM_CpmFailatCT2_ATests",    0},
  {"FARMNT_EWM_CPM_CpmFailatCT2_BTests",    0},
  {"FARMNT_EWM_CPM_CpmFailatCT2_CTests",    0},
  {0}
  };


static Node unreleasedFlows[] = {
  {"UNRELEASED_FARMNT_EWM_CPM_TESTS",       UNRELEASED_FARMNT_EWM_CPM_TESTS},
  {0}
  };



// Start VX500 Flows

// FARMNT SubFlows

static Node FARM500_REGISTERS_SubFlow[] = {
  {"FARM500_Registers",                       0},
  {"FARM500_LS_Driver_Test",                  0},
//  {"FARM500_LookupRegisterDiag",              0},
  {0}
  };

static Node FULL_FARM500_REGISTERS_SubFlow[] = {    
  {"FARM500_Registers",                       0},
  {"FARM500_LS_Driver_Test",                  0},
//  {"FARM500_LookupRegisterDiag",              0},
  {"FARM500_Registers_CrossTalk_Test",        0, 4},
  {0}
  };

static Node FULL_FARM500_REGISTERS_SubFlow[] = {
  {"FARM500_Registers",                       0},
  {"FARM500_LS_Driver_Test",                  0},
//  {"FARM500_LookupRegisterDiag",              0},
  {"FARM500_Registers_CrossTalk_Test",        0, 4},
  {0}
  };


static Node FARM500_SVM_SelfTest_SubFlow[] = {
  {"FARM500_CPMVector_SelfTest",             0},
//  {"FARM500_DPMVector_Memory_Test",          0},
  {"FARM500_TG1L_Marker_Memory_Test",        0},
  {"FARM500_TG2L_Marker_Memory_Test",        0},
  {"FARM500_TG3L_Marker_Memory_Test",        0},
  {"FARM500_TG4L_Marker_Memory_Test",        0},
  {"FARM500_TG1_Marker_Memory_Test",         0},
  {"FARM500_TG2_Marker_Memory_Test",         0},
  {"FARM500_TG3_Marker_Memory_Test",         0},
  {"FARM500_TG4_Marker_Memory_Test",         0},
  {"FARM500_TG12Event_Memory_Test",          0},
  {"FARM500_TG34Event_Memory_Test",          0},
  {0}
  };

static Node FARM500_SVM_PATTERNLOG_SubFlow[] = {
  {"FARM500_SVM_CPM_to_Log200ns_Test",        0},
  {"FARM500_SVM_DPM_to_Log200ns_Test",        0},
  {"FARM500_SVM_CPM_to_Log20ns_Test",         0},
  {"FARM500_SVM_DPM_to_Log20ns_Test",         0},
  {0}
  };


static Node FARM500_SVM_DRIVE_SubFlow[] = {   
//  {"FARM500_SVM_CPM_Drive200ns_Test",         0},
  {"FARM500_SVM_DPM_Drive200ns_Test",         0},
//  {"FARM500_SVM_CPM_Drive20ns_Test",          0},
  {"FARM500_SVM_DPM_Drive20ns_Test",          0},
//  {"FARM500_SVM_CPM_TG20ns_Test",             0},
//  {"FARM500_SVM_CPM_Drive10ns_Test",          0, 4},
  {"FARM500_SVM_DPM_Drive10ns_Test",          0, 4},
//  {"FARM500_SVM_CPM_Drive8ns_Test",           0, 4},
  {"FARM500_SVM_DPM_Drive8ns_Test",           0, 4},
  {0}
  };

static Node FULL_FARM500_SVM_DRIVE_SubFlow[] = {    
  {"FARM500_SVM_DPM_Drive200ns_Test",         0},
  {"FARM500_SVM_DPM_Drive20ns_Test",          0},
  {"FARM500_SVM_DPM_Drive10ns_Test",          0, 4}, 
  {"FARM500_SVM_DPM_Drive8ns_Test",           0, 4},
  {0}
  };


static Node FULL_FARM500_SVM_DRIVE_SubFlow[] = {
  {"FARM500_SVM_CPM_Drive200ns_Test",         0},
  {"FARM500_SVM_DPM_Drive200ns_Test",         0},
  {"FARM500_SVM_CPM_Drive20ns_Test",          0},
  {"FARM500_SVM_DPM_Drive20ns_Test",          0},
  {"FARM500_SVM_CPM_TG20ns_Test",             0},
  {"FARM500_SVM_CPM_Drive10ns_Test",          0, 4},
  {"FARM500_SVM_DPM_Drive10ns_Test",          0, 4},
  {"FARM500_SVM_CPM_Drive8ns_Test",           0, 4},
  {"FARM500_SVM_DPM_Drive8ns_Test",           0, 4},
  {0}
};


static Node FULL_FARM500_SVM_STROBE_SubFlow[] = {
static Node FARM500_SVM_STROBE_SubFlow[] = {    
//  {"FARM500_SVM_CPM_Strobe200ns_Tests",         0},
//  {"FARM500_SVM_CPM_Strobe20ns_Tests",          0},
//  {"FARM500_SVM_CPM_Strobe10ns_Tests",          0, 4},
//  {"FARM500_SVM_CPM_Strobe08ns_Tests",          0, 4},

  {"FARM500_SVM_CPM_MinWinStrobe_Tests",        0, 4},
  {"FARM500_SVM_CPM_MinStrobe_Tests",           0, 4},
  {"FARM500_SVM_DPM_Strobe200ns_Tests",         0},
  {"FARM500_SVM_DPM_Strobe20ns_Tests",          0},
  {"FARM500_SVM_DPM_Strobe10ns_Tests",          0, 4},
  {"FARM500_SVM_DPM_Strobe08ns_Tests",          0, 4},
  
//  {"FARM500_SVM_CPM_4Strobe20ns_Even_Tests",    0, 4},
  {"FARM500_SVM_DPM_4Strobe20ns_Even_Tests",    0, 4},
//  {"FARM500_SVM_CPM_4Strobe20ns_Odd_Tests",     0, 4},
  {"FARM500_SVM_DPM_4Strobe20ns_Odd_Tests",     0, 4},
  {0}
  };

static Node FULL_FARM500_SVM_STROBE_SubFlow[] = {    

  {"FARM500_SVM_CPM_Strobe200ns_Tests",         0},
  {"FARM500_SVM_CPM_Strobe20ns_Tests",          0},
  {"FARM500_SVM_CPM_Strobe10ns_Tests",          0, 4},
  {"FARM500_SVM_CPM_Strobe08ns_Tests",          0, 4},
  {"FARM500_SVM_CPM_MinWinStrobe_Tests",        0, 4},
  {"FARM500_SVM_CPM_MinStrobe_Tests",           0, 4},

  {"FARM500_SVM_DPM_Strobe200ns_Tests",         0},
  {"FARM500_SVM_DPM_Strobe20ns_Tests",          0},
  {"FARM500_SVM_DPM_Strobe10ns_Tests",          0, 4},
  {"FARM500_SVM_DPM_Strobe08ns_Tests",          0, 4},
  {"FARM500_SVM_DPM_MinWinStrobe_Tests",        0, 4},
  {"FARM500_SVM_DPM_MinStrobe_Tests",           0, 4},

  {"FARM500_SVM_CPM_4Strobe20ns_Even_Tests",    0, 4},
  {"FARM500_SVM_DPM_4Strobe20ns_Even_Tests",    0, 4},
  {"FARM500_SVM_CPM_4Strobe20ns_Odd_Tests",     0, 4},
  {"FARM500_SVM_DPM_4Strobe20ns_Odd_Tests",     0, 4},
  {0}
  };


static Node FARM500_SVM_STROBE_SubFlow[] = {
  {"FARM500_SVM_CPM_MinWinStrobe_Tests",        0, 4},
  {"FARM500_SVM_CPM_MinStrobe_Tests",           0, 4},
  {"FARM500_SVM_DPM_Strobe20ns_Tests",          0},
  {"FARM500_SVM_DPM_Strobe10ns_Tests",          0, 4},
  {"FARM500_SVM_DPM_Strobe08ns_Tests",          0, 4},
  {"FARM500_SVM_DPM_4Strobe20ns_Even_Tests",    0, 4},
  {"FARM500_SVM_DPM_4Strobe20ns_Odd_Tests",     0, 4},
  {"FARM500_SVM_DPM_MinWinStrobe_Tests",        0, 4},
  {"FARM500_SVM_DPM_MinStrobe_Tests",           0, 4},
  {0}
  };


static Node FARM500_SVM_FAIL_PER_PIN_SubFlow[] = {
  {"FARM500_SVM_CPM_200nsFailPerPin_Test",    0},
  {"FARM500_SVM_CPM_200nsCT1FirstLast_Test",  0},
  {"FARM500_SVM_CPM_200nsCT2FirstLast_Test",  0},
  {"FARM500_SVM_CPM_20nsFailPerPin_Test",     0},
  {"FARM500_SVM_CPM_20nsCT1FirstLast_Test",   0},
  {"FARM500_SVM_CPM_20nsCT2FirstLast_Test",   0},
  {"FARM500_SVM_CPM_8nsFailPerPin_Test",      0, 4},
  {"FARM500_SVM_CPM_8nsCT1FirstLast_Test",    0, 4},
  {"FARM500_SVM_CPM_8nsCT2FirstLast_Test",    0, 4},
  {"FARM500_SVM_CPM_8900psFailPerPin_Test",   0, 4},
  {"FARM500_SVM_CPM_8900psCT1FL_Test",        0, 4},
  {"FARM500_SVM_CPM_8900psCT2FL_Test",        0, 4},
  {"FARM500_SVM_DPM_8900psFailPerPin_Test",   0, 4},
  {"FARM500_SVM_DPM_8900psCT1FL_Test",        0, 4},
  {"FARM500_SVM_DPM_8900psCT2FL_Test",        0, 4},
  {0}
  };

static Node FARM500_SVM_CPM_SWITCH_RES_SubFlow[] = {
  {"FARM500_SVM_CPM_Switch_Tests",            0},
  {0}
  };

static Node FARM500_SVM_MUX_Mode_SubFlow[] = {
  {"FARM500_SVM_CPM_200nsMux_Test",           0},
  {"FARM500_SVM_DPM_200nsMux_Test",           0},
  {0}
  };

static Node FARM500_SVM_MultiSite_SubFlow[] = {
  {"FARM500_SVM_CPM_200nsMultisite_Test",     0},
  {"FARM500_SVM_CPM_20nsMultisite_Test",      0},
  {"FARM500_SVM_CPM_8nsMultisite_Test",       0, 4},
  {0}
  };


static Node FARM500_SVM_CPM_SyncClock_SubFlow[] ={
  {"FARM500_SVM_CPM_SClock_Norm200ns_Test",   0},
  {"FARM500_SVM_CPM_SClkNormTSS200ns_Test",   0},
  {"FARM500_SVM_CPM_SClockFR200ns_Test",      0},
  {"FARM500_SVM_CPM_SClock_Norm20ns_Test",    0, 4},
  {"FARM500_SVM_CPM_SClockFR20ns_Test",       0, 4},
  {0}
  };  

static Node FULL_FARM500_SVM_APG_SubFlow[] ={


  {"FARM500_SVM_APG_ModeInd_20ns_Tests",     0},
  {"FARM500_SVM_APG_INC_DEC_20ns_Tests",     0},
  {"FARM500_SVM_APG_ADV_20ns_Tests",         0},
  {"FARM500_SVM_APG_DataDep_20ns_Tests",     0},
  {"FARM500_SVM_APG_ModeInd_10ns_Tests",     0},
  {"FARM500_SVM_APG_INC_DEC_10ns_Tests",     0},
  {"FARM500_SVM_APG_ADV_10ns_Tests",         0},
  {"FARM500_SVM_APG_DataDep_10ns_Tests",     0},
  {"FARM500_SVM_APG_ModeInd_08ns_Tests",     0},
  {"FARM500_SVM_APG_INC_DEC_08ns_Tests",     0},
  {"FARM500_SVM_APG_ADV_08ns_Tests",         0},
  {"FARM500_SVM_APG_DataDep_08ns_Tests",     0},
  {0}
  };   


static Node FARM500_SVM_APG_SubFlow[] ={
//  {"FARM500_SVM_APG_ModeInd_20ns_Tests",     0},
//  {"FARM500_SVM_APG_INC_DEC_20ns_Tests",     0},
//  {"FARM500_SVM_APG_ADV_20ns_Tests",         0},
//  {"FARM500_SVM_APG_DataDep_20ns_Tests",     0},
//  {"FARM500_SVM_APG_ModeInd_10ns_Tests",     0},
//  {"FARM500_SVM_APG_INC_DEC_10ns_Tests",     0},
//  {"FARM500_SVM_APG_ADV_10ns_Tests",         0},
//  {"FARM500_SVM_APG_DataDep_10ns_Tests",     0},
  {"FARM500_SVM_APG_ModeInd_08ns_Tests",     0},
  {"FARM500_SVM_APG_INC_DEC_08ns_Tests",     0},
  {"FARM500_SVM_APG_ADV_08ns_Tests",         0},
  {"FARM500_SVM_APG_DataDep_08ns_Tests",     0},
  {0}
  };   


static Node FARM500_SVM_WFCapture_SubFlow[] ={
   {"FARM500_SVM_CPM_WFCapt_TrigAddr_Test",     0},
   {"FARM500_SVM_CPM_WFCapt_TrigCnt_Test",      0},
   {0}
   };


static Node FARM500_SVM_FailOnly_SubFlow[] ={
//  {"DWBF_SystemFailOnly_100ns_Tests",            0},
//  {"DWBF_SystemFailOnly_11ns_Tests",             0},
//  {"DWBF_SystemFailOnly_10ns_Tests",             0},
//  {"DWBF_SystemFailOnly_09ns_Tests",             0},
//  {"DWBF_SystemFailOnly_08ns_Tests",             0},
//   {"FARM500_DWBCOMP_Check_Tests",                0},               
   {"FARM500_SVM_CPM_FailOnly_ResponseLog_Tests", 0},
  {0}
  };


static Node FULL_FARM500_SVM_FailOnly_SubFlow[] ={
//  {"DWBF_SystemFailOnly_100ns_Tests",            0},
//  {"DWBF_SystemFailOnly_11ns_Tests",             0},
//  {"DWBF_SystemFailOnly_10ns_Tests",             0},
//  {"DWBF_SystemFailOnly_09ns_Tests",             0},
//  {"DWBF_SystemFailOnly_08ns_Tests",             0},
  {"FARM500_SVM_CPM_FailOnly_ResponseLog_Tests", 0},
  {0}
  };

static Node FULL_FARM500_SVM_FailOnly_SubFlow[] ={
  {"DWBF_SystemFailOnly_100ns_Tests",            0},
  {"DWBF_SystemFailOnly_11ns_Tests",             0},
  {"DWBF_SystemFailOnly_10ns_Tests",             0},
  {"DWBF_SystemFailOnly_09ns_Tests",             0},
  {"DWBF_SystemFailOnly_08ns_Tests",             0},
  {"FARM500_SVM_CPM_FailOnly_ResponseLog_Tests", 0},
  {"FARM500_SystemFailOnly_Tests",                0},
  {0}
  };

static Node FULL_FARM500_SVM_DigitalSend_SubFlow[] ={
  {"FARM500_SystemFailOnly_Tests",                0},

//  {"FARM500_SVM_DPM_DpmDigSend_200ns_Tests",     0},
//  {"FARM500_SVM_DPM_DpmDigSend_20ns_Tests",      0},
//  {"FARM500_SVM_DPM_DpmDigSend_11ns_Tests",      0},
//  {"FARM500_SVM_DPM_DpmDigSend_10ns_Tests",      0},
//  {"FARM500_SVM_DPM_DpmDigSend_09ns_Tests",      0},
  {"FARM500_SVM_DPM_DpmDigSend_08ns_Tests",      0},
  {0}
  };


static Node FULL_FARM500_SVM_DigitalSend_SubFlow[] ={

  {"FARM500_SVM_DPM_DpmDigSend_200ns_Tests",     0},
  {"FARM500_SVM_DPM_DpmDigSend_20ns_Tests",      0},
  {"FARM500_SVM_DPM_DpmDigSend_11ns_Tests",      0},
  {"FARM500_SVM_DPM_DpmDigSend_10ns_Tests",      0},
  {"FARM500_SVM_DPM_DpmDigSend_09ns_Tests",      0},
  {"FARM500_SVM_DPM_DpmDigSend_08ns_Tests",      0},
  {0}
  };


  {"FARM500_SVM_DPM_DpmDigSend_08ns_Tests",      0},
  {0}
  };


static Node FARM500_SVM_SubFlow[] = {
  {"Farm500_SVM_SelfTest",                     FARM500_SVM_SelfTest_SubFlow},
  {"FARM500_SVM_PATTERNLOG_SubFlow",           FARM500_SVM_PATTERNLOG_SubFlow},
  {"FARM500_SVM_DRIVE_SubFlow",                FARM500_SVM_DRIVE_SubFlow},
  {"FARM500_SVM_STROBE_SubFlow",               FARM500_SVM_STROBE_SubFlow},
  {"FARM500_SVM_MUX_Mode_SubFlow",             FARM500_SVM_MUX_Mode_SubFlow},
  {"FARM500_SVM_CPM_SWITCH_RES_SubFlow",       FARM500_SVM_CPM_SWITCH_RES_SubFlow, 4},
  {"FARM500_SVM_MultiSite_SubFlow",            FARM500_SVM_MultiSite_SubFlow},
//  {"FARM500_SVM_DpmRepeat_SubFlow",            FARM500_SVM_DpmRepeat_SubFlow},
//  {"FARM500_SVM_CPM_SyncClock_SubFlow",        FARM500_SVM_CPM_SyncClock_SubFlow, 4},  
  {"FARM500_SVM_FAIL_PER_PIN_SubFlow",         FARM500_SVM_FAIL_PER_PIN_SubFlow},
  {"FARM500_SVM_WFCapture_SubFlow",            FARM500_SVM_WFCapture_SubFlow, 4},
  {"FARM500_SVM_FailOnly_SubFlow",             FARM500_SVM_FailOnly_SubFlow, 4},
  {"FARM500_SVM_CPM_Skew_Test",                0},
  {"FARM500_SVM_DPM_Serial_Scan_Tests",        0, 4},
  {"FARM500_SVM_CPM_MaxMarker_Test",           0},
  {"FARM500_SVM_APG_SubFlow",                  FARM500_SVM_APG_SubFlow, 4},
  {"FARM500_SVM_DigitalSend_SubFlow",          FARM500_SVM_DigitalSend_SubFlow, 4},
  {0}
  };


static Node FULL_FARM500_SVM_SubFlow[] = {
  {"Farm500_SVM_SelfTest",                     FARM500_SVM_SelfTest_SubFlow},
  {"FARM500_SVM_PATTERNLOG_SubFlow",           FARM500_SVM_PATTERNLOG_SubFlow},
  {"FULL_FARM500_SVM_DRIVE_SubFlow",           FULL_FARM500_SVM_DRIVE_SubFlow},
  {"FULL_FARM500_SVM_STROBE_SubFlow",          FULL_FARM500_SVM_STROBE_SubFlow},
  {"FARM500_SVM_MUX_Mode_SubFlow",             FARM500_SVM_MUX_Mode_SubFlow},
  {"FARM500_SVM_CPM_SWITCH_RES_SubFlow",       FARM500_SVM_CPM_SWITCH_RES_SubFlow, 4},
  {"FARM500_SVM_MultiSite_SubFlow",            FARM500_SVM_MultiSite_SubFlow},
//  {"FARM500_SVM_DpmRepeat_SubFlow",            FARM500_SVM_DpmRepeat_SubFlow},
//  {"FARM500_SVM_CPM_SyncClock_SubFlow",        FARM500_SVM_CPM_SyncClock_SubFlow, 4},  
  {"FARM500_SVM_FAIL_PER_PIN_SubFlow",         FARM500_SVM_FAIL_PER_PIN_SubFlow},
  {"FARM500_SVM_WFCapture_SubFlow",            FARM500_SVM_WFCapture_SubFlow, 4},
  {"FULL_FARM500_SVM_FailOnly_SubFlow",        FULL_FARM500_SVM_FailOnly_SubFlow, 4},
  {"FARM500_SVM_CPM_Skew_Test",                0},
  {"FARM500_SVM_DPM_Serial_Scan_Tests",        0, 4},
  {"FARM500_SVM_CPM_MaxMarker_Test",           0, 4},
  {"FULL_FARM500_SVM_APG_SubFlow",             FULL_FARM500_SVM_APG_SubFlow, 4},
  {"FULL_FARM500_SVM_DigitalSend_SubFlow",     FULL_FARM500_SVM_DigitalSend_SubFlow, 4},  
  {0}
  };

static Node FULL_FARM500_SVM_SubFlow[] = {
  {"Farm500_SVM_SelfTest",                     FARM500_SVM_SelfTest_SubFlow},
  {"FARM500_SVM_PATTERNLOG_SubFlow",           FARM500_SVM_PATTERNLOG_SubFlow},
  {"FULL_FARM500_SVM_DRIVE_SubFlow",           FULL_FARM500_SVM_DRIVE_SubFlow},
  {"FULL_FARM500_SVM_STROBE_SubFlow",          FULL_FARM500_SVM_STROBE_SubFlow},
  {"FARM500_SVM_MUX_Mode_SubFlow",             FARM500_SVM_MUX_Mode_SubFlow},
  {"FARM500_SVM_CPM_SWITCH_RES_SubFlow",       FARM500_SVM_CPM_SWITCH_RES_SubFlow, 4},
  {"FARM500_SVM_MultiSite_SubFlow",            FARM500_SVM_MultiSite_SubFlow},
//  {"FARM500_SVM_DpmRepeat_SubFlow",            FARM500_SVM_DpmRepeat_SubFlow},
//  {"FARM500_SVM_CPM_SyncClock_SubFlow",        FARM500_SVM_CPM_SyncClock_SubFlow, 4},  
  {"FARM500_SVM_FAIL_PER_PIN_SubFlow",         FARM500_SVM_FAIL_PER_PIN_SubFlow},
  {"FARM500_SVM_WFCapture_SubFlow",            FARM500_SVM_WFCapture_SubFlow, 4},
  {"FULL_FARM500_SVM_FailOnly_SubFlow",        FULL_FARM500_SVM_FailOnly_SubFlow, 4},
  {"FARM500_SVM_CPM_Skew_Test",                0},
  {"FARM500_SVM_DPM_Serial_Scan_Tests",        0, 4},
  {"FARM500_SVM_CPM_MaxMarker_Test",           0, 4},
  {"FULL_FARM500_SVM_APG_SubFlow",             FULL_FARM500_SVM_APG_SubFlow, 4},
  {"FULL_FARM500_SVM_DigitalSend_SubFlow",     FULL_FARM500_SVM_DigitalSend_SubFlow, 4},  
  {0}
  };


static Node FULL_FARM500_DVM_DRIVE_SubFlow[] = {
//  {"FARM500_DVM_CPM_Drive200ns_Test",         0},
  {"FARM500_DVM_DPM_Drive200ns_Test",         0},
//  {"FARM500_DVM_CPM_Drive20ns_Test",          0},
  {"FARM500_DVM_DPM_Drive20ns_Test",          0},
//  {"FARM500_DVM_CPM_Drive10ns_Test",          0, 4},
  {"FARM500_DVM_DPM_Drive10ns_Test",          0, 4}, 
//  {"FARM500_DVM_CPM_Drive8ns_Test",           0, 4},
  {"FARM500_DVM_DPM_Drive8ns_Test",           0, 4},
//  {"FARM500_DVM_CPM_Drive4ns_Test",           0, 4},
  {"FARM500_DVM_DPM_Drive4ns_Test",           0, 4},
  {0}
  };


static Node FULL_FARM500_DVM_DRIVE_SubFlow[] = {
  {"FARM500_DVM_CPM_Drive200ns_Test",         0},
  {"FARM500_DVM_DPM_Drive200ns_Test",         0},
  {"FARM500_DVM_CPM_Drive20ns_Test",          0},
  {"FARM500_DVM_DPM_Drive20ns_Test",          0},
  {"FARM500_DVM_CPM_Drive10ns_Test",          0, 4},
  {"FARM500_DVM_DPM_Drive10ns_Test",          0, 4}, 
  {"FARM500_DVM_CPM_Drive8ns_Test",           0, 4},
  {"FARM500_DVM_DPM_Drive8ns_Test",           0, 4},
  {"FARM500_DVM_CPM_Drive4ns_Test",           0, 4},
  {"FARM500_DVM_DPM_Drive4ns_Test",           0, 4},
  {0}
};


static Node FARM500_DVM_DRIVE_SubFlow[] = {
  {"FARM500_DVM_DPM_Drive200ns_Test",         0},
  {"FARM500_DVM_DPM_Drive20ns_Test",          0},
  {"FARM500_DVM_DPM_Drive10ns_Test",          0, 4},
  {"FARM500_DVM_DPM_Drive8ns_Test",           0, 4},  
  {"FARM500_DVM_DPM_Drive4ns_Test",           0, 4},
  {0}
  };


static Node FULL_FARM500_DVM_STROBE_SubFlow[] = {
//  {"FARM500_DVM_CPM_Strobe200ns_Test",        0},
//  {"FARM500_DVM_CPM_Strobe20ns_Test",         0},
//  {"FARM500_DVM_CPM_Strobe10ns_Test",         0, 4},
//  {"FARM500_DVM_CPM_Strobe08ns_Test",         0, 4},
  {"FARM500_DVM_CPM_Strobe04ns_Test",         0, 4},
  
  {"FARM500_DVM_DPM_Strobe200ns_Test",        0},
  {"FARM500_DVM_DPM_Strobe20ns_Test",         0},
  {"FARM500_DVM_DPM_Strobe10ns_Test",         0, 4},
  {"FARM500_DVM_DPM_Strobe08ns_Test",         0, 4},
  {"FARM500_DVM_DPM_Strobe04ns_Test",         0},
  {0}
  };


static Node FULL_FARM500_DVM_STROBE_SubFlow[] = {

  {"FARM500_DVM_CPM_Strobe200ns_Test",        0},
  {"FARM500_DVM_CPM_Strobe20ns_Test",         0},
  {"FARM500_DVM_CPM_Strobe10ns_Test",         0, 4},
  {"FARM500_DVM_CPM_Strobe08ns_Test",         0, 4},
  {"FARM500_DVM_CPM_Strobe04ns_Test",         0, 4},
  
  {"FARM500_DVM_DPM_Strobe200ns_Test",        0},
  {"FARM500_DVM_DPM_Strobe20ns_Test",         0},
  {"FARM500_DVM_DPM_Strobe10ns_Test",         0, 4},
  {"FARM500_DVM_DPM_Strobe08ns_Test",         0, 4},
  {"FARM500_DVM_DPM_Strobe04ns_Test",         0, 4},
  {0}
  };


static Node FARM500_DVM_FAIL_PER_PIN_SubFlow[] = {
  {"FARM500_DVM_CPM_200nsFailPerPin_Test",    0},
  {"FARM500_DVM_CPM_200nsCT1FL_Test",         0},
  {"FARM500_DVM_CPM_200nsCT2FL_Test",         0},
  {"FARM500_DVM_DPM_200nsFailPerPin_Test",    0},
  {"FARM500_DVM_CPM_20nsFailPerPin_Test",     0},
  {"FARM500_DVM_CPM_20nsCT1FL_Test",          0},
  {"FARM500_DVM_CPM_20nsCT2FL_Test",          0},
  {"FARM500_DVM_CPM_8nsFailPerPin_Test",      0},
  {"FARM500_DVM_CPM_8nsCT1FL_Test",           0},
  {"FARM500_DVM_CPM_8nsCT2FL_Test",           0},
  {0}
  };


static Node FARM500_DVM_MultiSite_SubFlow[] = {
  {"FARM500_DVM_CPM_200nsMultisite_Test",     0},
  {"FARM500_DVM_CPM_20nsMultisite_Test",      0},
  {"FARM500_DVM_CPM_8nsMultisite_Test",       0},
  {0}
  };


static Node FARM500_DVM_APG_SubFlow[] ={
  {"FARM500_DVM_APG_ModeInd_08ns_Tests",     0},
  {"FARM500_DVM_APG_INC_DEC_08ns_Tests",     0},
  {"FARM500_DVM_APG_ADV_08ns_Tests",         0},
  {"FARM500_DVM_APG_DataDep_08ns_Tests",     0},
  {0}
  };   


static Node FULL_FARM500_DVM_SubFlow[] = {
  {"FARM500_DVM_FAIL_PER_PIN_SubFlow",         FARM500_DVM_FAIL_PER_PIN_SubFlow},
  {"FULL_FARM500_DVM_DRIVE_SubFlow",           FULL_FARM500_DVM_DRIVE_SubFlow},
  {"FULL_FARM500_DVM_STROBE_SubFlow",          FULL_FARM500_DVM_STROBE_SubFlow},
  {"FARM500_DVM_MultiSite_SubFlow",            FARM500_DVM_MultiSite_SubFlow},
  {"FARM500_DVM_APG_SubFlow",                  FARM500_DVM_APG_SubFlow, 4},
  {0}
  };


static Node FARM500_DVM_SubFlow[] = {
  {"FARM500_DVM_FAIL_PER_PIN_SubFlow",         FARM500_DVM_FAIL_PER_PIN_SubFlow},
  {"FARM500_DVM_DRIVE_SubFlow",                FARM500_DVM_DRIVE_SubFlow},
  {"FARM500_DVM_STROBE_SubFlow",               FARM500_DVM_STROBE_SubFlow},
  {"FARM500_DVM_MultiSite_SubFlow",            FARM500_DVM_MultiSite_SubFlow},
  {"FARM500_DVM_APG_SubFlow",                  FARM500_DVM_APG_SubFlow},
  {0}
  };


static Node FULL_FARM500_DVM_SubFlow[] = {
  {"FARM500_DVM_FAIL_PER_PIN_SubFlow",         FARM500_DVM_FAIL_PER_PIN_SubFlow},
  {"FULL_FARM500_DVM_DRIVE_SubFlow",           FULL_FARM500_DVM_DRIVE_SubFlow},
  {"FULL_FARM500_DVM_STROBE_SubFlow",          FULL_FARM500_DVM_STROBE_SubFlow},
  {"FARM500_DVM_MultiSite_SubFlow",            FARM500_DVM_MultiSite_SubFlow},
  {"FARM500_DVM_APG_SubFlow",                  FARM500_DVM_APG_SubFlow, 4},
  {0}
  };


static Node FARM500_APG_ModeIndependentSetup_SubFlow[] = {
  {"FARM500_SVM_APG_ModeIndSU_20ns_Tests", 0},
  {"FARM500_DVM_APG_ModeIndSU_08ns_Tests", 0},
  {0}
  };


static Node FARM500_SVM_HardWare_AidedSearch_SubFlow[] ={
  {"FARM500_SVM_HW_AidedSearch_TG1Tests",                   0},
  {"FARM500_SVM_HW_AidedSearch_TG2Tests",                   0},
  {"FARM500_SVM_HW_AidedSearch_TG3Tests",                   0},
  {"FARM500_SVM_HW_AidedSearch_TG4Tests",                   0},
  {0}
  };


static Node UNRELEASED_FARM500_SubFlows[] = {
//  {"FARM500_Registers_CrossTalk_Test",            0},
//  {"FARM500_SVM_APG_SubFlow",                     FARM500_SVM_APG_SubFlow},
//  {"FARM500_SVM_DigitalSend_SubFlow",             FARM500_SVM_DigitalSend_SubFlow},
//  {"FARM500_APG_ModeIndependentSetup_SubFlow",    FARM500_APG_ModeIndependentSetup_SubFlow},
//  {"FARM500_DVM_APG_SubFlow",                     FARM500_DVM_APG_SubFlow},
//  {"FARM500_SVM_HardWare_AidedSearch_SubFlow",    FARM500_SVM_HardWare_AidedSearch_SubFlow},
//  {"FARM500_SVM_CPM_MaxMarker_Test",              0},
//  {"FARM500_DVM_CPM_Strobe04ns_Test",             0},
//  {"FARM500_DVM_DPM_Strobe04ns_Test",             0},
//  {"FARM500_SVM_CPM_SClockFR20ns_Test",           0},
//  {"FARM500_LookupRegisterDiag",                  0},
  {0}
  };


static Node FARM500_DIAG[] = {
  {"FARM500_REGISTERS_SubFlow",                FARM500_REGISTERS_SubFlow},
  {"FARM500_SVM_SubFlow",                      FARM500_SVM_SubFlow},
  {"FARM500_DVM_SubFlow",                      FARM500_DVM_SubFlow},
  {"FARM500_APG_ModeIndependentSetup_SubFlow", FARM500_APG_ModeIndependentSetup_SubFlow},
//  {"FARM500_SVM_HardWare_AidedSearch_SubFlow", FARM500_SVM_HardWare_AidedSearch_SubFlow},
//  {"UNRELEASED_FARM500_SubFlows",              UNRELEASED_FARM500_SubFlows, 4},
  {0}
  };


static Node FARM500_MEMORY_TESTS[] = {
  {"FARM500_CPMVector_Memory_Test",          0},
  {"FARM500_RespLog_Memory_Test",            0},
  {"FARM500_SCPVD_Memory_Test",              0},
  {"FARM500_DPMVector_Memory_Test",          0},
//  {"FARM500_TG1L_Marker_Memory_Test",        0},
//  {"FARM500_TG2L_Marker_Memory_Test",        0},
//  {"FARM500_TG3L_Marker_Memory_Test",        0},
//  {"FARM500_TG4L_Marker_Memory_Test",        0},
//  {"FARM500_TG1_Marker_Memory_Test",         0},
//  {"FARM500_TG2_Marker_Memory_Test",         0},
//  {"FARM500_TG3_Marker_Memory_Test",         0},
//  {"FARM500_TG4_Marker_Memory_Test",         0},
//  {"FARM500_TG12Event_Memory_Test",          0},
//  {"FARM500_TG34Event_Memory_Test",          0},
  {"FARM500_DpmMajorCarry16ns_Tests",        0},
  {"FARM500_DpmMajorCarry08ns_Tests",        0},
  {0}
  };
  

static Node FARM500_BOARD_DIAG[] = {
  {"FULL_FARM500_REGISTERS_SubFlow",           FULL_FARM500_REGISTERS_SubFlow},
//  {"FARM500_REGISTERS_SubFlow",                FARM500_REGISTERS_SubFlow},
  {"FARM500_MEMORY_TESTS",                     FARM500_MEMORY_TESTS},
  {"FULL_FARM500_SVM_SubFlow",                 FULL_FARM500_SVM_SubFlow},
  {"FULL_FARM500_DVM_SubFlow",                 FULL_FARM500_DVM_SubFlow},
  {"FARM500_APG_ModeIndependentSetup_SubFlow", FARM500_APG_ModeIndependentSetup_SubFlow},
//  {"FARM500_SVM_HardWare_AidedSearch_SubFlow", FARM500_SVM_HardWare_AidedSearch_SubFlow},
//  {"UNRELEASED_FARM500_SubFlows",              UNRELEASED_FARM500_SubFlows, 4},
  {0}, {0}, {0}, {0}, {0}
  };


// TSI Board Subflows

static Node TSI500_REGISTERS_SubFlow[] = {
  {"TSI500_Registers",                        0},
  {0}
  };


static Node TSI500_Counters_SubFlow[] = {
  {"TSI500_CPAALP_Counter_Test",             0},
  {"TSI500_DPAIM_Counter_Test",              0},
  {"TSI500_FailCountLog_Counter_Test",       0},
  {"TSI500_DPM_LTSA_Counter_Test",           0},
  {"TSI500_CPM_LTSA_Counter_Test",           0},
  {0}
  };


static Node TSI500_StopOnMode_SubFlow[] = {
  {"TSI500_StopOnCnt40ns_Tests",              0},
  {"TSI500_StopOnCnt_Freq_Tests",             0,3,3},
  {"TSI500_StopOnAddr40ns_Tests",             0},
  {"TSI500_StopOnAddr_Freq_Tests",            0,3,3},
  {"TSI500_StopOnAddrPlusCnt40ns_Tests",      0},
  {"TSI500_StopOnAddrPlusCnt_Freq_Tests",     0,3,3},
  {0}
  };


static Node TSI500_TCI_SubFlow[] = {
  {"TSI500_TCI_Tests",                  0},
  {"TSI500_TCI_Freq_Tests",             0},
  {0}
  };


static Node TSI500_FLAGS_SubFlow[] = {
  {"TSI500_Flags_Tests",                0},
  {"TSI500_Flags_Freq_Tests",           0},
  {0}
  };


static Node TSI500_CPMAddrLog_LTSALog_SubFlow[] = {
  {"TSI500_CpmAddr_and_Ltsa_Log_Tests",                0},
  {"TSI500_CpmAddr_and_Ltsa_Freq_Log_Tests",           0},
  {0}
  };


static Node TSI500_DPMAddrLog_LTSALog_SubFlow[] = {
  {"TSI500_DpmAddr_and_Ltsa_Log_Tests",                0},
  {"TSI500_DpmAddr_and_Ltsa_Freq_Log_Tests",           0},
  {0}
  };


static Node TSI500_CPM_RPT_SubFlow[] = {
  {"TSI500_RepeatCounter_Tests",               0},
  {"TSI500_RepeatCounter_Freq_Tests",          0},
  {0}
  };

static Node TSI500_RPTP_SubFlow[] = {
  {"TSI500_RepeatUntilPass_Test",            0},
  {"TSI500_RepeatUntilPass_DVMTest",         0},
  {0}
  };

static Node TSI500_LoopCounter_SubFlow[] = {
  {"TSI500_LoopCounter1_Tests",                0},
  {"TSI500_LoopCounter1_Freq_Tests",           0,3,3},
  {"TSI500_LoopCounter2_Tests",                0},
  {"TSI500_LoopCounter2_Freq_Tests",           0,3,3},
  {"TSI500_LoopCounter3_Tests",                0},
  {"TSI500_LoopCounter3_Freq_Tests",           0,3,3},
  {"TSI500_LoopCounter4_Tests",                0},
  {"TSI500_LoopCounter4_Freq_Tests",           0,3,3},
  {0}
  };


static Node TSI500_JSR_SubFlow[] = {
  {"TSI500_JSR_Tests",                          0},
  {"TSI500_JSR__Freq_Tests",                    0,3,3},
  {"TSI500_JSRI_Tests",                         0},
  {0}
  };

static Node TSI500_CpmCallingDpm_SubFlow[] =
{
  {"TSI500_Cpm_Calling_Dpm_40ns_Tests",      0},
  {"TSI500_Cpm_Calling_Dpm_16ns_Tests",      0},
  {"TSI500_Cpm_Calling_Dpm_11ns_Tests",      0},
  {"TSI500_Cpm_Calling_Dpm_10ns_Tests",      0},
  {"TSI500_Cpm_Calling_Dpm_09ns_Tests",      0},
  {"TSI500_Cpm_Calling_Dpm_08ns_Tests",      0},
  {0}
};


static Node TSI500_Igenp_Instructions_SubFlows[] = {
  {"TSI500_CPM_RPT_SubFlow",                    TSI500_CPM_RPT_SubFlow},
  {"TSI500_RPTP_SubFlow",                       TSI500_RPTP_SubFlow, 4},
  {"TSI500_LoopCounter_SubFlow",                TSI500_LoopCounter_SubFlow},
  {"TSI500_JSR_SubFlow",                        TSI500_JSR_SubFlow},
  {"TSI500_Rpt_DCn_Tests",                              0},
  {"TSI500_Rpt_DCn_Freq_Tests",                         0},
  {"TSI500_JMP_Tests",                                  0},
  {"TSI500_JMP_Freq_Tests",                             0},
  {"TSI500_Stop_On_Fail_Tests",                         0},
  {"TSI500_IgnoreFailInstr_Tests",                      0},
  {"TSI500_LDA_Lower_Tests",                            0},
  {"TSI500_LDA_Upper_Tests",                            0},
  {"TSI500_CONT_Mode_Tests",                            0},
  {0}
  };


static Node TSI500_SWC_Logging_SubFlows[] = {
  {"TSI500_SWCLog_40ns_Tests",                         0},
  {"TSI500_SWCLog_Freq_Tests",                         0},
  {0}
  };


static Node TSI500_IgnoreFailOnMode_SubFlow[] = {
  {"TSI500_IgFailAlignCnt16and33_Tests",            0, 4},
  {"TSI500_DVM_IgFailAlignCnt16and33_Tests",        0, 4},
  {"TSI500_IgFailAlignCnt16and33_Early_Tests",      0, 4},
  {"TSI500_DVM_IgFailAlignCnt16and33_Early_Tests",  0, 4},
  {"TSI500_IgFailAlignAddr15and32_Tests",           0, 4},
  {"TSI500_DVM_IgFailAlignAddr15and32_Tests",       0, 4},
  {"TSI500_IgFailAlignAddr15and32_Early_Tests",     0, 4},
  {"TSI500_DVM_IgFailAlignAddr15and32_Early_Tests", 0, 4},
  {"TSI500_IgFailOnCnt40ns_Tests",                  0},
  {"TSI500_IgFailOnCnt_Freq_Tests",                 0,3,3},
  {"TSI500_IgFailOnCnt_DVM_Tests",                  0, 4},
  {"TSI500_IgnoreFailOnAddr40ns_Tests",             0},
  {"TSI500_IgnoreFailOnAddr_DVM_Tests",             0, 4},
  {"TSI500_IgnoreFailOnAddr_Freq_Tests",            0,3,3},
  {"TSI500_IgnoreFailOnAddrPlusCnt40ns_Tests",      0},
  {"TSI500_IgnoreFailOnAddrPlusCnt_DVM_Tests",      0, 4},
  {"TSI500_IgnoreFailOnAddrPlusCnt_Freq_Tests",     0,3,3},
  {0}
  };


static Node TSI500_LoopOnMode_SubFlow[] = {
  {"TSI500_LoopOnCnt40ns_Tests",               0},
  {"TSI500_LoopOnCnt_DVM_Tests",               0,4},
  {"TSI500_LoopOnCnt_Freq_Tests",              0,3,3},
  {"TSI500_LoopOnAddr40ns_Tests",              0},
  {"TSI500_LoopOnAddr_DVM_Tests",              0,4},
  {"TSI500_LoopOnAddr_Freq_Tests",             0,3,3},
  {"TSI500_LoopOnAddrPlusCnt40ns_Tests",       0},
  {"TSI500_LoopOnAddrPlusCnt_DVM_Tests",       0,4},
  {"TSI500_LoopOnAddrPlusCnt_Freq_Tests",      0,3,3},
  {0}
  };


static Node TSI500_FailProcessing_SubFlow[] = {
  {"TSI500_CPM_CpmFailat_CT1_Tests",               0},
  {"TSI500_CPM_CpmFailatCT1_VaribleBase_Tests",    0},
  {0}
  };


static Node TSI500_Frequency_Counter_SubFlow[] = {
  {"TSI500_Asynchronous_FreqCounter",               0},
  {"TSI500_Synchronous_FreqCounter",                0},
  {"TSI500_DCOMP_path_FreqCounter",                 0, 4},
  {"TSI500_ACPMU_path_FreqCounter",                 0, 4},
  {0}
  };


static Node TSI500_ScopeSync_SubFlow[] = {
  {"TSI500_ScopeSyncTrigOnCnt40ns_Tests",           0},
  {"TSI500_ScopeSyncTrigOnCnt16ns_Tests",           0},
  {"TSI500_ScopeSyncTrigOnCnt08ns_Tests",           0, 4},
  {"TSI500_ScopeSyncTrigOnAddr40ns_Tests",          0},
  {"TSI500_ScopeSyncTrigOnAddr16ns_Tests",          0},
  {"TSI500_ScopeSyncTrigOnAddr08ns_Tests",          0, 4},
  {"TSI500_ScopeSyncTrigOnAddrPlusCnt40ns_Tests",   0},
  {"TSI500_ScopeSyncTrigOnAddrPlusCnt16ns_Tests",   0},
  {"TSI500_ScopeSyncTrigOnAddrPlusCnt08ns_Tests",   0, 4},
  {"TSI500_ScopeSyncPinChTrig_40ns_Tests",          0},
  {"TSI500_ScopeSyncPinChTrigLast16_40ns_Tests",    0},
  {"TSI500_ScopeSyncPinChTrig_16ns_Tests",          0},
  {"TSI500_ScopeSyncPinChTrig_08ns_Tests",          0, 4},
  {"TSI500_DPMScopeSyncPinChTrig_40ns_Tests",       0},
  {"TSI500_DPMScopeSyncPinChTrig_16ns_Tests",       0},
  {"TSI500_DPMScopeSyncPinChTrig_12ns_Tests",       0},
  {"TSI500_DPMScopeSyncPinChTrig_08ns_Tests",       0, 4},
  {0}
  };


static Node TSI500_Stop_On_FailCount_SubFlow[] = {
  {"TSI500_FailCounter_Tests",                0},
  {"TSI500_FailCounter_DVM_Tests",            0, 4},
  {0}
  };


static Node TSI500_Quad_FailLog_SubFlow[] = {
  {"TSI500_FailQuadLog_40ns_Tests",                0},
  {"TSI500_DVM_FailQuadLog_Tests",                 0,4},
  {"TSI500_FailQuadLog_Freq_Tests",                0,3,3},
  {"TSI500_DPM_FailQuadLog_Tests",                 0},
  {0}
  };


static Node TSI500_FlmyLog_SubFlow[] = {
  {"TSI500_FlmyLog_40ns_Tests",                0},
  {"TSI500_FlmyLog_Freq_Tests",                0},
  {"TSI500_DVM_FlmyLog_Tests",                 0},
  {0}
  };


static Node TSI500_FailCountLog_SubFlow[] = {
  {"TSI500_FailCountLogA_Tests",                   0},
  {"TSI500_FailCountLogA_DVM_Tests",               0,4},
  {"TSI500_FailCountLogB_Tests",                   0},
  {"TSI500_FailCountLogB_DVM_Tests",               0,4},
  {0}
  };


static Node TSI500_SeqMatch_SubFlow[] = {
  {"TSI500_SeqMatch_Test",                   0},
  {"TSI500_SeqMatch_Freq_Test",              0, 4},
  {"TSI500_SeqMatch_DVM_Test",               0, 4},
  {"TSI500_SeqMatch_MakeFail_Freq_Test",     0},
  {"TSI500_SeqMatch_Mask_Freq_Test",         0, 4},
  {"TSI500_SeqMatch_Mask_Test",              0},
  {"TSI500_SeqMatch_DVM_Mask_Test",          0, 4},
  {"TSI500_SeqMatch_WalkOneLower_Test",      0},
  {"TSI500_SeqMatch_WalkOneUpper_Test",      0},
  {0}
  };


static Node TSI500_BranchOn_SubFlow[] = {
  {"TSI500_BranchOnFail_Test",              0},
  {"TSI500_BranchOnPass_Test",              0, 4},
  {0}
  };


static Node TSI500_PAVLog_SubFlow[] = {
  {"TSI500_CpmPAVLog_20nsTests",               0},
  {"TSI500_CpmPAVLog_12nsTests",               0},
  {"TSI500_CpmPAVLog_08nsTests",               0, 4},
  {"TSI500_DpmPAVLog_20nsTests",               0},
  {"TSI500_DpmPAVLog_12nsTests",               0},
  {"TSI500_DpmPAVLog_08nsTests",               0, 4},
  {0}
  };


static Node TSI500_LLALog_SubFlow[] = {
  {"TSI500_LLA_Log_Tests",                          0},
  {"TSI500_LLA_Log_Freq_Tests",                     0},
  {"TSI500_LLA_Log_FailOnly_Fail11nsTests",         0},
  {"TSI500_LLA_Log_FailOnly_Pass11nsTests",         0},
  {"TSI500_LLA_Log_FailOnly_Fail10nsTests",         0},
  {"TSI500_LLA_Log_FailOnly_Pass10nsTests",         0},
  {"TSI500_LLA_Log_FailOnly_Fail9nsTests",          0},
  {"TSI500_LLA_Log_FailOnly_Pass9nsTests",          0},
  {"TSI500_LLA_Log_FailOnly_Fail8nsTests",          0},
  {"TSI500_LLA_Log_FailOnly_Pass8nsTests",          0},
  {"TSI500_LLA_Log_FailOnly_Fail40nsTests",         0},
  {"TSI500_LLA_Log_FailOnly_Pass40nsTests",         0},
  {0}
  };


static Node TSI500_DpmShiftLog_SubFlow[] = {
  {"TSI500_DpmShiftLog_WalkingOnes_Tests",              0},
  {"TSI500_DpmShiftLog_WalkingOnes_Freq_Tests",         0,3,3},
  {"TSI500_DpmShiftLog_RepPattern_Tests",               0},
  {"TSI500_DpmShiftLog_RepPattern_Freq_Tests",          0,3,3},
  {0}
  };

static Node TSI500_FailOnly_SubFlow[] = {
  {"TSI500_CPMALogFailOnly_Tests",                         0, 4},
  {"TSI500_CpmLTSALogFailOnly_Tests",                      0},
  {"TSI500_CpmPAVLogFailOnly_Tests",                       0},
  {"TSI500_CpmFailQuadLogFailOnly_Tests",                  0},
  {"TSI500_DPMALogFailOnly_Tests",                         0, 4},
  {"TSI500_DpmLTSALogFailOnly_Tests",                      0, 4},
  {"TSI500_DpmPAVLogFailOnly_Tests",                       0, 4},
  {"TSI500_DpmFailQuadLogFailOnly_Tests",                  0, 4},
  {"TSI500_DpmShiftLog_Shift48_FailOnlyEvenTests",         0},
  {"TSI500_DpmShiftLog_Shift48_FailOnlyOddTests",          0},
  {0}
  }; 

static Node TSI500_Memory_SubFlow[] = {
  {"TSI500_CPMAddressLog_Memory_Test",       0},
  {"TSI500_DPMControl_Memory_Test",          0},
  {"TSI500_DPMControlA_Memory_Test",         0},
  {"TSI500_DPMControlB_Memory_Test",         0},
  {"TSI500_DPMALog_Memory_Test",             0},
  {"TSI500_DPMShiftLog_Memory_Test",         0},
  {"TSI500_Instruction_Memory_Test",         0},
  {"TSI500_InstData_Memory_Test",            0},
  {"TSI500_Stack_Memory_Test",               0},
  {"TSI500_DPMLTSA_Memory_Test",             0},
  {"TSI500_FailCountA_Memory_Test",          0},
  {"TSI500_FailCountB_Memory_Test",          0},
  {"TSI500_Period_Memory_Test",              0},
  {"TSI500_SSPeriod_Memory_Test",            0},
  {"TSI500_SSTG1_Memory_Test",               0},
  {"TSI500_SSTG2_Memory_Test",               0},
  {"TSI500_SSTG3_Memory_Test",               0},
  {"TSI500_SSTG4_Memory_Test",               0},
  {"TSI500_SSTG12Event_Memory_Test",         0},
  {"TSI500_SSTG34Event_Memory_Test",         0},
  {"TSI500_DPM_ScopeSync_Memory_Test",       0},
  {"TSI500_DPMRptCnt0_Memory_Test",          0},
  {"TSI500_DPMRptCnt1_Memory_Test",          0},
  {"TSI500_CPMLTSA_Memory_Test",             0},
  {"TSI500_CPMSS_Memory_Test",               0},
  {0}
  };


static Node TSI500_SelfTests_SubFlow[] = {
  {"TSI500_LTSACPM_SelfTest",                0},
  {"TSI500_ScopeSyncCPM_SelfTest",           0},
  {"TSI500_LTSADPM_SelfTest",                0},
  {"TSI500_ScopeSyncDPM_SelfTest",           0},
  {0}
  };

static Node TSI500_DpmRepeat_SubFlow[] = {
  {"TSI500_SVM_DPM_200nsRepeat_Test",              0},
  {"TSI500_SVM_DPM_20nsRepeat_Test",               0},  
  {"TSI500_SVM_DPM_11nsRepeat_Test",               0},  
  {"TSI500_SVM_DPM_10nsRepeat_Test",               0},
  {"TSI500_SVM_DPM_09nsRepeat_Test",               0},  
  {"TSI500_SVM_DPM_08nsRepeat_Test",               0},   
  {0}
  };

static Node TSI500_BL4_DEBUG_DIAG[] = {
   {"TSI500_Counters_SubFlow",                TSI500_Counters_SubFlow},
   {"TSI500_StopOnCnt_Freq_Tests",              0},
   {"TSI500_StopOnAddr_Freq_Tests",             0},
   {"TSI500_StopOnAddrPlusCnt_Freq_Tests",      0},
   {"TSI500_RepeatUntilPass_FreqTest",          0},
   {"TSI500_LoopCounter1_Freq_Tests",           0},
   {"TSI500_LoopCounter2_Freq_Tests",           0},
   {"TSI500_LoopCounter3_Freq_Tests",           0},
   {"TSI500_LoopCounter4_Freq_Tests",           0},
   {"TSI500_JSR__Freq_Tests",                   0},
   {"TSI500_IgFailOnCnt_Freq_Tests",            0},
   {"TSI500_IgnoreFailOnAddr_Freq_Tests",       0},
   {"TSI500_IgnoreFailOnAddrPlusCnt_Freq_Tests",0},
   {"TSI500_LoopOnCnt_Freq_Tests",              0},
   {"TSI500_LoopOnAddr_Freq_Tests",             0},
   {"TSI500_LoopOnAddrPlusCnt_Freq_Tests",      0},
   {"TSI500_CPM_CpmFailatCT2_Tests",            0},
   {"TSI500_FailCounter_Freq_Tests",            0},
   {"TSI500_FailQuadLog_Freq_Tests",            0},
   {"TSI500_FailCountLog_SubFlow",            TSI500_FailCountLog_SubFlow},
   {"TSI500_DpmShiftLog_WalkingOnes_Freq_Tests",0},
   {"TSI500_DpmShiftLog_RepPattern_Freq_Tests", 0},
   {"TSI500_FailOnly_SubFlow",                TSI500_FailOnly_SubFlow},
   {"TSI500_CpmCallingDpm_SubFlow",           TSI500_CpmCallingDpm_SubFlow},
   {0}
};

static Node TSI500_DIAG[] = {
  {"TSI500_REGISTERS_SubFlow",               TSI500_REGISTERS_SubFlow},
  {"TSI500_Counters_SubFlow",                TSI500_Counters_SubFlow,3,3},
  {"TSI500_CPMAddrLog_LTSALog_SubFlow",      TSI500_CPMAddrLog_LTSALog_SubFlow},
  {"TSI500_StopOnMode_SubFlow",              TSI500_StopOnMode_SubFlow},
  {"TSI500_DPMAddrLog_LTSALog_SubFlow",      TSI500_DPMAddrLog_LTSALog_SubFlow},
  {"TSI500_TCI_SubFlow",                     TSI500_TCI_SubFlow},
  {"TSI500_FLAGS_SubFlow",                   TSI500_FLAGS_SubFlow},
  {"TSI500_Igenp_Instruction_SubFlows",      TSI500_Igenp_Instructions_SubFlows},
  {"TSI500_IgnoreFailOnMode_SubFlow",        TSI500_IgnoreFailOnMode_SubFlow},
  {"TSI500_LoopOnMode_SubFlow",              TSI500_LoopOnMode_SubFlow},
  {"TSI500_FailProcessing_SubFlow",          TSI500_FailProcessing_SubFlow, 4},
  {"TSI500_SWC_Logging_SubFlows",            TSI500_SWC_Logging_SubFlows},
  {"TSI500_Frequency_Counter_SubFlow",       TSI500_Frequency_Counter_SubFlow},
  {"TSI500_ScopeSync_SubFlow",               TSI500_ScopeSync_SubFlow},
  {"TSI500_PeriodSwitching",                 0},
  {"TSI500_Stop_On_FailCount_SubFlow",       TSI500_Stop_On_FailCount_SubFlow},
  {"TSI500_Quad_FailLog_SubFlow",            TSI500_Quad_FailLog_SubFlow},
  {"TSI500_SeqMatch_SubFlow",                TSI500_SeqMatch_SubFlow},
  {"TSI500_BranchOn_SubFlow",                TSI500_BranchOn_SubFlow},
  {"TSI500_PAVLog_SubFlow",                  TSI500_PAVLog_SubFlow},
  {"TSI500_LLALog_SubFlow",                  TSI500_LLALog_SubFlow, 4},
  {"TSI500_DpmShiftLog_SubFlow",             TSI500_DpmShiftLog_SubFlow},
  {"TSI500_FailOnly_SubFlow",                TSI500_FailOnly_SubFlow,3,3},
  {"TSI500_SystemFailOnly_Tests",            0, 4},
  {"TSI500_CpmCallingDpm_SubFlow",           TSI500_CpmCallingDpm_SubFlow,3,3},
  {"TSI500_DpmRepeat_SubFlow",               TSI500_DpmRepeat_SubFlow},
  {0}
  };

static Node TSI500_BOARD_DIAG[] = {
  {"TSI500_REGISTERS_SubFlow",               TSI500_REGISTERS_SubFlow},
  {"TSI500_Memory_SubFlow",                  TSI500_Memory_SubFlow},
  {"TSI500_SelfTests_SubFlow",               TSI500_SelfTests_SubFlow},
  {"TSI500_Counters_SubFlow",                TSI500_Counters_SubFlow,3,3},
  {"TSI500_CPMAddrLog_LTSALog_SubFlow",      TSI500_CPMAddrLog_LTSALog_SubFlow},
  {"TSI500_StopOnMode_SubFlow",              TSI500_StopOnMode_SubFlow},
  {"TSI500_DPMAddrLog_LTSALog_SubFlow",      TSI500_DPMAddrLog_LTSALog_SubFlow},
  {"TSI500_TCI_SubFlow",                     TSI500_TCI_SubFlow},
  {"TSI500_FLAGS_SubFlow",                   TSI500_FLAGS_SubFlow},
  {"TSI500_Igenp_Instruction_SubFlows",      TSI500_Igenp_Instructions_SubFlows},
  {"TSI500_IgnoreFailOnMode_SubFlow",        TSI500_IgnoreFailOnMode_SubFlow},
  {"TSI500_LoopOnMode_SubFlow",              TSI500_LoopOnMode_SubFlow},
  {"TSI500_FailProcessing_SubFlow",          TSI500_FailProcessing_SubFlow, 4},
  {"TSI500_SWC_Logging_SubFlows",            TSI500_SWC_Logging_SubFlows},
  {"TSI500_Frequency_Counter_SubFlow",       TSI500_Frequency_Counter_SubFlow},
  {"TSI500_ScopeSync_SubFlow",               TSI500_ScopeSync_SubFlow},
  {"TSI500_PeriodSwitching",                 0},
  {"TSI500_Stop_On_FailCount_SubFlow",       TSI500_Stop_On_FailCount_SubFlow},
  {"TSI500_Quad_FailLog_SubFlow",            TSI500_Quad_FailLog_SubFlow},
  {"TSI500_SeqMatch_SubFlow",                TSI500_SeqMatch_SubFlow},
  {"TSI500_BranchOn_SubFlow",                TSI500_BranchOn_SubFlow},
  {"TSI500_PAVLog_SubFlow",                  TSI500_PAVLog_SubFlow},
  {"TSI500_LLALog_SubFlow",                  TSI500_LLALog_SubFlow, 4},
  {"TSI500_DpmShiftLog_SubFlow",             TSI500_DpmShiftLog_SubFlow},
  {"TSI500_FailOnly_SubFlow",                TSI500_FailOnly_SubFlow,3,3},
  {"TSI500_SystemFailOnly_Tests",            0, 4},
  {"TSI500_CpmCallingDpm_SubFlow",           TSI500_CpmCallingDpm_SubFlow,3,3},
  {"TSI500_DpmRepeat_SubFlow",               TSI500_DpmRepeat_SubFlow},
  {0}, {0}, {0}, {0}, {0}
  };


// Vx500 Flows

static Node Vx500_Board_Diag[] = {
  {"TPATNT_BOARD_DIAG",                     TPATNT_BOARD_DIAG},
  {"PECHF_BOARD_DIAG",                      PECHF_BOARD_DIAG},
  {"CBIFNT_BOARD_DIAG",                     CBIFNT_BOARD_DIAG},
  {"DWBFNT_BOARD_DIAG",                     DWBFNT_BOARD_DIAG},
  {"TSI500_BOARD_DIAG",                     TSI500_BOARD_DIAG},
  {"FARM500_BOARD_DIAG",                    FARM500_BOARD_DIAG},
  {0}
  };

static Node Vx500_Board_Diag_GL[] = {
  {"TLBD_BOARD_DIAG",                       TLBD_BOARD_DIAG},
  {"PECHF_BOARD_DIAG",                      PECHF_BOARD_DIAG},
  {"CBIFGL_BOARD_DIAG",                     CBIFGL_BOARD_DIAG},
  {"DWBFNT_BOARD_DIAG",                     DWBFNT_BOARD_DIAG},
  {"TSI500_BOARD_DIAG",                     TSI500_BOARD_DIAG},
  {"FARM500_BOARD_DIAG",                    FARM500_BOARD_DIAG},
  {0}
  };

static Node Vx500_Diag[] = {
  {"PECHF_DIAG",                            PECHF_DIAG},
  {"FARM500_DIAG",                          FARM500_DIAG},
  {"TSI500_DIAG",                           TSI500_DIAG},
  {"DWBFNT_FAILONLY_Subflow",               DWBFNT_FAILONLY_Subflow, 4}, 
  {0}
  };

static Node Vx500_BL4_Debug[] = {
   {"TSI500_BL4_DEBUG",                     TSI500_BL4_DEBUG_DIAG,4},
   {0}
  };

static Node Vx500_BL4_Debug_GL[] = {
   {"TSI500_BL4_DEBUG",                     TSI500_BL4_DEBUG_DIAG,4},
   {0}
  };

static Node Vx500_TB_Diag[] = {
  //  {"CAL_Levels",                            0},
  {"CAL_StandardTime",                      0},
  {"TPATNT_BOARD_DIAG",                     TPATNT_BOARD_DIAG},
  {"TSI500_BOARD_DIAG",                     TSI500_BOARD_DIAG},
  {"FARM500_BOARD_DIAG",                    FARM500_BOARD_DIAG},
  {"CBIFNT_BOARD_DIAG",                     CBIFNT_BOARD_DIAG},
  {"DWBFNT_BOARD_DIAG",                     DWBFNT_BOARD_DIAG},
  {0}
  };

static Node Vx500_TB_Diag_GL[] = {
  {"CAL_StandardTime",                      0},
  {"TLBD_BOARD_DIAG",                       TLBD_BOARD_DIAG},
  {"TSI500_BOARD_DIAG",                     TSI500_BOARD_DIAG},
  {"FARM500_BOARD_DIAG",                    FARM500_BOARD_DIAG},
  {"CBIFGL_BOARD_DIAG",                     CBIFGL_BOARD_DIAG},
  {"DWBFNT_BOARD_DIAG",                     DWBFNT_BOARD_DIAG},
  {0}
  };


static Node UnreleasedVX500Flows[] = {
  {"UNRELEASED_FARM500_SubFlows",       UNRELEASED_FARM500_SubFlows},
  {0}
  };


// The namess FULL_DIAG and FULL_BOARD_DIAG are present in the dcv file and must occur in
// this table in order to prevent an error during loading of the dcv.

static Node vx500Flows[] = {
  {"FULL_BOARD_DIAG",                       Vx500_Board_Diag},          
  {"FULL_DIAG",                             Vx500_Diag},
  //  {"SYSTEM2_Flows",                         Vx500_System2_Flows},
  {"TESTBAY_BOARD_DIAG",                    Vx500_TB_Diag},
  {"VX3_BL4_Debug",                         Vx500_BL4_Debug,4},
  //  {"UnreleasedVX500Flows",              UnreleasedVX500Flows,     DiagEngrBaseline},
  {0}
  };

static Node vx500Flows_GL[] = {
  {"FULL_BOARD_DIAG",                       Vx500_Board_Diag_GL},
  {"FULL_DIAG",                             Vx500_Diag},
  //{"SYSTEM2_Flows",                         Vx500_System2_Flows},
  {"TESTBAY_BOARD_DIAG",                    Vx500_TB_Diag_GL},
  {"VX3_BL4_Debug",                         Vx500_BL4_Debug_GL,4},
  {"UnreleasedVX500Flows",                  UnreleasedVX500Flows,     DiagEngrBaseline},
  {0}
  };

//End VX500 Flow

//Analog Clock Option

static Node AnalogClock_Diag[] = {
  {"High_Speed_Analog_Clock_Test",     0},
  {0}
  };


static Node AnalogClockDiag_Flows[] = {
  {"FULL_DIAG",                             AnalogClock_Diag},
  {0}
  };


enum {PortLocation =  90};                          // 0 is top, 90 is right side, 180 is
                                                    // bottom, 270 is left side.


// Hash table logic used to prevent a subflow from being output twice

typedef struct HashNode HashNode;                   // Prototype


typedef struct HashNode {
HashNode* link;
char*     name;
} HashNode;


class HashTable {

HashNode* tbl[1031];                                // The actual table itself (size is a
                                                    // prime number).
public:

  HashTable();
 ~HashTable() {}

  void insert(char* name);                          // insert name in table

  l_bool in(char* name);                              // returns true when name is in table

private:

  int hash(char* name);                             // Compute index into table based on
  };                                                // name alone


static HashTable hashTable;                         // Instance of hash table

static Node      calLevelNode_FCT  = {"CAL_Levels_FCT",     0 };

static Node      pecDiagNode_pre5 =  {"PECHF_Diags_PreBL5", 0 };
static Node      pecDiagNode_FCT   = {"PECHF_Diags_FCT",    0 };

static Node      pecLevelsNode_FCT = {"PECHF_Levels_FCT",   0 };

static Node      pecQLevelsNode_FCT= {"PECHF_QLevels_FCT",  0 };

static Node      farmBDiagNode_FCT = {"FARMNT_BOARD_FCT_DIAG",  FARMNT_BOARD_FCT_DIAG};

static Node      farmDiagNode_FCT  = {"FARMNT_FCT_DIAG",        FARMNT_FCT_DIAG};

static Node      farmQDiagNode_FCT = {"FARMNT_FCT_QDIAG",       FARMNT_FCT_QDIAG};

static Node      tsintNode_3    =    {"BASELINE_3_TSINT_TESTS",  BASELINE_3_TSINT_TESTS};
static Node      tsintNode_4    =    {"BASELINE_4_TSINT_TESTS",  BASELINE_4_TSINT_TESTS};
static Node      farmNtNode_3   =    {"BASELINE_3_FARMNT_TESTS", BASELINE_3_FARMNT_TESTS};
static Node      farmNtNode_5   =    {"BASELINE_5_FARMNT_TESTS", BASELINE_5_FARMNT_TESTS};
static Node      farmNtNode_3_FCT  = {"BASELINE_3_FARMNT_FCT_TESTS", BASELINE_3_FARMNT_FCT_TESTS};
static Node      farmNtNode_5_FCT  = {"BASELINE_5_FARMNT_FCT_TESTS", BASELINE_5_FARMNT_FCT_TESTS};
static Node      farmNtCrossTalkNode_5   =   {"FARMNT_Registers_CrossTalk_Test", 0};
static Node      tsintNode_TB_3  = {"BASELINE_3_TSINT_TESTS",  BASELINE_3_TSINT_TB_TESTS};
static Node      tsintNode_TB_4  = {"BASELINE_4_TSINT_TESTS",  BASELINE_4_TSINT_TB_TESTS};

// Local Functions

static void dntFlows(l_bool diagEngr);
static void replaceSubflow(char* name, Node* entry, Node* table);
static void addSubflow(Node* entry, Node* table, int noEntries);
static void processFlowTable(Node tbl[]);
static void genFlow(   char* name, Node tbl[]);
static void genSubFlow(char* name, Node tbl[]);
static int  createSubFlowNodes(char* name, Node* tbl, int& x, int& y, l_bool isFlow);

static void resultNode(int no, char* name, char* entityName, int x, int y);
static l_bool inBaseline(Node& node);
static void startNode( int no, char* name, int x, int y);
static void port(int portNo, int nodeNo, int location);
static void finishNode(char* entityName);




// Generate Flow Structures and output to standard output

void GenerateFlows() {
char* p = getenv("DIAGENGR");
l_bool  diagEngr = (l_bool) (p && (!strcmp(p, "true") || (!strcmp(p, "TRUE"))));

  if (p && (!strcmp(p, "true") || !strcmp(p, "TRUE"))) diagEngrBaseline = DiagEngrBaseline;

  switch (tester.type()) {
    case DNTester :
    case Vx125    :
    case Vx250    :
    case Vx500    : dntFlows(diagEngr); break;

    default       : break;
    }
  cout.flush();
  }



static void dntFlows(l_bool diagEngr) {

  if (dcvType == Vx250_ck) {

  int   PECCT_flag = 0;

  if (strcmp(getenv("TESTER"),"VX125") == 0){
    ifstream  SysFile;
    char*     p;
    RWCString FileName;

    for ( int i = 0; i < 3; i++ ) {
      switch (i) {
        case 0: FileName = "./SystemFile"; break;                    // General Default case - for SW debugging - also non-std environment

        case 1: p = getenv( "LTXHOME" );                             // Obtain path from system variable - for Customer environment
              if (!p) p = "/opt/ltx/ltx_os"; FileName = p;           // If system variable not defined, use default path prefix
              FileName += "/testers/";                               // This is not part of variable LTXHOME
              p = getenv( "LTX_TESTER" );
              FileName += p;
              FileName += "/pwrup/SystemFile";                       // Build qualified name of file
              break;

        case 2: p = getenv( "LTXHOME" );
              if (!p) p = "/opt/ltx/ltx_os"; FileName = p;
              FileName += "/default_sims/HF_sim/pwrup/SystemFile";   // For simulation environment
              break;
      }

      SysFile.open(FileName.data(), ios::in | ios::nocreate);

      if (SysFile) break;

      SysFile.close();
      }

  // At this point we have the SystemFile open and ready for reading.

      RWCString Buf;

      while (!SysFile.eof() && Buf.readLine(SysFile)) {

         RWCTokenizer Tokenizer(Buf);
         TokenList    tokenList;
         RWCString    token;

         int   PEC_flag = 0;

         while (!(token = Tokenizer()).isNull()) tokenList.insert( token );

         if (tokenList.entries() == 11) {
            if ((tokenList[10] == "INSTALLED" || tokenList[10] == "IN_CONFIG" ) && tokenList[0] == "PEBDID") {
               if (tokenList[7] == "EVb_PECCT") PECCT_flag = 1;	
               	break;
            }
            break;
         }
      }
      SysFile.close();
    }

     if (PECCT_flag){
        replaceSubflow("CAL_Levels",    &calLevelNode_FCT,    DNT_Full_Cal);
        replaceSubflow("PECHF_Diags",   &pecDiagNode_FCT,     PECHF_DIAG);
        replaceSubflow("PECHF_Levels",  &pecLevelsNode_FCT,   PECHF_DIAG);
        replaceSubflow("PECHF_Diags",   &pecDiagNode_FCT,     PECHF_BOARD_DIAG);
        replaceSubflow("PECHF_Levels",  &pecLevelsNode_FCT,   PECHF_BOARD_DIAG);
        replaceSubflow("PECHF_QLevels", &pecQLevelsNode_FCT,  DNT_QUICK_DIAG);
        }
     else if (baseline < 5) {
        replaceSubflow("PECHF_Diags",       &pecDiagNode_pre5,  PECHF_DIAG);
        replaceSubflow("PECHF_Diags",       &pecDiagNode_pre5,  PECHF_BOARD_DIAG);
        }
     
     if (strcmp(getenv("TESTER"),"VX125") == 0){
        replaceSubflow("FARMNT_DIAG",       &farmDiagNode_FCT,  DNT_Full_Diag);
        replaceSubflow("FARMNT_BOARD_DIAG", &farmBDiagNode_FCT, DNT_Board_Diag);
        replaceSubflow("FARMNT_QDIAG",      &farmQDiagNode_FCT, DNT_QUICK_DIAG);
        }

    if (baseline >= 3) {
      if( IAmATestBay )
	addSubflow(&tsintNode_TB_3,  TSINT_BOARD_DIAG,  no_elements(TSINT_BOARD_DIAG));
      else
	addSubflow(&tsintNode_3,  TSINT_BOARD_DIAG,  no_elements(TSINT_BOARD_DIAG));
      if (strcmp(getenv("TESTER"),"VX125") == 0)
        addSubflow(&farmNtNode_3_FCT, FARMNT_BOARD_DIAG, no_elements(FARMNT_BOARD_DIAG));	
      else
        addSubflow(&farmNtNode_3, FARMNT_BOARD_DIAG, no_elements(FARMNT_BOARD_DIAG));	

      addSubflow(&tsintNode_3,  TSINT_DIAG,        no_elements(TSINT_DIAG));
      if (strcmp(getenv("TESTER"),"VX125") == 0)
        addSubflow(&farmNtNode_3_FCT, FARMNT_DIAG,       no_elements(FARMNT_DIAG));
      else
        addSubflow(&farmNtNode_3, FARMNT_DIAG,       no_elements(FARMNT_DIAG));
      }

    if (baseline >= 4) {
      if( IAmATestBay )
	addSubflow(&tsintNode_TB_4,  TSINT_BOARD_DIAG,  no_elements(TSINT_BOARD_DIAG));
      else
	addSubflow(&tsintNode_4,  TSINT_BOARD_DIAG,  no_elements(TSINT_BOARD_DIAG));
	
      addSubflow(&tsintNode_4,  TSINT_DIAG,        no_elements(TSINT_DIAG));
      }

    if (baseline >= 5) {
      if (strcmp(getenv("TESTER"),"VX125") == 0){
        addSubflow(&farmNtNode_5_FCT, FARMNT_BOARD_DIAG, no_elements(FARMNT_BOARD_DIAG));
        addSubflow(&farmNtNode_5_FCT, FARMNT_DIAG,       no_elements(FARMNT_DIAG));
      }else{
        addSubflow(&farmNtNode_5, FARMNT_BOARD_DIAG, no_elements(FARMNT_BOARD_DIAG));
        addSubflow(&farmNtNode_5, FARMNT_DIAG,       no_elements(FARMNT_DIAG));
        }
      addSubflow(&farmNtCrossTalkNode_5, FARMNT_REGISTER_TESTS, no_elements(FARMNT_REGISTER_TESTS));   // Register Crosstalk
      }
    }

  // on going development tests

  if (diagEngr && dcvType == Vx250_ck) processFlowTable(unreleasedFlows);

  switch (dcvType) {

    case Vx500_cal      :
    case Vx250_cal      : processFlowTable(calibrationFlows); break;

    case AnalogClockDiag: processFlowTable(AnalogClockDiag_Flows); break;

    case Vx500_ck       : if( foundCBIFGL ) processFlowTable(vx500Flows_GL);
                          else              processFlowTable(vx500Flows);
                          break;

    case Vx250_ck       : processFlowTable(diagFlows); break;
    }
  }


enum {Initial_X =  20,
        Delta_X = 150,
        Final_X = Initial_X + 4 * Delta_X,
      Initial_Y =  80,
        Delta_Y = -20,
      LineWidth = 150,
      NewLine_Y = LineWidth - 4 * Delta_Y,
      TopSide   = 360,
      LeftSide  = 270
      };


static void replaceSubflow(char* name, Node* entry, Node* table) {
int i;

  for (i = 0; table[i].name; i++)
                              if (!strcmp(table[i].name, name)) {table[i] = *entry; return;}

  error("Unable to find %s", name);
  }


static void addSubflow(Node* entry, Node* table, int noEntries) {
int i;

  for (i = 0; i < noEntries-1; i++) if (!table[i].name) {table[i] = *entry; return;}

  printf("Unable to add node %s to table\n", entry->name);
  }


// Generate all top level flows

static void processFlowTable(Node tbl[]) {
Node* p;

  for (p = tbl; p->name; p++) if (inBaseline(*p)) genFlow(p->name, p->node);
  }


// This function generates a top level flow.  It is essentially a subflow with two major
// exceptions:
//  1.  A Flow description is output that defines the on start subflow and some other
//      entities.
//  2.  The Result node is a bin (a subflow just creates a pass and fail ports for the
//      result).

static void genFlow(char* name, Node tbl[]) {
Node* p;
int   i;
int   X             = Initial_X;
int   Y             = Initial_Y;
char  startName[128];

  if (hashTable.in(name)) return;

  for (p = tbl; p->name; p++) if (p->node && inBaseline(*p)) genSubFlow(p->name, p->node);

  hashTable.insert(name);

  cout << "Flow_ "          << name << " {\n";                // Start Flow Description
  cout << "\tOnStart	= " << name << "_OnStart;\n";
  cout << "\tOnInitFlow = " << name << "_OnInitFlow;\n";
  cout << "\t}\n";                                            // End Flow Description

  cout << "SubFlow " << name << "_OnInitFlow { }\n";          // Null OnInitFlow Subflow

  sprintf(startName, "%s_OnStart", name);

  i = createSubFlowNodes(startName, tbl, X, Y, True);         // All but result nodes

  // Create the bins

  Y +=  20; resultNode(i,     name, "Pass", X, Y);
  Y += 105; resultNode(i + 1, name, "Fail", X, Y);

  cout << "\tStartState = 0;\n\t}\n";                         // End Subflow Description
  }


static void resultNode(int no, char* name, char* entityName, int x, int y) {

  startNode(no, name, x, y);

  cout << "\t\tPortSelect = \"" << entityName << ".ExecResult\";\n";

  finishNode(entityName);
  }


// Generate one or more subflows.
// The function is recursive if any of the tables have a non-zero node.  The implication
// of a non-zero node is that the table is the description of a subordinate flow to the
// current flow.  The subordinate flow is completely output before the current flow is
// output.

static void genSubFlow(char* name, Node tbl[]) {
Node* p;
int i;
int X = Initial_X;
int Y = Initial_Y;

  if (hashTable.in(name)) return;

  for (p = tbl; p->name; p++) if (p->node && inBaseline(*p)) genSubFlow(p->name, p->node);

  hashTable.insert(name);

  i = createSubFlowNodes(name, tbl, X, Y, False);             // all but output ports

  // Create pass and fail ports

  Y += 10;

  for (int PortNum = 0; PortNum < 2; PortNum++, i++, Y += 105) {

    startNode(i, name, X, Y);

    cout << "\t\tPortSelect = \"" << PortNum << "\";\n";
    cout << "\t\tPortNumber = "   << PortNum <<   ";\n";
    cout << "\t\t}\n";
    }

  cout << "\tStartState = 0;\n\t}\n";                         // End Subflow Description
  }


// Create all nodes in subflow
//   Prefix the nodes by a an initialization node (depends on flow/subflow and ck or cal).
//   Append to the nodes a node to determine if any entity represented by a node failed.
//   The last node also performs a summary output.  Again the last node selected is
//   dependent on the flow/subflow and ck or cal.

static int createSubFlowNodes(char* name, Node* tbl, int& x, int& y, l_bool isFlow) {
int i;
int node;

  cout << "SubFlow " << name << " {\n";

  startNode(0, name, x, y); port(0, 1, PortLocation);

  if (isFlow)
    switch (dcvType) {

      case AnalogClockDiag:
      case Vx500_ck :
      case Vx250_ck : finishNode("DiagFlowPrep"); break;

      case Vx500_cal:
      case Vx250_cal: finishNode("CalFlowPrep"); break;
      }

  else finishNode("StartSubFlow");

  x += Delta_X; y += Delta_Y;

  for (i = 0, node = 1; tbl[i].name; i++) {

    if (!inBaseline(tbl[i])) continue;

    startNode(node, name, x, y);

    port(0, node + 1, PortLocation - 13); port(1, node + 1, PortLocation + 13);

    finishNode(tbl[i].name); node++;

    x += Delta_X; y += Delta_Y;      if (x > Final_X) {x  = Initial_X; y += NewLine_Y;}
    }

  startNode(node, name, x, y);

  port(0, node + 1, PortLocation - 13); port(1, node + 2, PortLocation + 13);

  if (isFlow)
    switch (dcvType) {

      case AnalogClockDiag:
      case Vx500_ck :
      case Vx250_ck : finishNode("DiagEnd"); break;

      case Vx500_cal:
      case Vx250_cal: finishNode("CalEnd"); break;
      }

  else finishNode("EndSubFlow");

  x += Delta_X; y += Delta_Y;      if (x > Final_X) {x  = Initial_X; y += NewLine_Y;}

  return node + 1;
  }


// returns true if the current baseline value is within certain ranges:
//  Normal range is when baseline is from 0 to 998.  Then the test is progressive, i.e.
//  baseline 3 includes all descriptors with a baseline value of 0, 1, 2 and 3.  
//  The DiagEngr flag uses baseline 999 (i.e. enum DiagEngrBaseline).  The value of
//  diagEngrBaseline is set to DiagEngrBaseline based on whether DIAGENGR exists and
//  is equal to true else it is set to zero.

static l_bool inBaseline(Node& node) {
int lowerBnd = node.baselineLB;
int upperBnd = node.baselineUB;

  if (lowerBnd && !upperBnd) {upperBnd = DiagEngrBaseline;}

  if ( !lowerBnd || (lowerBnd <= baseline && baseline <= upperBnd) ||
                                                               lowerBnd == diagEngrBaseline)
     return True;
  else
     return False;
}


static void startNode(int no, char* name, int x, int y) {
int location = x <= Initial_X ? TopSide : LeftSide;

  cout << "\tNode[" << no << "] = FlowNode_ " << name << "_" << no << "_ {\n";

  cout << "\t\tXCoord = (" << x << "," << y   <<  ");\n";

  cout << "\t\tUIFInfo = "  << location <<   ";\n";
  cout << "\t\tTestId = \"" << no       << "\";\n";
  }


static void port(int portNo, int nodeNo, int location) {
  cout << "\t\tPort["  << portNo   << "] {";
  cout << "To = "      << nodeNo   <<   "; ";
  cout << "UIFPort = " << location <<   ";}\n";
  }


static void finishNode(char* entityName) {
  cout << "\t\tExec = " << entityName << ";\n";
  cout << "\t\t}\n";
  }



// Hash table logic used to prevent a subflow from being output twice

HashTable::HashTable() {
int i;

  for (i = 0; i < no_elements(tbl); i++) tbl[i] = 0;
  }


void HashTable::insert(char* name) {
int       i;
char*     p;
HashNode* node;

  if (!name) return;

  i = hash(name); p = new char[strlen(name) + 1]; if (!p) return;

  strcpy(p, name); node = new HashNode;           if (!node) return;

  node->link = tbl[i]; node->name = p; tbl[i] = node;
  }


l_bool HashTable::in(char* name) {
int       i;
HashNode* p;

  if (!name) return False;

  i = hash(name);

  for (p = tbl[i]; p; p = p->link) if (!strcmp(name, p->name)) return True;

  return False;
  }


int HashTable::hash(char* name) {
int h = 0;
int overflow;

  while (*name)
            {h = (h << 3) + *name++; overflow = h >> 24; h &= 0x00ffffff; h = h + overflow;}

  return h % no_elements(tbl);
  }
