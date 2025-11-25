//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      XSTestFailLogLIB.cpp
// Created:     March 3, 2011
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <TestProg.hxx>
#include <PatSetup.hxx>
#include <primitives.h>
                                                                                                   
#include <evIterator.hxx>
#include <FX1_stage_dependencies.h>
#include <register_names.h>
#include <utility_macros.h>
#include <reg_arrays.h>
#include <rtts_stubs.h>
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>

using namespace std;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static bool CaptureFailDebugPrint          = false;
static bool CaptureFailDebugBreakPoint     = false;
static bool CaptureFailRunGenericSimple    = false;

static bool CaptureAllDebugPrint           = false;
static bool CaptureAllDebugBreakPoint      = false;

static bool OtherDebugPrint                = false;
static bool OtherDebugBreakPoint           = false;
static bool OtherDelayAfterTest            = false;

// ---------------------------------------------------------------------------

static int
htoi (const char* s)
{
    int i;
    std::istringstream (s) >> std::hex >> i;

    return (i);
} // htoi ()

// ---------------------------------------------------------------------------

#include <time.h>

void
msecDelay (int msecs) 
{
    struct timespec ndelay;
    ndelay.tv_sec = msecs / 1000;
    ndelay.tv_nsec = (msecs % 1000) * 1000 * 1000;
    nanosleep (&ndelay, NULL);
} // msecDelay ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char *HUT_DEBUG_STRING = getenv ("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        int hut_debug_code = htoi (HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
        // BIT_0 - BIT_3 for other debug
        if (hut_debug_code & 0x0001) {
            OtherDebugPrint = true;
        }
        if (hut_debug_code & 0x0002) {
            OtherDebugBreakPoint = true;
        }
        if (hut_debug_code & 0x0004) {
            OtherDelayAfterTest = true;
        }
        if (hut_debug_code & 0x0008) {
            // No-action
        }
        // BIT_4 - BIT_7 for CaptureFail debug
        if (hut_debug_code & 0x0010) {
            CaptureFailDebugPrint = true;
        }
        if (hut_debug_code & 0x0020) {
            CaptureFailDebugBreakPoint = true;
        }
        if (hut_debug_code & 0x0040) {
            CaptureFailRunGenericSimple = true;
            // No-action
        }
        if (hut_debug_code & 0x0080) {
            // No-action
        }
        // BIT_8 - BIT_11 for CaptureAll debug
        if (hut_debug_code & 0x0100) {
            CaptureAllDebugPrint = true;
        }
        if (hut_debug_code & 0x0200) {
            CaptureAllDebugBreakPoint = true;
        }
        if (hut_debug_code & 0x0400) {
            // No-action
        }
        if (hut_debug_code & 0x0800) {
            // No-action
        }
        if (hut_debug_code & 0x4000) {
            // No-action
        }
        if (hut_debug_code & 0x8000) {
            // No-action
        }
    } // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#if defined(Unison_VLSI) // restore once VLSI is again supported by Unison

// ////////////////////////////////////////////////////////////////////////////////
// //
// // Note that there are control sections can be turned on by uncomment the
// // define EXTREMTEST  or Test4Error and remake
// // #define EXTREMTEST   1
// //   for test/check variation with independent site 
// // #define Test4Error            
// //   do Error handling test, various error messages will be displayed in ErrorTool
// //
// // #define MyDebug            
// //   do EV_BreakPoint, which will be easier for debugging with hwardware debugger 
// //
// ////////////////////////////////////////////////////////////////////////////////

// // Aids for hardware verification
// // display the vectors for modification
// void CoutVectorData(const StringML &data)     // REMOVE ME
// {
//     for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); siteItr++)
//     {
//         int arraySize = data[*siteItr].GetSize();
//         cout << " Site = " << *siteItr << ", size is " << arraySize << ":" << endl;
//         for (int arrayI = 0; arrayI < arraySize; arrayI++) 
//         {
//             cout << " :" << (const char *) data[*siteItr][arrayI]<< ":";

//         }
//         cout << endl;
//     }
//     return;
// }

// // #endif // ifdef EXTREMTEST
// // #undef EXTREMTEST
// #define TOKENS                  " |'`\n\r\t,;"
                                                                                                     
// static boolean RemoveWhiteSpace (StringSRef AliasData)
// {
//     char *tok;
//     int32 len = AliasData.Length();
//     if (len<1)  return FALSE;
//     char *AliasString = new char[len+1];
//     char *NewAliasString = new char[len+1];
//     memset(NewAliasString, '\0', (len+1)); 
//     strcpy(AliasString, AliasData);
//     tok = strtok(AliasString,TOKENS);
//     while (tok != NULL) {
//        strcat(NewAliasString, tok);
//        tok = strtok(NULL, TOKENS);
//     }
//     AliasData.Replace(0, strlen(NewAliasString), NewAliasString);
//     AliasData.Erase(strlen(NewAliasString),  len-strlen(NewAliasString));
    
//     delete[] AliasString;
//     delete[] NewAliasString;
//     return TRUE;
// }
                                                                                                     


// // Transfer vector from oneString to multi site vector data:
// //     if PinLen is not zero, it will arrange first site's string splitted into
// //     PinLen length long up to (oneString[Site_1].Length()/PinLen) + 1 vectors
// //     if alterPos is specified, not zero, it will alter vectors with walking
// //     "xx" starting at alterPos.

// void AssignVectors(StringML &data, const StringM &vString, const int PinLen = 0, const int alterPos = -1);
// void AssignVectors(StringML &data, const StringM &vString, const int PinLen, const int alterPos)
// {

//     int siteInc = 0;
//     StringM oneString = vString;
//     for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
//     {
//         RemoveWhiteSpace(oneString[*si1]);

// // #define MyDebug
// #ifdef MyDebug
//         cout << "oneString[*si1].Length() = " << oneString[*si1].Length() 
//              << " vectorsize is " << (oneString[*si1].Length() % PinLen) << endl;
// #endif // ifdef MyDebug
// #undef MyDebug
//         int vectorSize = (PinLen == 0)? (int)(oneString.Length()[*si1]) : PinLen;  
//                                                      // use string size if PinLen unknown
//         int arraySize = (oneString[*si1].Length()/ vectorSize)
//                         + ((oneString[*si1].Length() % vectorSize)? 1 : 0);
//                                                // oneString[*si1].Length() is vectors + 1 (zero terminator)
//         data[*si1].Erase();
//         data[*si1].Resize(arraySize, oneString[*si1]);
//         int pos = alterPos + siteInc;
//         for (int arrayI = 0; arrayI < arraySize; arrayI++) 
//         {
//             data[*si1][arrayI] = oneString[*si1].Substring(arrayI * vectorSize, vectorSize);
// // #define MyDebug
// #ifdef MyDebug
//             cout << "data[*si1][" << arrayI << "] = " 
//                  << (const char *) data[*si1][arrayI] 
//                  << ", oneString[*si1].Substring(arrayI * vectorSize, vectorSize) = "
//                  <<  oneString[*si1].Substring(arrayI * vectorSize, vectorSize) << endl;
// #endif // ifdef MyDebug
// #undef MyDebug

//             if (alterPos != -1)
//             {
//                 if ((pos+2) > vectorSize)
//                     pos = 0;               // start from the first column again
//                 data[*si1][arrayI]. Replace(pos, 2, "Ff"); 
// // #define MyDebug
// #ifdef MyDebug
//                 cout << "alter pos(" << pos  << ") " << pos <<  " to pos +1 data[*si1]["
//                      << arrayI << "] = "   <<  (const char *)data[*si1][arrayI] << endl;
// #endif // ifdef MyDebug
// #undef MyDebug
//                 pos +=2;
                
//             }
//         }
//         siteInc++;
//     }
//     return;
// }

// int NumValsExpected(const PinML &pins)
// {
//     int nsites = 0;
//     for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); siteIter++)
//     nsites++;
//     return nsites * pins.GetNumPins();
// }

// // Aids for hardware verification
// // Unit Tests for Modify Vectors service
// // Test Program: XSTest_WPatFails.una
// // Overlay utso: XSTestFailLog.utso
// // Pattern files: SampleCPM.evo  SampleDPM.evo  SampleMix.evo
// // Unit Tests for Misc interfaces
// // Test Program: XSTest_WPatFails.una
// // Overlay utso: XSTestFailLog.utso
// // VLSI Pattern files: SampleCPM.evo  SampleDPM.evo  SampleMix.evo
// //                     SimpleScan.evo SampleFails.evo(planted fails)
// //
// // MSDI Pattern files: funct_msdi_o_e.evo, functional_msdi.evo
// //                    
// // Until HUT can support PreSetup(to compile pattern files with test program)
// // use command "epc -v -f -t FX1 -c XSTest_WPatFails.una"
// // Also it is optional to use shmem to verify cache data setting
// // shmem +C3x object SamplePatSeq -v
// // shmem +C3x ltsa
// //   Note that in the PatSetupCache dump section Site = 4 is 0x4(binary 100, bit3) Site3
// //

// // after overlay loaded, set flow_supports 31 bit to simulate up to 16K DPM
// // vector memory so that we can use hardware debugger tool to 
// // read from simulation to verify DIGITAL>ModifyVectors()
// //
// // shmem +C3x bits flow_support 80000000 
// // 

// // VLSI mode PatSeq and TimeSet info used for tests:
// // SamplePatSeq: Fill up more info
// //           

// //*******************************************************************************************************

// // MSDI data, setup by Test FX1PreSetup
// EVO_PatSetup *PatSetupPtr;
// EVO_PatSetup *E_O_PatSetupPtr;
// PinML AD_bus;
// PinML AD_odd;
// PinML AD_even;
// PinML AD0;
// PinML AD1;
// PinML AD14;
// PinML AD15;
// PinML All_bids;                        
// PinML Async;
// int N_AD_bus;
// int N_AD_odd;
// int N_AD_even;
// int N_AD0, N_AD14, N_AD15;
// int N_AD1;
// int N_SITES;
// // TimeSet name
// StringS testname("TSet1");
// StringS testname_Mix("TSet_Mix");
// StringS testname_SBC("TSet_SBC");
// StringS testname_O_E("TSet_O_E");

// // These are defined in test program XSTest_WPatFails.una
// // Pattern Name for MSDI
// const char *Pat_functional_msdi = "functional_msdi";
// const char *Pat_funct_msdi_o_e = "funct_msdi_o_e";

// // Thread Name
// const char * Thrd_CPMTHO = "CPMTH0";
// const char * Thrd_CPMOnly = "CPMOnly";
// const char * Thrd_CPMScan = "CPMScan";
// const char * Thrd_FailsTH0 = "FailsTH0";
// const char * Thrd_SLOGsTH0 = "SLOGsTH0";

// // VLSI data, 
// EVO_PSeq *PSeqPtr;
// EVO_PSeq *PSeqPtr_1;
// PinML All_Pins;
// int N_All_Pins;

// static BaseSymbol *PatSetups[512];
// static int NumPatSetups = 0;
// static bool PatSetupsDirty = true;

// static bool RegisterPatternSetup(const char *PatSetName)
// {
//     EVO_PSeq *seq = (EVO_PSeq *)TR_FindSymbol(PatSetName, EV_PAT_SEQ);
//     if (seq != NULL) {
//      for (int ii = 0; ii < NumPatSetups; ii++)
//          if (PatSetups[ii] == seq)
//              return true;
//      PatSetups[NumPatSetups++] = seq;
//      PatSetupsDirty = true;
//      return true;
//     }
//     return false;
// }

// void ReadyPatternSetups()
// {
//     if (PatSetupsDirty) {
//      int ii = 0;
//      for (ii = 0; ii < NumPatSetups; ii++)
//          if (PatSetups[ii] -> GetType() == EV_PAT_SEQ)
//              ((EVO_PSeq *)PatSetups[ii]) -> ClearPatterns();
//      for (ii = 0; ii < NumPatSetups; ii++)
//          if (PatSetups[ii] -> GetType() == EV_PAT_SEQ)
//              ((EVO_PSeq *)PatSetups[ii]) -> EvaluatePatterns();
//      for (ii = 0; ii < NumPatSetups; ii++)
//          if (PatSetups[ii] -> GetType() == EV_PAT_SEQ)
//              ((EVO_PSeq *)PatSetups[ii]) -> AllocatePatterns();
//      for (ii = 0; ii < NumPatSetups; ii++)
//          if (PatSetups[ii] -> GetType() == EV_PAT_SEQ)
//              ((EVO_PSeq *)PatSetups[ii]) -> EvaluatePatternExecs();
//      PatSetupsDirty = false;
//     }
// }

// // 
// // SetupEntryObject
// // Utility to help set proper object setting
// //
// // Need rework
// //
// bool SetupEntryObject(const char *Name)
// {
//     BaseSymbol *symb = TR_FindSymbol(Name);
//     bool ret = false;
//     if (symb != NULL) {
//      switch(symb -> GetType()) {
//          case EV_PAT_SETUP: {
//              EVO_PatSetup *setup = (EVO_PatSetup *)symb;
//              ev_RunTime. SetLastPatSetup(setup, true);
//              boolean stat = symb -> Execute();
//              int cid = ev_RunTime.GetLastSpecCxt ();
//              setup -> LoadTiming();
//                 ev_RunTime.RegisterPatSetup(setup);
//              ret = true;
//          }
//          break;
//          case EV_THREAD: {
// //           EVO_PSeq *seq = ev_RunTime.GetPSeq(0);
//          }
//          break;
//          case EV_SPEC:
//          break;
//          case EV_MASK:
//              ((EVO_Mask *)symb) -> Setup();
//              ret = true;
//             break;
//             case EV_LEVELS:
//                 symb -> Execute();
//              ret = true;
//             break;
//          case EV_FLOWNODE:
//              ev_RunTime.RegisterFlowNode((EVO_FlowNode *)symb);
//              ((EVO_FlowNode *)symb) -> ExecSpec();
//              ret = true;
//          break;
//      }
//     }
//     if (ret == false)
//      cout << "Failed to exec object " << Name << endl;
//     return ret;
// }


// // PreSetup
// // Use to test for presetup, which verify the .una file loaded
// // with expected and required objects are processed / loaded / set
// // as required 
// // If this is failed, the reset of tests failures are not 
// // alway fails, it may due to improper program loading
// //
// TEST(XSPreSetup)
// {
//     // *******************************************************
//     // Set up PatSetup, TimeSet and Pins for testing
//     // To make unit test into Run time stage
//     PatSetupPtr = (EVO_PatSetup *) TR_FindSymbol("MSDI_1", EV_PAT_SETUP);
//     if ( PatSetupPtr == NULL )
//     {
//         CHECK(false);          // failed no more testing
//         return;
//     }

//     E_O_PatSetupPtr = (EVO_PatSetup *) TR_FindSymbol("MSDI_OddEven", EV_PAT_SETUP);
//     if ( E_O_PatSetupPtr == NULL )
//     {
//         CHECK(false);          // failed no more testing
//         return;
//     }

//     PSeqPtr = (EVO_PSeq *) TR_FindSymbol("SamplePatSeq", EV_PAT_SEQ);
//     if ( PSeqPtr == NULL )
//     {
//         CHECK(false);          // failed no more testing
//         return;
//     }
//     else
//         RegisterPatternSetup("SamplePatSeq");

//     AD_bus = "AD_bus";
//     CHECK(AD_bus.Valid());
//     N_AD_bus = NumValsExpected(AD_bus);
//     CHECK(N_AD_bus = 48);

//     All_Pins = "All_Pins";
//     CHECK(All_Pins.Valid());
//     N_All_Pins = NumValsExpected(All_Pins);
//     CHECK(N_All_Pins = 48);

//     AD_even = "AD_even";
//     CHECK(AD_even.Valid());
//     N_AD_even= NumValsExpected(AD_even);
//     CHECK(N_AD_even = 24);
//     AD_odd = "AD_odd";
//     CHECK(AD_odd.Valid());
//     N_AD_odd= NumValsExpected(AD_odd);
//     CHECK(N_AD_odd = 24);
//     All_bids  = "All_bids";                        
//     CHECK(All_bids.Valid());
//     Async = "Async";
//     CHECK(Async.Valid());

//     // single pin
//     AD0 = "AD0";
//     CHECK(AD0.Valid());
//     N_AD0= NumValsExpected(AD0);
//     AD1 = "AD1";
//     CHECK(AD1.Valid());
//     N_AD1= NumValsExpected(AD1);
//     AD15 = "AD15";
//     CHECK(AD15.Valid());
//     N_AD15= NumValsExpected(AD15);
//     AD14 = "AD14";
//     CHECK(AD14.Valid());
//     N_AD14= NumValsExpected(AD14);
//     N_SITES = 0;
//     for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); siteIter++)
//         N_SITES++;

//     // Check for basic bare minimum setting 
//     CHECK(SetupEntryObject("DiagFlow_OnStart_0_1_0"));
//     CHECK(SetupEntryObject("Mask1"));
//     CHECK(SetupEntryObject("diag_levels"));
// }
 
// //
// // A way to set up PatterSetup object for VLSI test
// // char *PatSetName name of pattern sequence
// // char *PatName name of thread or pattern used with PatSetup 
// // specified as PatSetName
// //
// // This will register Seq and set active thread accordingly
// bool SetupPatternSetupForTest(const char *PatSetName, const char *PatName)
// {
//     EVO_PSeq *seq = (EVO_PSeq *)TR_FindSymbol(PatSetName, EV_PAT_SEQ);
//     if (seq != NULL)
//     {
//         EVO_Thread *t2 = (EVO_Thread *)TR_FindSymbol(PatName, EV_THREAD);
//         if (t2 != NULL)
//             seq -> SetThreadActive(*t2);
//         ev_RunTime.RegisterPSeq(seq);
//     }
//     else
//     {
//         // There is no pattern sequence, try MSDI's PatSetup
//         EVO_PatSetup *patset =  (EVO_PatSetup *) TR_FindSymbol(PatSetName, EV_PAT_SETUP);
//         if ( patset != NULL )
//         {
//             ev_RunTime. SetLastPatSetup(patset, true);
//             PatSetupPtr-> ExecPrep();
//             int cid = ev_RunTime.GetLastSpecCxt ();
//             patset-> LoadTiming();
//             int patternRowIndex = patset->GetPatternListRowIndex(PatName);
//             if (patternRowIndex != -1)
//             {
//                 patset->SetPatRowActive(patternRowIndex);  
//                 ev_RunTime.RegisterPatSetup(patset);
//             }
//             else return false;
//         }
//     }
                                                                                   
//     return true;
// }

// const char *OutHex(unsigned int value)
// {

//     static char outString[100];

//     memset(outString, '\0', 100);  
//     sprintf(outString, "0X%x", value);

//     return outString;
// }

// //
// //
// // fill up simulation data 
// // if checkFailCycles == false then there would be checking with FailCycles,
// // e.g. for CaptureAllCycles calls, FailCycles is not applicable
// //
// bool FillCycleData  (const PinML &Pins,
//                      const UnsignedS &ExpectedCycles,
//                      DigitalPackedFailsStruct &PackDataByPin,
//                      DigitalPackModeS PackMode,
//                      bool  CheckFailCycles = true)
// {
// #ifdef MyDebug
// EV_BreakPoint("Only See this if in Simulation! DATA ARE NOT FROM HARDWARE, failed in DataWordSize!!!!!");
// #endif // ifdef MyDebug
//    bool retStatus = true;  

//    if (PackMode == DIGITAL_PACK_BY_CYCLE)
//        PackDataByPin.Data.Resize(ExpectedCycles);

//    if (CheckFailCycles == true)
//        PackDataByPin.FailCycles.Resize(ExpectedCycles);

//    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); siteIter++)
//    {
//         // Verify the cycle count values
//         PackDataByPin.CycleCount[*siteIter] =  ExpectedCycles;
//         // Verify the DataWordSize
//         // Check Cycle Data
//         int numData = PackDataByPin.Data[*siteIter].GetSize();
//         for (int dLoop = 0; (dLoop < numData); dLoop++)
//         {
//             if (PackMode == DIGITAL_PACK_BY_PINS)
//                 PackDataByPin.Data[*siteIter][dLoop] = 0xF8000000;
//             else
//                 PackDataByPin.Data[*siteIter][dLoop] = 0xFF000000;
//         }
//         if (CheckFailCycles == true)
//         {
//             for (int fLoop = 0; (fLoop < ExpectedCycles); fLoop++)
//             {
//                 PackDataByPin.FailCycles[*siteIter][fLoop] = 5+ fLoop * 5;
//             }
//         }

//     }
//     return retStatus;   
// }

// void DumpPackData( DigitalPackedFailsStruct &packData )
// {
//     for (SiteIter siteIter = ActiveSites.Begin();
//          (!siteIter.End()); siteIter++)
//     {
//         cout << "XSFailLog site " << *siteIter << " DatawordSize : " << packData.DataWordSize[*siteIter]
//              << " CycleCount : " <<  packData.CycleCount[*siteIter] << endl;
//         for (int idata = 0; idata <  packData.Data[*siteIter].GetSize(); idata++)
//         {
//             char hexMsg[20];
//             if ( (idata % 4) == 0)
//                 cout << endl << "Data[" << idata << "] : ";
//             sprintf(hexMsg, "      0x%x ", packData.Data[*siteIter][idata]);
//             cout << hexMsg;
//         }
//         cout << endl;
//         for (int fdata = 0; fdata <  packData.FailCycles[*siteIter].GetSize(); fdata++)
//         {
//             char hexFail[20];
//             if ( (fdata % 4) == 0)
//                 cout << endl << "FailCycles[" << fdata << "] : ";
//             sprintf(hexFail, "%d ", packData.FailCycles[*siteIter][fdata]);
//             cout << hexFail;
//         }
//         cout << endl;
//     }

// }
                   
// //
// // Check against pack by pin and pack by cycle should have same cycle count
// // if checkFailCycles == false then there would be checking with FailCycles,
// // e.g. for CaptureAllCycles calls, FailCycles is not applicable
// //
// bool CheckCyclesData(const PinML &Pins,
//                      const UnsignedS &ExpectedCycles,
//                      const UnsignedS &StartCycle,
//                      const UnsignedS &MaxFailCycles,
//                      const DigitalPackedFailsStruct &PackDataByPin,
//                      const DigitalPackedFailsStruct &PackDataByCycle,
//                      bool  CheckFailCycles = true)
// {
//    bool retStatus = true;  
//    cout << "CheckCyclesData: Pins " << Pins.GetName()
//         << " StartCycle " << StartCycle << " MaxFailCycles " << MaxFailCycles << endl;
//    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); siteIter++)
//    {
//         // Verify the cycle count values
//         cout << "CheckCyclesData: ExpectedCycles " << ExpectedCycles << endl;
//         if (( PackDataByPin.CycleCount[*siteIter] !=  ExpectedCycles)
//           ||(PackDataByCycle.CycleCount[*siteIter] !=  ExpectedCycles))
//         { // same for all sites
//             cout << "FAILED !!!! : PackDataByPin[" << *siteIter << "]->CycleCount " << PackDataByPin.CycleCount[*siteIter]
//                  << endl << "         PackDataByCycle[" << *siteIter << "]->CycleCount " << PackDataByCycle.CycleCount[*siteIter]
//                  << " Expected as " << ExpectedCycles << endl;
//             retStatus = false;
//         }
//         else
//         {
//            cout << "PASSED : PackDataByPin[" << *siteIter << "]->CycleCount " << PackDataByPin.CycleCount[*siteIter]
//                 << " matched " << endl;
//         }

//         // Verify the DataWordSize
//         int numPinsExpected = (NumValsExpected(Pins) / N_SITES);
//         int expectedPinsSize = (PackDataByCycle.Data[*siteIter].GetSize()+ 31) / 32;    
//         int expectedCycleSize = (numPinsExpected + 31) / 32;
//         if ((PackDataByPin.DataWordSize[*siteIter] !=  expectedPinsSize)
//           ||(PackDataByCycle.DataWordSize[*siteIter] !=  expectedCycleSize))
//         { // same for all sites
//             cout << "FAILED !!!! : PackDataByPin["<< *siteIter << "]->DataWordSize " << PackDataByPin.DataWordSize[*siteIter]
//                  << " Expected as " << expectedPinsSize 
//                  << " GetSize " << PackDataByCycle.Data[*siteIter].GetSize()
//                  << endl << "         PackDataByCycle[" << *siteIter << "]->DataWordSize " << PackDataByCycle.DataWordSize[*siteIter]
//                  << " Expected as " << expectedCycleSize << endl;
//             retStatus = false;
//         }
//         else
//         {
//             cout << "PASSED : PackDataByPin[" << *siteIter << "]->DataWordSize " << PackDataByPin.DataWordSize[*siteIter]
//                  << endl << "         PackDataByCycle[" << *siteIter << "]->DataWordSize " << PackDataByCycle.DataWordSize[*siteIter]
//                 << " matched " << endl;
//         }

//         // Check Cycle Data
//         if ( PackDataByPin.CycleCount[*siteIter] == PackDataByCycle.CycleCount[*siteIter] )
//         {
//             cout << "PASSED : PackDataByPin[" << *siteIter << "]->CycleCount " << PackDataByPin.CycleCount[*siteIter]
//                  << endl << "         PackDataByCycle[" << *siteIter << "]->CycleCount " << PackDataByCycle.CycleCount[*siteIter]
//                 << " matched " << endl;

//         }
//         else
//         {
//             cout << "FAILED : PackDataByPin[" << *siteIter << "]->CycleCount " << PackDataByPin.CycleCount[*siteIter]
//                  << endl << "         PackDataByCycle[" << *siteIter << "]->CycleCount " << PackDataByCycle.CycleCount[*siteIter]
//                 << " unmatched " << endl;
//             retStatus = false;
//         }

       
//         if ( (PackDataByPin.DataWordSize[*siteIter] * numPinsExpected)
//           == (PackDataByPin.Data[*siteIter].GetSize()) )
       
//         {   // Check actual contents are matched
//             int numData = PackDataByPin.Data[*siteIter].GetSize();
//             int numCycles = PackDataByPin.CycleCount[*siteIter];
//             for (int dLoop = 0, bitShift = 0, cycleLoop = 0, pinLoop = 0; 
//                      (dLoop < numData) && (cycleLoop < numCycles); )
//             {
//                 int adjustOffset = ((bitShift+31) / 32);

//                 // for PackDataByPin, dLoop is pin index of Pins
//                 int pinOffset = pinLoop * PackDataByPin.DataWordSize[*siteIter] +adjustOffset;
//                 unsigned cycleData = PackDataByPin.Data[*siteIter][pinOffset];
//                 unsigned cycleStatus = cycleData & (0x80000000 >> (bitShift % 32));
// #ifdef MYDBG
//                 cout << "Pin " << Pins[pinLoop].GetName()
//                      << " cycleData = " << OutHex(cycleData);
//                 cout << " cycleData bit at " << bitShift << " cycleStatus " 
//                      << OutHex(cycleStatus) << endl;
// #endif // MYDBG
//                 bitShift++;
//                 if (bitShift == numCycles)
//                 {
//                     bitShift = 0;            // restart from a new one
//                     pinLoop++;               // done with one pin, next pin please
//                 }
//                 if ((bitShift % 32) == 0)
//                     dLoop++;                 // move to next Data element PackDataByPin's Data
//                                              // can only have 32 cycles per UnsignedS
//             }   // for 
//         }
//         else
//         {
//             cout << "FAILED : PackDataByPin["<< *siteIter << "]->Data " << PackDataByPin.Data[*siteIter].GetSize() << " first one = " << OutHex(PackDataByPin.Data[*siteIter][0]) << endl;
//             cout << "         PackDataByCycle["<< *siteIter << "]->Data " << PackDataByCycle.Data[*siteIter].GetSize() << " first one = " << OutHex(PackDataByCycle.Data[*siteIter][0])
//                  << " unmatched" << endl;
//             retStatus = false;
//         }

//         // Check Fail Cycle if applicable
//         if (CheckFailCycles == true)
//         {   // Check FailCycles if request for check
//             if (PackDataByPin.FailCycles[*siteIter].GetSize() 
//              != PackDataByCycle.FailCycles[*siteIter].GetSize())
//             {
//                  cout << "PackDataByPin[" << *siteIter << "]->FailCycles is " << PackDataByPin.FailCycles[*siteIter].GetSize()
//                       << " Expected as " << PackDataByPin.CycleCount[*siteIter] << endl;
//                  cout << "PackDataByCycle[" << *siteIter << "]->FailCycles is " << PackDataByCycle.FailCycles[*siteIter].GetSize()
//                       << " Expected as " << PackDataByCycle.CycleCount[*siteIter] << endl;
       
//                  retStatus = false;
//             }
//             else
//             {
//                 int count = PackDataByPin.CycleCount[*siteIter];
//                 for ( int loop = 0; loop < count; loop++)
//                 {
//                     if (PackDataByPin.FailCycles[*siteIter][loop] != 
//                           PackDataByCycle.FailCycles[*siteIter][loop])
//                     {
//                         cout << "FAILED : PackDataByPin[" << *siteIter << "]->FailCycles[" << loop
//                              << "] = " << PackDataByPin.FailCycles[*siteIter][loop] << endl;
//                         cout << "FAILED : PackDataByCycle[" << *siteIter << "]->FailCycles[" << loop
//                              << "] = " << PackDataByCycle.FailCycles[*siteIter][loop] << endl;
//                         retStatus = false;

//                     }
//                 }   // for
//             }
//         }
//     }   // for (SiteIter siteIter 

//     return retStatus;
// }

// // ***************************************************************************** *************************
// TEST(XSTestFailLogs_VLSI)
// {
//     // *******************************************************
//     // Set up PatSetup, TimeSet and Pins for testing
//     // To make unit test into Run time stage
//     if ( PSeqPtr == NULL )
//     {
//         CHECK(false);          // failed no more testing
//         return;
//     }

//     // Thread MixTH0 has three patterns: SampleFails.evo, SampleDPM.evo and SampleMix.evo
//     bool setupOK = SetupPatternSetupForTest("SamplePatSeq_1", Thrd_FailsTH0);

//     CHECK(setupOK);
//     PatternSetup PSetup = RunTime.GetActivePatternSetup();

//     if ((setupOK) && (PSetup != UTL_VOID))
//     {
//         CHECK(PSetup.Valid());
//         CHECK(PSetup.GetNumberOfPatternBurst() == 2);     // FailsTh0 & SLOGsTh0
//         CHECK(PSetup.GetActivePatternBurstIndex() == 0);

//         // set break point if "break on"
// #ifdef MyDebug
// EV_BreakPoint("In XSTestFailLogs_VLSI : Before Capture fails");
// #endif // ifdef MyDebug

//         // 
//         PatternBurst MyBurst =  Thrd_FailsTH0;
//         if ( MyBurst != UTL_VOID)
//         {
//             EVO_Thread *threadPtr = pseq -> GetThread (PSetup.GetPatternBurstIndex(MyBurst));
//             if ( threadPtr != NULL )
//                 threadPtr->ForceReload();           // force reload from disk 
           
//             UnsignedS MaxExecs(1), StartCycle(1), MaxFailCycles(20);
//             DigitalPackModeS PackMode_ByPins(DIGITAL_PACK_BY_PINS);
//             DigitalPackModeS PackMode_ByCycle(DIGITAL_PACK_BY_CYCLE);

//          DigitalPackedFailsStruct PackData = DIGITAL.CaptureFailCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);


//             cout << "In XSTestFailLogs_VLSI : Check for AD_even Fails" << endl;
//             UnsignedS expectedFailed(20);             // Readjusted
//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_even, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             DigitalPackedFailsStruct PackDataCycle= DIGITAL.CaptureFailCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_even, expectedFailed, PackDataCycle, PackMode_ByCycle, true);  // REMOVE ME
//             DumpPackData(PackDataCycle);

//             bool checkStatus = CheckCyclesData(AD_even, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle);
//             CHECK(checkStatus);

//             cout << "In XSTestFailLogs_VLSI : Check for All_even Fails StartCycle "
//                  << StartCycle <<  " MaxFailCycles " << MaxFailCycles << endl;
// #ifdef MyDebug
// EV_BreakPoint("In XSTestFailLogs_VLSI : Check for AD_even Fails StartCycle 1, MaxFailCycles 20");
// #endif // ifdef MyDebug
//             // Tried with more pins
//             expectedFailed = 40;            // Readjusted
//             MaxFailCycles = expectedFailed;
//             PackData = DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             PackDataCycle= DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackDataCycle, PackMode_ByCycle, true);  // REMOVE ME
//             DumpPackData(PackDataCycle);
//             checkStatus = CheckCyclesData(AD_bus, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle);
//             CHECK(checkStatus);
//             cout << "In XSTestFailLogs_VLSI : Check for All_bus Fails StartCycle "
//                  << StartCycle <<  " MaxFailCycles " << MaxFailCycles << endl;
// #ifdef MyDebug
// EV_BreakPoint("In XSTestFailLogs_VLSI : Check for All_bus Fails StartCycle 1, MaxFailCycles 40");
// #endif // ifdef MyDebug

//             // Another one again
//             expectedFailed = 93;            // Readjusted
//             MaxFailCycles = 200;
//             PackData= DIGITAL.CaptureFailCycles (All_Pins, Thrd_FailsTH0,
//                                                  MaxExecs, PackMode_ByPins,
//                                                  StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (All_Pins, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             PackDataCycle= DIGITAL.CaptureFailCycles (All_Pins, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (All_Pins, expectedFailed, PackDataCycle, PackMode_ByCycle, true);  // REMOVE ME
//             DumpPackData(PackDataCycle);

//             checkStatus = CheckCyclesData(All_Pins, expectedFailed,  StartCycle, MaxFailCycles,
//                                           PackData, PackDataCycle);
//             cout << "In XSTestFailLogs_VLSI : Check for All_Pins Fails StartCycle "
//                  << StartCycle <<  " MaxFailCycles " << MaxFailCycles << endl;
//             CHECK(checkStatus);
// #ifdef MyDebug
// EV_BreakPoint("In XSTestFailLogs_VLSI : Check for All_Pins Fails StartCycle 1, MaxFailCycles 32");
// #endif // ifdef MyDebug

// // #define Test4Error            // uncomment this to do Error handling test
// #ifdef Test4Error
// #ifdef MyDebug
// EV_BreakPoint("Verify CaptureFailCycles with Error Tools, Check Error Tools now");
// #endif // ifdef MyDebug
//             cout << "Error Handling Checks should see ErrorTool Dispaly error messages" << endl;

//             // Error with improper scope
//             Pattern MyPat = Pat_functional_msdi;
//             // Test for improper scope
//             if (MyPat != UTL_VOID)
//             {
//                 cout << "CaptureFailCycles Error 1" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureFailCycles(AD_even, Pat_functional_msdi,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//                 cout << "CaptureFailCycles Error 2" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureFailCycles(AD_even, Pat_functional_msdi,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//                 cout << "CaptureFailCycles Error 3" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureFailCycles(AD_even, Pat_functional_msdi,
//                                                    "SampleDPM.SampleDPM_label1",
//                                                      MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);

//                 cout << "CaptureFailCycles Error 4" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureFailCycles(AD_even, Pat_functional_msdi,
//                                                      "SampleDPM.SampleDPM_label1",
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             }
//             else
//                 CHECK(MyPat != UTL_VOID);



// #endif //  Test4Error
// #undef Test4Error
//         }
//         else 
//             CHECK(MyBurst != UTL_VOID);

//     }
//     else 
//         CHECK (PSetup != UTL_VOID);

//     ev_RunTime.Zap ();        // Required so that next Test can run without any impacts from this
//     cout << "- END OF XSTestFailLogs_VLSI " << endl;
// }

// // ***************************************************************************** *************************
// TEST(XSTestFailLogs_Modify_Vectors_VLSI)
// {
//     // *******************************************************
//     // Set up PatSetup, TimeSet and Pins for testing
//     // To make unit test into Run time stage
//     if ( PSeqPtr == NULL )
//     {
//         CHECK(false);          // failed no more testing
//         return;
//     }

//     // Thread MixTH0 has three patterns: SampleFails.evo, SampleDPM.evo and SampleMix.evo
//     bool setupOK = SetupPatternSetupForTest("SamplePatSeq_1", Thrd_FailsTH0);
//     SetupEntryObject("DiagFlow_OnStart_0_0_0");     // was DiagFlow_OnStart_0_1_0 07/29/2008
//     SetupEntryObject("Mask1");
//     SetupEntryObject("diag_levels");

//     CHECK(setupOK);
//     PatternSetup PSetup = RunTime.GetActivePatternSetup();

//     if ((setupOK) && (PSetup != UTL_VOID))
//     {
//         CHECK(PSetup.Valid());
//         CHECK(PSetup.GetNumberOfPatternBurst() == 2);     // FailsTh0 & SLOGsTh0
//         CHECK(PSetup.GetActivePatternBurstIndex() == 0);
//         cout << "PSetup.GetNumberOfPatternBurst() " << PSetup.GetNumberOfPatternBurst()<< endl;

//         EVO_PSeq * pseq = (EVO_PSeq *)TR_FindSymbol(PSetup.GetName(), EV_PAT_SEQ);
//         pseq->Execute(EVS_PATTERN_EXEC);
//         int cid = ev_RunTime.GetLastSpecCxt ();
//         pseq->LoadTiming(cid);
        
//         // set break point if "break on"
// #ifdef MyDebug
// EV_BreakPoint("In XSTestFailLogs_Modify_Vectors_VLSI : Before Capture fails");
// #endif // ifdef MyDebug

//         // 
//         PatternBurst MyBurst =  Thrd_FailsTH0;
//         if ( MyBurst != UTL_VOID)
//         {
//             EVO_Thread *threadPtr = pseq -> GetThread (PSetup.GetPatternBurstIndex(MyBurst));
//             if ( threadPtr != NULL )
//                 threadPtr->ForceReload();           // force reload from disk 
           
//             UnsignedS MaxExecs(1), StartCycle(1), MaxFailCycles(200);
//             DigitalPackModeS PackMode_ByPins(DIGITAL_PACK_BY_PINS);
//             DigitalPackModeS PackMode_ByCycle(DIGITAL_PACK_BY_CYCLE);
//             DigitalPackedFailsStruct PackData = DIGITAL.CaptureFailCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);

//             cout << "In XSTestFailLogs_Modify_Vectors_VLSI : Check for AD_even Fails" << endl;
//             UnsignedS expectedFailed(65);             // ?? 63 Readjusted
//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_even, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             DigitalPackedFailsStruct PackDataCycle= DIGITAL.CaptureFailCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_even, expectedFailed, PackDataCycle, PackMode_ByCycle, true);  // REMOVE ME
//             DumpPackData(PackDataCycle);

//             bool checkStatus = CheckCyclesData(AD_even, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle);
//             CHECK(checkStatus);

// #ifdef MyDebug
// EV_BreakPoint("In FailLogs Modify Vectors : Check for AD_even Fails with original pattern");
// #endif // ifdef MyDebug

//             // Each vector has <N_AD_even> char * numVecs
//             const char *vect3 = "vbbbbbbb; 
//                                  vBBBBBBB; |
//                                  xxxxXXXX; ";

//             // One string contains 3 vectors 
//             cout << "Assign 3 vectors " << vect3 << " at \"SampleFails.PatChange_1\"" << endl ;
//             StringML vectorsOf3_1(3, vect3);
//             AssignVectors(vectorsOf3_1, vect3, N_AD_even/N_SITES);
//             CoutVectorData( vectorsOf3_1);     // uncomment this for hardware verification
//             UnsignedM numVecs = DIGITAL.ModifyVectors(AD_even, Thrd_FailsTH0,
//                                                      "SampleFails.PatChange_1", 
//                                                       vectorsOf3_1);

//             CHECK(numVecs[SITE_1]== 3);
//             cout << "Verify ModifyVectors " << numVecs << " vectors, no fails added" << endl;

//             // Test pattern with vectors modified
//             expectedFailed = 93;              // more pins, fails cycle count increased
//             PackData = DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             PackDataCycle= DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackDataCycle, PackMode_ByCycle, true);  // REMOVE ME
//             DumpPackData(PackDataCycle);
//             checkStatus = CheckCyclesData(AD_bus, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle);
//             CHECK(checkStatus);
// #ifdef MyDebug
// EV_BreakPoint("In XSTestFailLogs_Modify_Vectors_VLSI : Check for All_bus Fails");
// #endif // ifdef MyDebug


//             // Repeat with site data altered
//             StringM  SevenVectors(vect3);
//             SevenVectors[SITE_1] += "vBBBBBBB";
//             SevenVectors[SITE_1] += "vbbbbbBB";
//             SevenVectors[SITE_1] += "vBBBBBBB";
//             SevenVectors[SITE_1] += "vbbbbbFF";
//             //
//             // remove Site_2 and 3 vectors alters
//             SevenVectors[SITE_2] += "vBBBBBBB";
//             SevenVectors[SITE_2] += "vbbbbbBB";
//             SevenVectors[SITE_2] += "vBBBBBBB";
//             SevenVectors[SITE_2] += "vbbbbbFF";

//             SevenVectors[SITE_3] += "vBBBBBBB";
//             SevenVectors[SITE_3] += "vbbbbbBB";
//             SevenVectors[SITE_3] += "vBBBBBBB";
//             SevenVectors[SITE_3] += "vbbbbbFF";

//             StringML vectors_updated(7, SevenVectors);       // do all sites
//             AssignVectors(vectors_updated, SevenVectors, N_AD_even/N_SITES, 0);
//             CoutVectorData(vectors_updated);     // uncomment this for hardware verification
//             numVecs = DIGITAL.ModifyVectors(AD_even, Thrd_FailsTH0, "SampleFails.PatChange_1", 
//                                             vectors_updated);

//             CHECK(numVecs[SITE_1]== 7);
//             // MULTISITE CHECK(numVecs[SITE_2]== 3);
//             // MULTISITE CHECK(numVecs[SITE_3]== 3);
//             cout << "numVecs: " << numVecs << endl;
//             cout << "Verify ModifyVectors " << numVecs << " vectors at SampleFails.PatChange_1." << endl;
// #ifdef MyDebug
// EV_BreakPoint("Verify ModifyVectors of AD_even 7, 3, 3 vectors at SampleFails.PatChange_1");
// #endif // ifdef MyDebug

//             // Test pattern with vectors modified
//             expectedFailed = 93;            // Readjusted
//             PackData = DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             PackDataCycle= DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackDataCycle, PackMode_ByCycle, true);  // REMOVE ME
//             DumpPackData(PackDataCycle);
//             checkStatus = CheckCyclesData(AD_bus, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle);
//             CHECK(checkStatus);
//             cout << "In XSTestFailLogs_Modify_Vectors_VLSI : Check for All_bus Fails" << endl;;


//             AssignVectors(vectors_updated, SevenVectors, N_AD_even/N_SITES, 6);
//             CoutVectorData(vectors_updated);     // uncomment this for hardware verification
//             UnsignedM offset = DIGITAL.ModifyVectors(AD_odd, Thrd_FailsTH0,
//                                                      "SampleFails.PatChange_2", 
//                                                       vectors_updated);
//             CHECK(numVecs[SITE_1]== 7);
//             // MULTISITE CHECK(numVecs[SITE_2]== 3);
//             // MULTISITE CHECK(numVecs[SITE_3]== 3);
//             cout << "numVecs: " << numVecs << endl;
//             cout << "Verify ModifyVectors of AD_odd " << numVecs << " vectors at SampleFails.PatChange_2." << endl;

//             // Tried with more pins
//             expectedFailed = 100;            // 100 = 93 + 7    
//             // MaxFailCycles = expectedFailed;     // REMOVE ME
//             PackData = DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             PackDataCycle= DIGITAL.CaptureFailCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (AD_bus, expectedFailed, PackDataCycle, PackMode_ByCycle, true);  // REMOVE ME
//             DumpPackData(PackDataCycle);
//             checkStatus = CheckCyclesData(AD_bus, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle);
//             CHECK(checkStatus);
// #ifdef MyDebug
// EV_BreakPoint("In XSTestFailLogs_Modify_Vectors_VLSI : Check for All_bus Fails");
// #endif // ifdef MyDebug

//             // Another one again
//             expectedFailed = 100;     // All_Pins and AD_bus should generate same fails
//             PackData= DIGITAL.CaptureFailCycles (All_Pins, Thrd_FailsTH0,
//                                                  MaxExecs, PackMode_ByPins,
//                                                  StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (All_Pins, expectedFailed, PackData, PackMode_ByPins, true);  // REMOVE ME
//             DumpPackData(PackData);
//             PackDataCycle= DIGITAL.CaptureFailCycles (All_Pins, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             if (tr_sp -> execute_mode != EVx_USING_HW)
//                 FillCycleData  (All_Pins, expectedFailed, PackDataCycle, PackMode_ByCycle, true);
//             DumpPackData(PackDataCycle);

//             checkStatus = CheckCyclesData(All_Pins, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle);
//             CHECK(checkStatus);
//             cout << "In XSTestFailLogs_Modify_Vectors_VLSI : Check for All_Pins Fails" << endl;

//         }
//         else 
//             CHECK(MyBurst != UTL_VOID);

//     }
//     else 
//         CHECK (PSetup != UTL_VOID);


//     ev_RunTime.Zap ();        // Required so that next Test can run without any impacts from this
//     cout << "- END OF XSTestFailLogs_Modify_Vectors_VLSI " << endl;
// }

// // ***************************************************************************** *************************
// TEST(XSTestAllLogs_VLSI)
// {
//     // *******************************************************
//     // Set up PatSetup, TimeSet and Pins for testing
//     // To make unit test into Run time stage
//     if ( PSeqPtr == NULL )
//     {
//         CHECK(false);          // failed no more testing
//         return;
//     }

//     CHECK(SetupEntryObject("DiagFlow_OnStart_0_1_0"));
//     CHECK(SetupEntryObject("Mask1"));
//     CHECK(SetupEntryObject("diag_levels"));
//     // Thread MixTH0 has three patterns: SampleFails.evo, SampleDPM.evo and SampleMix.evo
//     bool setupOK = SetupPatternSetupForTest("SamplePatSeq_1", Thrd_FailsTH0);
//     CHECK(setupOK);

//     PatternSetup PSetup = RunTime.GetActivePatternSetup();

//     if ((setupOK) && (PSetup != UTL_VOID))
//     {
//         CHECK(PSetup.Valid());

//         EVO_PSeq * pseq = (EVO_PSeq *)TR_FindSymbol(PSetup.GetName(), EV_PAT_SEQ);
//         pseq->Execute(EVS_PATTERN_EXEC);
//         int cid = ev_RunTime.GetLastSpecCxt ();
//         pseq->LoadTiming(cid);
        
//         // set break point if "break on"
// #ifdef MyDebug
// EV_BreakPoint("In XSTestAllLogs_VLSI : Before Capture fails");
// #endif // ifdef MyDebug

//         // 
//         PatternBurst MyBurst =  Thrd_FailsTH0;
//         if ( MyBurst != UTL_VOID)
//         {
//             EVO_Thread *threadPtr = pseq -> GetThread (PSetup.GetPatternBurstIndex(MyBurst));
//             if ( threadPtr != NULL )
//                 threadPtr->ForceReload();           // force reload from disk 
        
//             // specify capture all cycles from cycle 25th(1 base)   
//             UnsignedS MaxExecs(1), StartCycle(25), MaxFailCycles(200);
//             DigitalPackModeS PackMode_ByPins(DIGITAL_PACK_BY_PINS);
//             DigitalPackModeS PackMode_ByCycle(DIGITAL_PACK_BY_CYCLE);
//             DigitalPackedFailsStruct PackFailData = DIGITAL.CaptureFailCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//             DumpPackData(PackFailData);

//             DigitalPackedFailsStruct PackFailDataCycle= DIGITAL.CaptureFailCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             DumpPackData(PackFailDataCycle);
//             UnsignedS expectedFailedOnly(61);             // ?? 63 Any failed pin of AD_even count as one
//             bool checkStatus = CheckCyclesData(AD_even, expectedFailedOnly, StartCycle, MaxFailCycles,
//                                               PackFailData, PackFailDataCycle, true);
//             CHECK(checkStatus);
// #ifdef MyDebug
// EV_BreakPoint("In XSTestAllLogs_VLSI : Check for AD_even Fails");
// #endif // ifdef MyDebug
        
//             // specify capture all cycles from cycle 25th(1 base)   
//             DigitalPackedFailsStruct PackData = DIGITAL.CaptureAllCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//             DumpPackData(PackData);

//             DigitalPackedFailsStruct PackDataCycle= DIGITAL.CaptureAllCycles (AD_even, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             DumpPackData(PackDataCycle);
//             UnsignedS expectedFailed(61);             // ?? 61 Any failed pin of AD_even count as one
//                                                       // as 07-25-2008, CycleCount is 61???
//             checkStatus = CheckCyclesData(AD_even, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle, false);
//             CHECK(checkStatus);
// #ifdef MyDebug
// EV_BreakPoint("In XSTestAllLogs_VLSI : Check for AD_even All");
// #endif // ifdef MyDebug

//             expectedFailed = 89;                      // Any failed pin of AD_bus count as one
//             PackData = DIGITAL.CaptureAllCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//             DumpPackData(PackData);

//             PackDataCycle= DIGITAL.CaptureAllCycles (AD_bus, Thrd_FailsTH0,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//             DumpPackData(PackDataCycle);
//             checkStatus = CheckCyclesData(AD_bus, expectedFailed, StartCycle, MaxFailCycles,
//                                               PackData, PackDataCycle, false);
//             CHECK(checkStatus);
// #ifdef MyDebug
// EV_BreakPoint("In XSTestAllLogs_VLSI : Check for AD_bus Fails");
// #endif // ifdef MyDebug

// // #define Test4Error            // uncomment this to do Error handling test
// #ifdef Test4Error
// #ifdef MyDebug
// EV_BreakPoint("Verify CaptureAllCycles with Error Tools, Check Error Tools now");
// #endif // ifdef MyDebug
//             cout << "Error Handling Checks should see ErrorTool Dispaly error messages" << endl;

//             // Error with improper scope
//             Pattern MyPat = Pat_functional_msdi;
//             // Test for improper scope
//             if (MyPat != UTL_VOID)
//             {
//                 cout << "CaptureAllCycles Error 1" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureAllCycles(AD_even, MyPat,
//                                                     MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);
//                 cout << "CaptureAllCycles Error 2" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureAllCycles(AD_even, MyPat,
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);

//                 cout << "CaptureAllCycles Error 3" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureAllCycles(AD_even, MyPat,
//                                                    "SampleDPM.SampleDPM_label1",
//                                                      MaxExecs, PackMode_ByPins, 
//                                                     StartCycle, MaxFailCycles);

//                 cout << "CaptureAllCycles Error 4" << endl;     // REMOVE ME
//                 PackData = DIGITAL.CaptureAllCycles(AD_even, MyPat,
//                                                      "SampleDPM.SampleDPM_label1",
//                                                     MaxExecs, PackMode_ByCycle, 
//                                                     StartCycle, MaxFailCycles);
//             }
//             else
//                 CHECK(MyPat != UTL_VOID);



// #endif //  Test4Error
// #undef Test4Error
//         }
//         else 
//             CHECK(MyBurst != UTL_VOID);

//     }
//     else 
//         CHECK (PSetup != UTL_VOID);

//     ev_RunTime.Zap ();        // Required so that next Test can run without any impacts from this
//     cout << "- END OF XSTestAllLogs_VLSI " << endl;
// }

#endif // defined(Unison_VLSI) // restore once VLSI is again supported by Unison

// ---------------------------------------------------------------------------

static void
PrintDigitalPackedFailsStruct (const char *TestName, const DigitalPackedFailsStruct &Data)
{
    const UnsignedM1D &Data_data         = Data.Data;
    const UnsignedM   &Data_DataWordSize = Data.DataWordSize;
    const UnsignedM   &Data_CycleCount   = Data.CycleCount;
    const UnsignedM1D &Data_FailCycles   = Data.FailCycles;

    std::cout << "TestName : " << TestName << std::endl;
    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE site = site_iter.GetValue ();
        std::cout << "Site : " << site << std::endl;
        int CycleCount = (Data_CycleCount != UTL_VOID) ? (int)Data_CycleCount[site] : -1;
        std::cout << "  CycleCount = " << CycleCount << std::endl;
        UnsignedS1D SiteFailCycles = (Data_FailCycles != UTL_VOID) ? Data_FailCycles[site] : (UnsignedS1D)UTL_VOID;
        int TotalFailCycles = (SiteFailCycles != UTL_VOID) ? SiteFailCycles.GetSize () : -1;
        std::cout << "  FailCycles.GetSize () = " << TotalFailCycles << std::endl;
        std::cout << "  Fail Cycles = [ ";
        for (int ii = 0; ii < TotalFailCycles; ii++) {
            std::cout << SiteFailCycles[ii] << ", ";
        } // for (int ii = 0; ...)
        std::cout << "]" << std::endl;
        int DataWordSize = (Data_DataWordSize != UTL_VOID) ? (int)Data_DataWordSize[site] : -1;
        std::cout << "  DataWordSize = " << DataWordSize << std::endl;
        UnsignedS1D SiteData = (Data_data != UTL_VOID) ? Data_data[site] : (UnsignedS1D)UTL_VOID;
        int TotalDataSize = (SiteData != UTL_VOID) ? SiteData.GetSize () : -1;
        std::cout << "  Data.GetSize () = " << TotalDataSize << std::endl;
        if ((TotalDataSize > 0) && (DataWordSize > 0)) {
            int num_rec = TotalDataSize / DataWordSize;
            for (int rec_index = 0; rec_index < num_rec; rec_index++) {
                std::cout << "  Rec[" << rec_index << "] = ";
                for (int jj = 0; jj < DataWordSize; jj++) {
                    unsigned data = SiteData[rec_index * DataWordSize + jj];
                    char hex_data[100];
                    sprintf (hex_data, "0x%08x", data);
                    std::cout << hex_data << ", ";
                } // for (int jj = 0; ...)
                std::cout << std::endl;
            } // for (int rec_index = 0; ...)
        } // if ((TotalDataSize > 0) && ...)
    } // for (site_iter.Begin (); ...)
    std::cout << std::endl; 
} // PrintDigitalPackedFailsStruct ()

// ---------------------------------------------------------------------------

int CFTest1DataArray [] = { 0x55550000, 0xAAAA0000, 0x55550000 };
int CFTest1CycleArray[] = { 9, 11, 13 };
int CFTest2DataArray [] = { 0x40000000, 0xA0000000, 0x40000000, 0xA0000000, 0x40000000, 0xA0000000, 0x40000000, 0xA0000000, 0x40000000, 0xA0000000, 0x40000000, 0xA0000000, 0x40000000, 0xA0000000, 0x40000000, 0xA0000000 };
int CFTest2CycleArray[] = { 9, 11, 13 };
int CFTest3DataArray [] = { 0xFF000000 };
int CFTest3CycleArray[] = { 11 };
int CFTest4DataArray [] = { 0x80000000, 0x80000000, 0x80000000, 0x80000000, 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
int CFTest4CycleArray[] = { 11 };
int CFTest5DataArray [] = { 0xFF000000, 0xFF000000 };
int CFTest5CycleArray[] = { 9, 13 };
int CFTest6DataArray [] = { 0xC0000000, 0xC0000000, 0xC0000000, 0xC0000000, 0xC0000000, 0xC0000000, 0xC0000000, 0xC0000000 };
int CFTest6CycleArray[] = { 9, 13 };
int CFTest7DataArray [] = { 0x68000000, 0x94000000, 0x68000000 };
int CFTest7CycleArray[] = { 9, 11, 13 };
int CFTest8DataArray [] = { 0x40000000, 0xA0000000, 0xA0000000, 0x40000000, 0xA0000000, 0x40000000 };
int CFTest8CycleArray[] = { 9, 11, 13 };
int CFTest92DataArray [] = { 0xFFFF0000, 0x55550000, 0xAAAA0000, 0x80000000, 0x40000000, 0x20000000, 0x10000000, 0x08000000, 0x04000000, 0x02000000, 0x01000000, 0x00800000, 0x00400000, 0x00200000, 0x00100000, 0x00080000, 0x00040000, 0x00020000, 0x00010000, 0x55550000, 0x55550000, 0x55550000, 0x55550000, 0x55550000, 0x55550000, 0x55550000, 0x55550000, 0x55550000, 0x55550000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0xAAAA0000, 0x20100000, 0x01000000, 0x00380000, 0x00010000, 0x80000000, 0x00C00000, 0x00400000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000 };
int CFTest92CycleArray[] = {        142,        175,        208,        241,        242,        243,        244,        245,        246,        247,        248,        249,        250,        251,        252,        253,        254,        255,        256,        289,        290,        291,        292,        293,        294,        295,        296,        297,        298,        331,        332,        333,        334,        335,        336,        337,        338,        339,        340,        341,        342,        343,        344,        345,        346,        347,        348,        349,        350,        383,        384,        385,        387,        388,        396,        397,        526,        527,        528,        529,        530,        531,        532,        533,        534,        535,        536,        537,        538,        539 };
int CFTest93DataArray [] = { 0xb0000007, 0xffff84ff, 0xfc000000, 0xc8001ff8, 0x000000ff, 0xfc000000, 0xa4000007, 0xffffc0ff, 0xfc000000, 0xc2001ff8, 0x000000ff, 0xfc000000, 0xa1000007, 0xffff80ff, 0xfc000000, 0xc0801ff8, 0x000000ff, 0xfc000000, 0xa0400007, 0xffff80ff, 0xfc000000, 0xc0201ff8, 0x000020ff, 0xfc000000, 0xa0100007, 0xffff82ff, 0xfc000000, 0xc0081ff8, 0x000003ff, 0xfc000000, 0xa0040007, 0xffff90ff, 0xfc000000, 0xc0021ff8, 0x000050ff, 0xfc000000, 0xa0010007, 0xffff90ff, 0xfc000000, 0xc0009ff8, 0x000000ff, 0xfc000000, 0xa0004007, 0xffff80ff, 0xfc000000, 0xc0003ff8, 0x000008ff, 0xfc000000 };
int CFTest93CycleArray[] = { 142, 175, 208, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 289, 290, 291, 292, 293, 294, 295, 296, 297, 298, 331, 332, 333, 334, 335, 336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 383, 384, 385, 387, 388, 396, 397, 526, 527, 528, 529, 530, 531, 532, 533, 534, 535, 536, 537, 538, 539 };
int CFTest94DataArray [] = { 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000, 0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000, 0xAAAA0000, 0xFFFF0000, 0x55550000 };
int CFTest94CycleArray[] = {       3521,       3522,       3523,       3524,       3525,       3559,       3560,       3561,       3562,       3563,       3564,       3565,       3566,       3567,       3568,       3569,       3570,       3571,       3572,       3573,       3574,       3576,       3578,       3580 };
int CFTest95DataArray [] = { 0xf8000e00, 0xf8001300, 0xf8002600, 0xf8004300, 0xf8008600, 0xf8010300, 0xf8020600, 0xf8040300, 0xf8080600, 0xf8100300, 0xf8200600, 0xf8400300, 0xf8800600, 0xf9000300, 0xfa000600, 0xfc000300 };
int CFTest95CycleArray[] = { 3521, 3522, 3523, 3524, 3525, 3559, 3560, 3561, 3562, 3563, 3564, 3565, 3566, 3567, 3568, 3569, 3570, 3571, 3572, 3573, 3574, 3576, 3578, 3580 };
int CFTest102DataArray [] = { 0x00010000, 0x00020000, 0x00040000, 0x80000000, 0x40000000, 0x20000000, 0x08000000, 0x08000000, 0x04000000, 0x04000000, 0x02000000, 0x02000000 };
int CFTest102CycleArray[] = {       4003,       4007,       4011,       4016,       4020,       4024,       4027,       4028,       4031,       4032,       4035,       4036 };

struct capture_fail_data_struct {
    int TestNumber;
    int DataWordSize;
    int NumDataSize;
    int *DataArrayPtr;
    int NumCycleCounts;
    int *CycleArrayPtr;
} CaptureFailExpectDataArray[] = {
    {  1, 1, sizeof(CFTest1DataArray)/sizeof(CFTest1DataArray[0]),     CFTest1DataArray,   sizeof(CFTest1CycleArray)/sizeof(CFTest1CycleArray[0]),     CFTest1CycleArray   },
    {  2, 1, sizeof(CFTest2DataArray)/sizeof(CFTest2DataArray[0]),     CFTest2DataArray,   sizeof(CFTest2CycleArray)/sizeof(CFTest2CycleArray[0]),     CFTest2CycleArray   },
    {  3, 1, sizeof(CFTest3DataArray)/sizeof(CFTest3DataArray[0]),     CFTest3DataArray,   sizeof(CFTest3CycleArray)/sizeof(CFTest3CycleArray[0]),     CFTest3CycleArray   },
    {  4, 1, sizeof(CFTest4DataArray)/sizeof(CFTest4DataArray[0]),     CFTest4DataArray,   sizeof(CFTest4CycleArray)/sizeof(CFTest4CycleArray[0]),     CFTest4CycleArray   },
    {  5, 1, sizeof(CFTest5DataArray)/sizeof(CFTest5DataArray[0]),     CFTest5DataArray,   sizeof(CFTest5CycleArray)/sizeof(CFTest5CycleArray[0]),     CFTest5CycleArray   },
    {  6, 1, sizeof(CFTest6DataArray)/sizeof(CFTest6DataArray[0]),     CFTest6DataArray,   sizeof(CFTest6CycleArray)/sizeof(CFTest6CycleArray[0]),     CFTest6CycleArray   },
    {  7, 1, sizeof(CFTest7DataArray)/sizeof(CFTest7DataArray[0]),     CFTest7DataArray,   sizeof(CFTest7CycleArray)/sizeof(CFTest7CycleArray[0]),     CFTest7CycleArray   },
    {  8, 1, sizeof(CFTest8DataArray)/sizeof(CFTest8DataArray[0]),     CFTest8DataArray,   sizeof(CFTest8CycleArray)/sizeof(CFTest8CycleArray[0]),     CFTest8CycleArray   },
    { 11, 1, sizeof(CFTest1DataArray)/sizeof(CFTest1DataArray[0]),     CFTest1DataArray,   sizeof(CFTest1CycleArray)/sizeof(CFTest1CycleArray[0]),     CFTest1CycleArray   },
    { 12, 1, sizeof(CFTest2DataArray)/sizeof(CFTest2DataArray[0]),     CFTest2DataArray,   sizeof(CFTest2CycleArray)/sizeof(CFTest2CycleArray[0]),     CFTest2CycleArray   },
    { 13, 1, sizeof(CFTest3DataArray)/sizeof(CFTest3DataArray[0]),     CFTest3DataArray,   sizeof(CFTest3CycleArray)/sizeof(CFTest3CycleArray[0]),     CFTest3CycleArray   },
    { 14, 1, sizeof(CFTest4DataArray)/sizeof(CFTest4DataArray[0]),     CFTest4DataArray,   sizeof(CFTest4CycleArray)/sizeof(CFTest4CycleArray[0]),     CFTest4CycleArray   },
    { 15, 1, sizeof(CFTest5DataArray)/sizeof(CFTest5DataArray[0]),     CFTest5DataArray,   sizeof(CFTest5CycleArray)/sizeof(CFTest5CycleArray[0]),     CFTest5CycleArray   },
    { 16, 1, sizeof(CFTest6DataArray)/sizeof(CFTest6DataArray[0]),     CFTest6DataArray,   sizeof(CFTest6CycleArray)/sizeof(CFTest6CycleArray[0]),     CFTest6CycleArray   },
    { 17, 1, sizeof(CFTest7DataArray)/sizeof(CFTest7DataArray[0]),     CFTest7DataArray,   sizeof(CFTest7CycleArray)/sizeof(CFTest7CycleArray[0]),     CFTest7CycleArray   },
    { 18, 1, sizeof(CFTest8DataArray)/sizeof(CFTest8DataArray[0]),     CFTest8DataArray,   sizeof(CFTest8CycleArray)/sizeof(CFTest8CycleArray[0]),     CFTest8CycleArray   },
    { 90, 0,                                                    0,                  NULL,                                                       0,                  NULL   },
    { 91, 0,                                                    0,                  NULL,                                                       0,                  NULL   },
    { 92, 1, sizeof(CFTest92DataArray)/sizeof(CFTest92DataArray[0]),   CFTest92DataArray,  sizeof(CFTest92CycleArray)/sizeof(CFTest92CycleArray[0]),   CFTest92CycleArray  },
    { 93, 3, sizeof(CFTest93DataArray)/sizeof(CFTest93DataArray[0]),   CFTest93DataArray,  sizeof(CFTest93CycleArray)/sizeof(CFTest93CycleArray[0]),   CFTest93CycleArray  },
    { 94, 1, sizeof(CFTest94DataArray)/sizeof(CFTest94DataArray[0]),   CFTest94DataArray,  sizeof(CFTest94CycleArray)/sizeof(CFTest94CycleArray[0]),   CFTest94CycleArray  },
    { 95, 1, sizeof(CFTest95DataArray)/sizeof(CFTest95DataArray[0]),   CFTest95DataArray,  sizeof(CFTest95CycleArray)/sizeof(CFTest95CycleArray[0]),   CFTest95CycleArray  },
    {101, 1, sizeof(CFTest1DataArray)/sizeof(CFTest1DataArray[0]),     CFTest1DataArray,   sizeof(CFTest1CycleArray)/sizeof(CFTest1CycleArray[0]),     CFTest1CycleArray   },
    {102, 1, sizeof(CFTest102DataArray)/sizeof(CFTest102DataArray[0]), CFTest102DataArray, sizeof(CFTest102CycleArray)/sizeof(CFTest102CycleArray[0]), CFTest102CycleArray }
}; // CaptureFailExpectDataArray[]

struct capture_fail_rpt_data_record {
    int StartPinIndex;
    int StopPinIndex;
    int PinIncrement;
    int StartFailCycleCount;
    int StopFailCycleCount;
}; // struct capture_fail_rpt_data_record

capture_fail_rpt_data_record rpt_fail_rec_allpins_129_to_256       = {  0, 15, 1,  129,  256 };
capture_fail_rpt_data_record rpt_fail_rec_allevenpins_257_to_384   = {  0, 14, 2,  257,  384 };
capture_fail_rpt_data_record rpt_fail_rec_alloddpins_385_to_512    = {  1, 15, 2,  385,  512 };
capture_fail_rpt_data_record rpt_fail_rec_p0_513_to_640            = {  0,  0, 1,  513,  640 };
capture_fail_rpt_data_record rpt_fail_rec_p1_641_to_768            = {  1,  1, 1,  641,  768 };
capture_fail_rpt_data_record rpt_fail_rec_p2_769_to_896            = {  2,  2, 1,  769,  896 };
capture_fail_rpt_data_record rpt_fail_rec_p3_897_to_1024           = {  3,  3, 1,  897, 1024 };
capture_fail_rpt_data_record rpt_fail_rec_p4_1025_to_1152          = {  4,  4, 1, 1025, 1152 };
capture_fail_rpt_data_record rpt_fail_rec_p5_1153_to_1280          = {  5,  5, 1, 1153, 1280 };
capture_fail_rpt_data_record rpt_fail_rec_p6_1281_to_1408          = {  6,  6, 1, 1281, 1408 };
capture_fail_rpt_data_record rpt_fail_rec_p7_1409_to_1536          = {  7,  7, 1, 1409, 1536 };
capture_fail_rpt_data_record rpt_fail_rec_p8_1537_to_1664          = {  8,  8, 1, 1537, 1664 };
capture_fail_rpt_data_record rpt_fail_rec_p9_1665_to_1792          = {  9,  9, 1, 1665, 1792 };
capture_fail_rpt_data_record rpt_fail_rec_p10_1793_to_1920         = { 10, 10, 1, 1793, 1920 };
capture_fail_rpt_data_record rpt_fail_rec_p11_1921_to_2048         = { 11, 11, 1, 1921, 2048 };
capture_fail_rpt_data_record rpt_fail_rec_p12_2049_to_2176         = { 12, 12, 1, 2049, 2176 };
capture_fail_rpt_data_record rpt_fail_rec_p13_2177_to_2304         = { 13, 13, 1, 2177, 2304 };
capture_fail_rpt_data_record rpt_fail_rec_p14_2305_to_2432         = { 14, 14, 1, 2305, 2432 };
capture_fail_rpt_data_record rpt_fail_rec_p15_2433_to_2560         = { 15, 15, 1, 2433, 2560 };
capture_fail_rpt_data_record rpt_fail_rec_allpins_2561_to_2688     = {  0, 15, 1, 2561, 2688 };
capture_fail_rpt_data_record rpt_fail_rec_alloddpins_2689_to_2816  = {  1, 15, 2, 2689, 2816 };
capture_fail_rpt_data_record rpt_fail_rec_allevenpins_2817_to_2944 = {  0, 14, 2, 2817, 2944 };
capture_fail_rpt_data_record rpt_fail_rec_p15_2945_to_3072         = { 15, 15, 1, 2945, 3072 };
capture_fail_rpt_data_record rpt_fail_rec_p14_3073_to_3200         = { 14, 14, 1, 3073, 3200 };
capture_fail_rpt_data_record rpt_fail_rec_p13_3201_to_3328         = { 13, 13, 1, 3201, 3328 };
capture_fail_rpt_data_record rpt_fail_rec_p12_3329_to_3456         = { 12, 12, 1, 3329, 3456 };
capture_fail_rpt_data_record rpt_fail_rec_p11_3457_to_3584         = { 11, 11, 1, 3457, 3584 };
capture_fail_rpt_data_record rpt_fail_rec_p10_3585_to_3712         = { 10, 10, 1, 3585, 3712 };
capture_fail_rpt_data_record rpt_fail_rec_p9_3713_to_3840          = {  9,  9, 1, 3713, 3840 };
capture_fail_rpt_data_record rpt_fail_rec_p8_3841_to_3968          = {  8,  8, 1, 3841, 3968 };
capture_fail_rpt_data_record rpt_fail_rec_p7_3969_to_4096          = {  7,  7, 1, 3969, 4096 };
capture_fail_rpt_data_record rpt_fail_rec_p6_4097_to_4224          = {  6,  6, 1, 4097, 4224 };
capture_fail_rpt_data_record rpt_fail_rec_p5_4225_to_4352          = {  5,  5, 1, 4225, 4352 };
capture_fail_rpt_data_record rpt_fail_rec_p4_4353_to_4480          = {  4,  4, 1, 4353, 4480 };
capture_fail_rpt_data_record rpt_fail_rec_p3_4481_to_4608          = {  3,  3, 1, 4481, 4608 };
capture_fail_rpt_data_record rpt_fail_rec_p2_4609_to_4736          = {  2,  2, 1, 4609, 4736 };
capture_fail_rpt_data_record rpt_fail_rec_p1_4737_to_4864          = {  1,  1, 1, 4737, 4864 };
capture_fail_rpt_data_record rpt_fail_rec_p0_4865_to_4992          = {  0,  0, 1, 4865, 4992 };
capture_fail_rpt_data_record rpt_fail_rec_allpins_4993_to_5120     = {  0, 15, 1, 4993, 5120 };

// Exception for handling ending at non-modulo 128 counts (e.g., 1000)
capture_fail_rpt_data_record rpt_fail_rec_p4_1025_to_1128          = {  4,  4, 1, 1025, 1128 };
capture_fail_rpt_data_record rpt_fail_rec_p15_2433_to_2536         = { 15, 15, 1, 2433, 2536 };
capture_fail_rpt_data_record rpt_fail_rec_p11_3457_to_3536         = { 11, 11, 1, 3457, 3536 };
capture_fail_rpt_data_record rpt_fail_rec_p0_4865_to_4968          = {  0,  0, 1, 4865, 4968 };

capture_fail_rpt_data_record *Test21_record_array[] = { &rpt_fail_rec_allpins_129_to_256,
                                                        &rpt_fail_rec_allevenpins_257_to_384,
                                                        &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1128 };
capture_fail_rpt_data_record *Test22_record_array[] = { &rpt_fail_rec_allpins_129_to_256,
                                                        &rpt_fail_rec_allevenpins_257_to_384,
                                                        &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2536 };
capture_fail_rpt_data_record *Test23_record_array[] = { &rpt_fail_rec_allpins_129_to_256,
                                                        &rpt_fail_rec_allevenpins_257_to_384,
                                                        &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3536 };
capture_fail_rpt_data_record *Test24_record_array[] = { &rpt_fail_rec_allpins_129_to_256,
                                                        &rpt_fail_rec_allevenpins_257_to_384,
                                                        &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480,
                                                        &rpt_fail_rec_p3_4481_to_4608,
                                                        &rpt_fail_rec_p2_4609_to_4736,
                                                        &rpt_fail_rec_p1_4737_to_4864,
                                                        &rpt_fail_rec_p0_4865_to_4968 };
capture_fail_rpt_data_record *Test25_record_array[] = { &rpt_fail_rec_allpins_129_to_256,
                                                        &rpt_fail_rec_allevenpins_257_to_384,
                                                        &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480,
                                                        &rpt_fail_rec_p3_4481_to_4608,
                                                        &rpt_fail_rec_p2_4609_to_4736,
                                                        &rpt_fail_rec_p1_4737_to_4864,
                                                        &rpt_fail_rec_p0_4865_to_4992,
                                                        &rpt_fail_rec_allpins_4993_to_5120 };
capture_fail_rpt_data_record *Test41_record_array[] = { &rpt_fail_rec_allpins_129_to_256,
                                                        &rpt_fail_rec_allevenpins_257_to_384,
                                                        &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408 };
capture_fail_rpt_data_record *Test42_record_array[] = { &rpt_fail_rec_allevenpins_257_to_384,
                                                        &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536 };
capture_fail_rpt_data_record *Test43_record_array[] = { &rpt_fail_rec_alloddpins_385_to_512,
                                                        &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664 };
capture_fail_rpt_data_record *Test44_record_array[] = { &rpt_fail_rec_p0_513_to_640,
                                                        &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792 };
capture_fail_rpt_data_record *Test45_record_array[] = { &rpt_fail_rec_p1_641_to_768,
                                                        &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920 };
capture_fail_rpt_data_record *Test46_record_array[] = { &rpt_fail_rec_p2_769_to_896,
                                                        &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048 };
capture_fail_rpt_data_record *Test47_record_array[] = { &rpt_fail_rec_p3_897_to_1024,
                                                        &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176 };
capture_fail_rpt_data_record *Test48_record_array[] = { &rpt_fail_rec_p4_1025_to_1152,
                                                        &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304 };
capture_fail_rpt_data_record *Test49_record_array[] = { &rpt_fail_rec_p5_1153_to_1280,
                                                        &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432 };
capture_fail_rpt_data_record *Test50_record_array[] = { &rpt_fail_rec_p6_1281_to_1408,
                                                        &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560 };
capture_fail_rpt_data_record *Test51_record_array[] = { &rpt_fail_rec_p7_1409_to_1536,
                                                        &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688 };
capture_fail_rpt_data_record *Test52_record_array[] = { &rpt_fail_rec_p8_1537_to_1664,
                                                        &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816 };
capture_fail_rpt_data_record *Test53_record_array[] = { &rpt_fail_rec_p9_1665_to_1792,
                                                        &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944 };
capture_fail_rpt_data_record *Test54_record_array[] = { &rpt_fail_rec_p10_1793_to_1920,
                                                        &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072 };
capture_fail_rpt_data_record *Test55_record_array[] = { &rpt_fail_rec_p11_1921_to_2048,
                                                        &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200 };
capture_fail_rpt_data_record *Test56_record_array[] = { &rpt_fail_rec_p12_2049_to_2176,
                                                        &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328 };
capture_fail_rpt_data_record *Test57_record_array[] = { &rpt_fail_rec_p13_2177_to_2304,
                                                        &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456 };
capture_fail_rpt_data_record *Test58_record_array[] = { &rpt_fail_rec_p14_2305_to_2432,
                                                        &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584 };
capture_fail_rpt_data_record *Test59_record_array[] = { &rpt_fail_rec_p15_2433_to_2560,
                                                        &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712 };
capture_fail_rpt_data_record *Test60_record_array[] = { &rpt_fail_rec_allpins_2561_to_2688,
                                                        &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840 };
capture_fail_rpt_data_record *Test61_record_array[] = { &rpt_fail_rec_alloddpins_2689_to_2816,
                                                        &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968 };
capture_fail_rpt_data_record *Test62_record_array[] = { &rpt_fail_rec_allevenpins_2817_to_2944,
                                                        &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096 };
capture_fail_rpt_data_record *Test63_record_array[] = { &rpt_fail_rec_p15_2945_to_3072,
                                                        &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224 };
capture_fail_rpt_data_record *Test64_record_array[] = { &rpt_fail_rec_p14_3073_to_3200,
                                                        &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352 };
capture_fail_rpt_data_record *Test65_record_array[] = { &rpt_fail_rec_p13_3201_to_3328,
                                                        &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480 };
capture_fail_rpt_data_record *Test66_record_array[] = { &rpt_fail_rec_p12_3329_to_3456,
                                                        &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480,
                                                        &rpt_fail_rec_p3_4481_to_4608 };
capture_fail_rpt_data_record *Test67_record_array[] = { &rpt_fail_rec_p11_3457_to_3584,
                                                        &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480,
                                                        &rpt_fail_rec_p3_4481_to_4608,
                                                        &rpt_fail_rec_p2_4609_to_4736 };
capture_fail_rpt_data_record *Test68_record_array[] = { &rpt_fail_rec_p10_3585_to_3712,
                                                        &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480,
                                                        &rpt_fail_rec_p3_4481_to_4608,
                                                        &rpt_fail_rec_p2_4609_to_4736,
                                                        &rpt_fail_rec_p1_4737_to_4864 };
capture_fail_rpt_data_record *Test69_record_array[] = { &rpt_fail_rec_p9_3713_to_3840,
                                                        &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480,
                                                        &rpt_fail_rec_p3_4481_to_4608,
                                                        &rpt_fail_rec_p2_4609_to_4736,
                                                        &rpt_fail_rec_p1_4737_to_4864,
                                                        &rpt_fail_rec_p0_4865_to_4992 };
capture_fail_rpt_data_record *Test70_record_array[] = { &rpt_fail_rec_p8_3841_to_3968,
                                                        &rpt_fail_rec_p7_3969_to_4096,
                                                        &rpt_fail_rec_p6_4097_to_4224,
                                                        &rpt_fail_rec_p5_4225_to_4352,
                                                        &rpt_fail_rec_p4_4353_to_4480,
                                                        &rpt_fail_rec_p3_4481_to_4608,
                                                        &rpt_fail_rec_p2_4609_to_4736,
                                                        &rpt_fail_rec_p1_4737_to_4864,
                                                        &rpt_fail_rec_p0_4865_to_4992,
                                                        &rpt_fail_rec_allpins_4993_to_5120 };

struct capture_fail_test_rpt_record_database {
    int TestNumber;
    int DataWordSize;
    int DataArraySize;
    int NumCycleCounts;
    bool PackByPin;
    int NumPins;
    int num_capture_fail_rpt_data_record;
    capture_fail_rpt_data_record **record_array;
}; // struct capture_fail_test_rpt_record_database

capture_fail_test_rpt_record_database TestRptDatabaseArray[] = {
    // Test with PackByPin = false (i.e., they are PackByCycle)
    { 21,   1, 1000, 1000, false, 16, sizeof (Test21_record_array) / sizeof (Test21_record_array[0]), Test21_record_array },
    { 22,   1, 2408, 2408, false, 16, sizeof (Test22_record_array) / sizeof (Test22_record_array[0]), Test22_record_array },
    { 23,   1, 3408, 3408, false, 16, sizeof (Test23_record_array) / sizeof (Test23_record_array[0]), Test23_record_array },
    { 24,   1, 4840, 4840, false, 16, sizeof (Test24_record_array) / sizeof (Test24_record_array[0]), Test24_record_array },
    { 25,   1, 4992, 4992, false, 16, sizeof (Test25_record_array) / sizeof (Test25_record_array[0]), Test25_record_array },
    { 26,   1, 4992, 4992, false, 16, sizeof (Test25_record_array) / sizeof (Test25_record_array[0]), Test25_record_array }, // Uses same data as Test25
    // Test with PackByPin = true
    { 31,  32,  512, 1000,  true, 16, sizeof (Test21_record_array) / sizeof (Test21_record_array[0]), Test21_record_array }, // Uses same data as Test21
    { 32,  76, 1216, 2408,  true, 16, sizeof (Test22_record_array) / sizeof (Test22_record_array[0]), Test22_record_array }, // Uses same data as Test22
    { 33, 107, 1712, 3408,  true, 16, sizeof (Test23_record_array) / sizeof (Test23_record_array[0]), Test23_record_array }, // Uses same data as Test23
    { 34, 152, 2432, 4840,  true, 16, sizeof (Test24_record_array) / sizeof (Test24_record_array[0]), Test24_record_array }, // Uses same data as Test24
    { 35, 156, 2496, 4992,  true, 16, sizeof (Test25_record_array) / sizeof (Test25_record_array[0]), Test25_record_array }, // Uses same data as Test25
    { 36, 156, 2496, 4992,  true, 16, sizeof (Test25_record_array) / sizeof (Test25_record_array[0]), Test25_record_array }, // Uses same data as Test25
    // Test with PackByPin = true
    { 41,  40,  640, 1280,  true, 16, sizeof (Test41_record_array) / sizeof (Test41_record_array[0]), Test41_record_array },
    { 42,  40,  640, 1280,  true, 16, sizeof (Test42_record_array) / sizeof (Test42_record_array[0]), Test42_record_array },
    { 43,  40,  640, 1280,  true, 16, sizeof (Test43_record_array) / sizeof (Test43_record_array[0]), Test43_record_array },
    { 44,  40,  640, 1280,  true, 16, sizeof (Test44_record_array) / sizeof (Test44_record_array[0]), Test44_record_array },
    { 45,  40,  640, 1280,  true, 16, sizeof (Test45_record_array) / sizeof (Test45_record_array[0]), Test45_record_array },
    { 46,  40,  640, 1280,  true, 16, sizeof (Test46_record_array) / sizeof (Test46_record_array[0]), Test46_record_array },
    { 47,  40,  640, 1280,  true, 16, sizeof (Test47_record_array) / sizeof (Test47_record_array[0]), Test47_record_array },
    { 48,  40,  640, 1280,  true, 16, sizeof (Test48_record_array) / sizeof (Test48_record_array[0]), Test48_record_array },
    { 49,  40,  640, 1280,  true, 16, sizeof (Test49_record_array) / sizeof (Test49_record_array[0]), Test49_record_array },
    { 50,  40,  640, 1280,  true, 16, sizeof (Test50_record_array) / sizeof (Test50_record_array[0]), Test50_record_array },
    { 51,  40,  640, 1280,  true, 16, sizeof (Test51_record_array) / sizeof (Test51_record_array[0]), Test51_record_array },
    { 52,  40,  640, 1280,  true, 16, sizeof (Test52_record_array) / sizeof (Test52_record_array[0]), Test52_record_array },
    { 53,  40,  640, 1280,  true, 16, sizeof (Test53_record_array) / sizeof (Test53_record_array[0]), Test53_record_array },
    { 54,  40,  640, 1280,  true, 16, sizeof (Test54_record_array) / sizeof (Test54_record_array[0]), Test54_record_array },
    { 55,  40,  640, 1280,  true, 16, sizeof (Test55_record_array) / sizeof (Test55_record_array[0]), Test55_record_array },
    { 56,  40,  640, 1280,  true, 16, sizeof (Test56_record_array) / sizeof (Test56_record_array[0]), Test56_record_array },
    { 57,  40,  640, 1280,  true, 16, sizeof (Test57_record_array) / sizeof (Test57_record_array[0]), Test57_record_array },
    { 58,  40,  640, 1280,  true, 16, sizeof (Test58_record_array) / sizeof (Test58_record_array[0]), Test58_record_array },
    { 59,  40,  640, 1280,  true, 16, sizeof (Test59_record_array) / sizeof (Test59_record_array[0]), Test59_record_array },
    { 60,  40,  640, 1280,  true, 16, sizeof (Test60_record_array) / sizeof (Test60_record_array[0]), Test60_record_array },
    { 61,  40,  640, 1280,  true, 16, sizeof (Test61_record_array) / sizeof (Test61_record_array[0]), Test61_record_array },
    { 62,  40,  640, 1280,  true, 16, sizeof (Test62_record_array) / sizeof (Test62_record_array[0]), Test62_record_array },
    { 63,  40,  640, 1280,  true, 16, sizeof (Test63_record_array) / sizeof (Test63_record_array[0]), Test63_record_array },
    { 64,  40,  640, 1280,  true, 16, sizeof (Test64_record_array) / sizeof (Test64_record_array[0]), Test64_record_array },
    { 65,  40,  640, 1280,  true, 16, sizeof (Test65_record_array) / sizeof (Test65_record_array[0]), Test65_record_array },
    { 66,  40,  640, 1280,  true, 16, sizeof (Test66_record_array) / sizeof (Test66_record_array[0]), Test66_record_array },
    { 66,  40,  640, 1280,  true, 16, sizeof (Test66_record_array) / sizeof (Test66_record_array[0]), Test66_record_array },
    { 67,  40,  640, 1280,  true, 16, sizeof (Test67_record_array) / sizeof (Test67_record_array[0]), Test67_record_array },
    { 68,  40,  640, 1280,  true, 16, sizeof (Test68_record_array) / sizeof (Test68_record_array[0]), Test68_record_array },
    { 69,  40,  640, 1280,  true, 16, sizeof (Test69_record_array) / sizeof (Test69_record_array[0]), Test69_record_array },
    { 70,  40,  640, 1280,  true, 16, sizeof (Test70_record_array) / sizeof (Test70_record_array[0]), Test70_record_array }
}; // TestRptDatabaseArray[]

// ---------------------------------------------------------------------------

static void
GenerateCaptureFailExpectData (const IntS TestNumber, DigitalPackedFailsStruct &ExpectData)
{
    //    struct DigitalPackedFailsStruct       /** Pattern fail result data. */
    //    {
    //        UnsignedM1D Data;           /**< Packed data representing the specified pins and cycles. */                                                                                                                
    //        UnsignedM DataWordSize;     /**< A number of UnsignedS values representing one data element.
    //                                         The total length of the data will be equal to this value 
    //                                         times the number of elements (pins or cycles). */    
    //        UnsignedM CycleCount;       /**< Number of cycles captured */                                                                                                                                              
    //        UnsignedM1D FailCycles;     /**< Cycle counts of each fail location of the data in the same 
    //                                         order. */
    //    };
    if (RunTime.ConnectedToTester () == false) {
        // on simulation, not tester hardware
        return;
    } // if (RunTime.ConnectedToTester () == false)
    int data_index = -1;
    int num_expect_data = sizeof (CaptureFailExpectDataArray)/sizeof(CaptureFailExpectDataArray[0]);
    for (int ii = 0; ii < num_expect_data; ii++) {
        if (CaptureFailExpectDataArray[ii].TestNumber == (int)TestNumber) {
            data_index = ii;
            break; // Found the data for TestNumber
        } // if (CaptureFailExpectDataArray[ii].TestNumber == (int)TestNumber)
    } // for (int ii = 0; ...)
    if ((data_index >= 0) && (data_index < num_expect_data)) {
        ExpectData.DataWordSize = CaptureFailExpectDataArray[data_index].DataWordSize;
        ExpectData.Data.Resize (CaptureFailExpectDataArray[data_index].NumDataSize, SV_CONTENT_LOSE);
        for (int ii = 0; ii < CaptureFailExpectDataArray[data_index].NumDataSize; ii++) {
            ExpectData.Data.SetValue (ii, CaptureFailExpectDataArray[data_index].DataArrayPtr[ii]);
        } // for (int ii = 0; ...)
        ExpectData.CycleCount = CaptureFailExpectDataArray[data_index].NumCycleCounts;
        ExpectData.FailCycles.Resize (CaptureFailExpectDataArray[data_index].NumCycleCounts, SV_CONTENT_LOSE);
        for (int ii = 0; ii < CaptureFailExpectDataArray[data_index].NumCycleCounts; ii++) {
            ExpectData.FailCycles.SetValue (ii, CaptureFailExpectDataArray[data_index].CycleArrayPtr[ii]);
        } // for (int ii = 0; ...)
    } // if ((data_index >= 0) && ...)
    else {
        int rpt_data_index = -1;
        int num_rpt_expect_data = sizeof (TestRptDatabaseArray)/sizeof(TestRptDatabaseArray[0]);
        for (int ii = 0; ii < num_rpt_expect_data; ii++) {
            if (TestRptDatabaseArray[ii].TestNumber == (int)TestNumber) {
                rpt_data_index = ii;
                break; // Found the data for TestNumber
            } // if (TestRptDatabaseArray[ii].TestNumber == (int)TestNumber)
        } // for (int ii = 0; ...)
        if ((rpt_data_index >= 0) && (rpt_data_index < num_rpt_expect_data)) {
            if (TestRptDatabaseArray[rpt_data_index].PackByPin == false) {
                std::vector<int> CycleIndex (TestRptDatabaseArray[rpt_data_index].NumCycleCounts, 0);
                int new_cycle_index = 0;
                ExpectData.DataWordSize = TestRptDatabaseArray[rpt_data_index].DataWordSize;
                ExpectData.Data.Resize (TestRptDatabaseArray[rpt_data_index].DataArraySize, SV_CONTENT_LOSE);
                ExpectData.CycleCount = TestRptDatabaseArray[rpt_data_index].NumCycleCounts;
                ExpectData.FailCycles.Resize (TestRptDatabaseArray[rpt_data_index].NumCycleCounts, SV_CONTENT_LOSE);
                for (int rec_index = 0; rec_index < TestRptDatabaseArray[rpt_data_index].num_capture_fail_rpt_data_record; rec_index++) {
                    capture_fail_rpt_data_record *rpt_record = TestRptDatabaseArray[rpt_data_index].record_array[rec_index];
                    if (rpt_record != NULL) {
                        int start_pin = rpt_record -> StartPinIndex;
                        int stop_pin = rpt_record -> StopPinIndex;
                        int pin_incr = rpt_record -> PinIncrement;
                        int start_fail_cycle_count = rpt_record -> StartFailCycleCount;
                        int stop_fail_cycle_count = rpt_record -> StopFailCycleCount;
                        for (int cnt = start_fail_cycle_count; cnt <= stop_fail_cycle_count; cnt++) {
                            // Find the location of cnt in ExpectData.CycleCount
                            int cnt_index = -1;
                            int num_cycle_entries = CycleIndex.size ();
                            for (int jj = 0; jj < num_cycle_entries; jj++) {
                                if (CycleIndex[jj] == cnt) {
                                    cnt_index = jj;
                                    break; // out of for (int jj = 0; ...) loop
                                } // if (CycleIndex[jj] == cnt)
                            } // for (int jj = 0; ...)
                            if (cnt_index == -1) {
                                cnt_index = new_cycle_index++;
                                CycleIndex[cnt_index] = cnt;
                                ExpectData.FailCycles.SetValue (cnt_index, cnt);
                            } // if (cnt_index == -1)
                            unsigned int pin_value = 0;
                            for (int pin_index = start_pin; pin_index <= stop_pin; pin_index += pin_incr) {
                                pin_value |= (0x80000000 >> pin_index);
                            } // for (int pin_index = start_pin; ...)
                            ExpectData.Data.SetValue (cnt_index, pin_value);
                        } // for (int cnt = start_fail_cycle_count; ...)
                    } // if (rpt_record != NULL)
                } // for (int ii = 0; ...)
            } // if (TestRptDatabaseArray[rpt_data_index].PackByPin == false)
            else {
                std::vector<int> CycleIndex (TestRptDatabaseArray[rpt_data_index].NumCycleCounts, 0);
                int new_cycle_index = 0;
                ExpectData.DataWordSize = TestRptDatabaseArray[rpt_data_index].DataWordSize;
                ExpectData.Data.Resize (TestRptDatabaseArray[rpt_data_index].DataArraySize, SV_CONTENT_LOSE);
                ExpectData.CycleCount = TestRptDatabaseArray[rpt_data_index].NumCycleCounts;
                ExpectData.FailCycles.Resize (TestRptDatabaseArray[rpt_data_index].NumCycleCounts, SV_CONTENT_LOSE);
                for (int rec_index = 0; rec_index < TestRptDatabaseArray[rpt_data_index].num_capture_fail_rpt_data_record; rec_index++) {
                    capture_fail_rpt_data_record *rpt_record = TestRptDatabaseArray[rpt_data_index].record_array[rec_index];
                    if (rpt_record != NULL) {
                        int start_pin = rpt_record -> StartPinIndex;
                        int stop_pin = rpt_record -> StopPinIndex;
                        int pin_incr = rpt_record -> PinIncrement;
                        int start_fail_cycle_count = rpt_record -> StartFailCycleCount;
                        int stop_fail_cycle_count = rpt_record -> StopFailCycleCount;
                        for (int cnt = start_fail_cycle_count; cnt <= stop_fail_cycle_count; cnt++) {
                            // Find the location of cnt in ExpectData.CycleCount
                            int cnt_index = -1;
                            int num_cycle_entries = CycleIndex.size ();
                            for (int jj = 0; jj < num_cycle_entries; jj++) {
                                if (CycleIndex[jj] == cnt) {
                                    cnt_index = jj;
                                    break; // out of for (int jj = 0; ...) loop
                                } // if (CycleIndex[jj] == cnt)
                            } // for (int jj = 0; ...)
                            if (cnt_index == -1) {
                                cnt_index = new_cycle_index++;
                                CycleIndex[cnt_index] = cnt;
                                ExpectData.FailCycles.SetValue (cnt_index, cnt);
                            } // if (cnt_index == -1)
                            for (int pin_index = start_pin; pin_index <= stop_pin; pin_index += pin_incr) {
                                unsigned int pin_cycle_value = (0x80000000 >> (cnt_index % 32));
                                int data_index = pin_index * TestRptDatabaseArray[rpt_data_index].DataWordSize + (cnt_index / 32);
                                UnsignedM IndexData = ExpectData.Data[data_index];
                                IndexData |= pin_cycle_value;
                                ExpectData.Data.SetValue (data_index, IndexData);
                            } // for (int pin_index = start_pin; ...)
                        } // for (int cnt = start_fail_cycle_count; ...)
                    } // if (rpt_record != NULL)
                } // for (int ii = 0; ...)
            } // else part of if (TestRptDatabaseArray[rpt_data_index].PackByPin == false)
        } // if ((rpt_data_index >= 0) && ...)
    } // else part of if ((data_index >= 0) && ...)
} // GenerateCaptureFailExpectData ()

// ---------------------------------------------------------------------------

int CATest1FailDataArray   [] = { 0x55550000, 0xaaaa0000, 0x55550000 };
int CATest1FailDataLocArray[] = {          8,          10,        12 };
int CATest2FailDataArray   [] = { 0x00200000, 0x00880000, 0x00200000, 0x00880000, 0x00200000, 0x00880000, 0x00200000, 0x00880000, 0x00200000, 0x00880000, 0x00200000, 0x00880000, 0x00200000, 0x00880000, 0x00200000, 0x00880000 };
int CATest2FailDataLocArray[] = {          0,          2,          4,          6,          8,         10,         12,         14,         16,         18,         20,         22,         24,         26,         28,         30 };
// int CATest2FailDataLocArray[] = {          0,          4,          8,         12,         16,         20,         24,         28,         32,         36,         40,         44,         48,         52,         56,         60 };
int CATest3FailDataArray   [] = { 0xff000000 };
int CATest3FailDataLocArray[] = {         10 };
int CATest4FailDataArray   [] = { 0x00200000, 0x00200000, 0x00200000, 0x00200000, 0x00200000, 0x00200000, 0x00200000, 0x00200000 };
int CATest4FailDataLocArray[] = {          0,          2,          4,          6,          8,         10,         12,         14 };
// int CATest4FailDataLocArray[] = {          0,          4,          8,         12,         16,         20,         24,         28 };
int CATest5FailDataArray   [] = { 0xff000000, 0xff000000 };
int CATest5FailDataLocArray[] = {          8,         12 };
int CATest6FailDataArray   [] = { 0x00880000, 0x00880000, 0x00880000, 0x00880000, 0x00880000, 0x00880000, 0x00880000, 0x00880000 };
int CATest6FailDataLocArray[] = {          0,          2,          4,          6,          8,         10,         12,         14 };
// int CATest6FailDataLocArray[] = {          0,          4,          8,         12,         16,         20,         24,         28 };
int CATest7FailDataArray   [] = { 0x68000000, 0x94000000, 0x68000000 };
int CATest7FailDataLocArray[] = {          8,         10,         12 };
int CATest8FailDataArray   [] = { 0x00200000, 0x00880000, 0x00880000, 0x00200000, 0x00880000, 0x00200000 };
int CATest8FailDataLocArray[] = {          0,          2,          4,          6,          8,         10 };
// int CATest8FailDataLocArray[] = {          0,          4,          8,         12,         16,         20 };
int CATest9FailDataArray   [] = { 
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, // pin 0 fail every 6th cycle
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820,
                                 0x82082082, 0x08208208, 0x20820820, 0x82082000,
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410,  // pin 1
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 
				 0x41041041, 0x04104104, 0x10410410, 0x41041000,  
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208, // pin 3
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082, 0x08208208,
				 0x20820820, 0x82082082, 0x08208208, 0x20820800, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104,  // pin 4
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041, 0x04104104, 
				 0x10410410, 0x41041041, 0x04104104, 0x10410400, 
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,  // pin 5
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208208, 0x20820820, 0x82082082,
				 0x08208208, 0x20820820, 0x82082082, 0x08208200, 
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,  // pin 6
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104104, 0x10410410, 0x41041041,
				 0x04104104, 0x10410410, 0x41041041, 0x04104100 
                                 };
int CATest9FailDataLocArray[] = {   0,
                                   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  
				   11,  12,  13,  14,  15, 16,  17,  18,  19,  20,
				   21,  22,  23,  24,  25, 26,  27,  28,  29,  30,
                                   31,  32,  33,   34,  35, 36,  37,  38,  39,  40,  
				   41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  
				   51,  52,  53,  54,  55,  56,  57,  58,  59,  60,
                                   61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  
				   71,  72,  73,  74,  75,  76,  77,  78,  79,  80,
				   81,  82,  83,  84,  85,  86,  87,  88,  89,  90,
                                   91,  92,  93,  94,  95,  96,  97,  98,  99, 100, 
				  101, 102, 103, 104, 105, 106, 107, 108, 109, 110,
				  111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 
				  121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 
				  131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 
				  141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 
				  151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 
				  161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 
				  171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 
				  181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 
				  191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 
				  201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 
				  211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 
				  221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 
				  231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 
				  241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 
				  251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 
				  261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 
				  271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 
				  281, 282, 283, 284, 285, 286, 287, 288, 289, 290,
				  291, 292, 293, 294, 295, 296, 297, 298, 299, 300, 
				  301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 
				  311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 
				  321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 
				  331, 332, 333, 334, 335, 336, 337, 338, 339, 340, 
				  341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 
				  351, 352, 353, 354, 355, 356, 357, 358, 359, 360, 
				  361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 
				  371, 372, 373, 374, 375, 376, 377, 378, 379, 380, 
				  381, 382, 383, 384, 385, 386, 387, 388, 389, 390, 
				  391, 392, 393, 394, 395, 396, 397, 398, 399, 400, 
				  401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 
				  411, 412, 413, 414, 415, 416, 417, 418, 419, 420, 
				  421, 422, 423, 424, 425, 426, 427, 428, 429, 430, 
				  431, 432, 433, 434, 435, 436, 437, 438, 439, 440, 
				  441, 442, 443, 444, 445, 446, 447, 448, 449, 450, 
				  451, 452, 453, 454, 455, 456, 457, 458, 459, 460, 
				  461, 462, 463, 464, 465, 466, 467, 468, 469, 470, 
				  471, 472, 473, 474, 475, 476, 477, 478, 479, 480, 
				  481, 482, 483, 484, 485, 486, 487, 488, 489, 490, 
				  491, 492, 493, 494, 495, 496, 497, 498, 499, 500, 
				  501, 502, 503, 504, 505, 506, 507, 508, 509, 510, 
				  511, 512, 513, 514, 515, 516, 517, 518, 519, 520, 
				  521, 522, 523, 524, 525, 526, 527, 528, 529, 530, 
				  531, 532, 533, 534, 535, 536, 537, 538, 539, 540, 
				  541, 542, 543, 544, 545, 546, 547, 548, 549, 550, 
				  551, 552, 553, 554, 555, 556, 557, 558, 559, 560, 
				  561, 562, 563
			       };
struct capture_all_data_struct {
    int TestNumber;
    int DataWordSize;
    int NumCycleCounts;
    int DataArraySize;
    int NumFailDataSize;
    int *FailDataArrayPtr;
    int *FailDataLocArrayPtr;
   } CaptureAllExpectDataArray[] = {
     {  1, 1,  60,  60, sizeof(CATest1FailDataArray)/sizeof(CATest1FailDataArray[0]), CATest1FailDataArray, CATest1FailDataLocArray },
     {  2, 2,  60,  32, sizeof(CATest2FailDataArray)/sizeof(CATest2FailDataArray[0]), CATest2FailDataArray, CATest2FailDataLocArray },
     {  3, 1,  60,  60, sizeof(CATest3FailDataArray)/sizeof(CATest3FailDataArray[0]), CATest3FailDataArray, CATest3FailDataLocArray },
     {  4, 2,  60,  16, sizeof(CATest4FailDataArray)/sizeof(CATest4FailDataArray[0]), CATest4FailDataArray, CATest4FailDataLocArray },
     {  5, 1,  60,  60, sizeof(CATest5FailDataArray)/sizeof(CATest5FailDataArray[0]), CATest5FailDataArray, CATest5FailDataLocArray },
     {  6, 2,  60,  16, sizeof(CATest6FailDataArray)/sizeof(CATest6FailDataArray[0]), CATest6FailDataArray, CATest6FailDataLocArray },
     {  7, 1,  60,  60, sizeof(CATest7FailDataArray)/sizeof(CATest7FailDataArray[0]), CATest7FailDataArray, CATest7FailDataLocArray },
     {  8, 2,  60,  12, sizeof(CATest8FailDataArray)/sizeof(CATest8FailDataArray[0]), CATest8FailDataArray, CATest8FailDataLocArray },
     { 11, 1,  60,  60, sizeof(CATest1FailDataArray)/sizeof(CATest1FailDataArray[0]), CATest1FailDataArray, CATest1FailDataLocArray },
     { 12, 2,  60,  32, sizeof(CATest2FailDataArray)/sizeof(CATest2FailDataArray[0]), CATest2FailDataArray, CATest2FailDataLocArray },
     { 13, 1,  60,  60, sizeof(CATest3FailDataArray)/sizeof(CATest3FailDataArray[0]), CATest3FailDataArray, CATest3FailDataLocArray },
     { 14, 2,  60,  16, sizeof(CATest4FailDataArray)/sizeof(CATest4FailDataArray[0]), CATest4FailDataArray, CATest4FailDataLocArray },
     { 15, 1,  60,  60, sizeof(CATest5FailDataArray)/sizeof(CATest5FailDataArray[0]), CATest5FailDataArray, CATest5FailDataLocArray },
     { 16, 2,  60,  16, sizeof(CATest6FailDataArray)/sizeof(CATest6FailDataArray[0]), CATest6FailDataArray, CATest6FailDataLocArray },
     { 17, 1,  60,  60, sizeof(CATest7FailDataArray)/sizeof(CATest7FailDataArray[0]), CATest7FailDataArray, CATest7FailDataLocArray },
     { 18, 2,  60,  12, sizeof(CATest8FailDataArray)/sizeof(CATest8FailDataArray[0]), CATest8FailDataArray, CATest8FailDataLocArray },
     { 19,94,3000, 564, sizeof(CATest9FailDataArray)/sizeof(CATest9FailDataArray[0]), CATest9FailDataArray, CATest9FailDataLocArray }
   }; // CaptureAllExpectDataArray[]
                            
    // ---------------------------------------------------------------------------
    
static void
GenerateCaptureAllExpectData (const IntS TestNumber, DigitalPackedFailsStruct &ExpectData)
{
//    struct DigitalPackedFailsStruct       /** Pattern fail result data. */
//    {
//        UnsignedM1D Data;           /**< Packed data representing the specified pins and cycles. */                                                                                                                
//        UnsignedM DataWordSize;     /**< A number of UnsignedS values representing one data element.
//                                         The total length of the data will be equal to this value 
//                                         times the number of elements (pins or cycles). */    
//        UnsignedM CycleCount;       /**< Number of cycles captured */                                                                                                                                              
//        UnsignedM1D FailCycles;     /**< Cycle counts of each fail location of the data in the same 
//                                         order. */
//    };
    if (RunTime.ConnectedToTester () == false) {
        // on simulation, not tester hardware
        return;
    } // if (RunTime.ConnectedToTester () == false)
    int data_index = -1;
    int num_expect_data = sizeof (CaptureAllExpectDataArray)/sizeof(CaptureAllExpectDataArray[0]);
    for (int ii = 0; ii < num_expect_data; ii++) {
        if (CaptureAllExpectDataArray[ii].TestNumber == (int)TestNumber) {
            data_index = ii;
            break; // Found the data for TestNumber
        } // if (aptureFailExpectData[ii].TestNumber == (int)TestNumber)
    } // for (int ii = 0; ...)
    if ((data_index >= 0) && (data_index < num_expect_data)) {
        ExpectData.DataWordSize = CaptureAllExpectDataArray[data_index].DataWordSize;
        ExpectData.CycleCount = CaptureAllExpectDataArray[data_index].NumCycleCounts;
	ExpectData.Data.Resize (CaptureAllExpectDataArray[data_index].DataArraySize, 0, SV_CONTENT_LOSE);
        for (int ii = 0; ii < CaptureAllExpectDataArray[data_index].NumFailDataSize; ii++) {
           ExpectData.Data.SetValue (CaptureAllExpectDataArray[data_index].FailDataLocArrayPtr[ii], CaptureAllExpectDataArray[data_index].FailDataArrayPtr[ii]);
        } // for (int ii = 0; ...)
    } // if ((data_index >= 0) && ...)
} // GenerateCaptureAllExpectData ()

// ---------------------------------------------------------------------------

static void
GenerateCaptureSelectedExpectData (const IntS TestNumber, DigitalPackedFailsStruct &ExpectData)
{
//    struct DigitalPackedFailsStruct       /** Pattern fail result data. */
//    {
//        UnsignedM1D Data;           /**< Packed data representing the specified pins and cycles. */                                                                                                                
//        UnsignedM DataWordSize;     /**< A number of UnsignedS values representing one data element.
//                                         The total length of the data will be equal to this value 
//                                         times the number of elements (pins or cycles). */    
//        UnsignedM CycleCount;       /**< Number of cycles captured */                                                                                                                                              
//        UnsignedM1D FailCycles;     /**< Cycle counts of each fail location of the data in the same 
//                                         order. */
//    };
    if (RunTime.ConnectedToTester () == false) {
        // on simulation, not tester hardware
        return;
    } // if (RunTime.ConnectedToTester () == false)
    // Not supported / implemented yet
} // GenerateCaptureSelectedExpectData ()

// ---------------------------------------------------------------------------

static bool BinInitialized = false;

static TMResultM
CompareDigitalPackedFailsStruct (const DigitalPackedFailsStruct &ActualData, const DigitalPackedFailsStruct &ExpectData, StringS FailBin)
{
//    struct DigitalPackedFailsStruct       /** Pattern fail result data. */
//    {
//        UnsignedM1D Data;           /**< Packed data representing the specified pins and cycles. */                                                                                                                
//        UnsignedM DataWordSize;     /**< A number of UnsignedS values representing one data element.
//                                         The total length of the data will be equal to this value 
//                                         times the number of elements (pins or cycles). */    
//        UnsignedM CycleCount;       /**< Number of cycles captured */                                                                                                                                              
//        UnsignedM1D FailCycles;     /**< Cycle counts of each fail location of the data in the same 
//    };
    TMResultM return_result = TM_PASS;
    IntM PassVal = (int)TM_PASS;
    for (SiteIter site_iter = ActiveSites.Begin (); !site_iter.End (); ++site_iter) {
        const UnsignedS1D actualdata_data         = (ActualData.Data         != UTL_VOID) ? ActualData.Data[*site_iter]         : (const UnsignedS1D)UTL_VOID;
        const UnsignedS   actualdata_datawordsize = (ActualData.DataWordSize != UTL_VOID) ? ActualData.DataWordSize[*site_iter] : (const UnsignedS  )UTL_VOID;
        const UnsignedS   actualdata_cyclecount   = (ActualData.CycleCount   != UTL_VOID) ? ActualData.CycleCount[*site_iter]   : (const UnsignedS  )UTL_VOID;
        const UnsignedS1D actualdata_failcycles   = (ActualData.FailCycles   != UTL_VOID) ? ActualData.FailCycles[*site_iter]   : (const UnsignedS1D)UTL_VOID;
        const UnsignedS1D expectdata_data         = (ExpectData.Data         != UTL_VOID) ? ExpectData.Data[*site_iter]         : (const UnsignedS1D)UTL_VOID;
        const UnsignedS   expectdata_datawordsize = (ExpectData.DataWordSize != UTL_VOID) ? ExpectData.DataWordSize[*site_iter] : (const UnsignedS  )UTL_VOID;
        const UnsignedS   expectdata_cyclecount   = (ExpectData.CycleCount   != UTL_VOID) ? ExpectData.CycleCount[*site_iter]   : (const UnsignedS  )UTL_VOID;
        const UnsignedS1D expectdata_failcycles   = (ExpectData.FailCycles   != UTL_VOID) ? ExpectData.FailCycles[*site_iter]   : (const UnsignedS1D)UTL_VOID;
        if (((actualdata_datawordsize != UTL_VOID) || (expectdata_datawordsize != UTL_VOID)) && (actualdata_datawordsize != expectdata_datawordsize)) {
            return_result[*site_iter] = TM_FAIL;
            continue; // with next site
        } // if (((actualdata_datawordsize != UTL_VOID) || ...))
        if (((actualdata_cyclecount != UTL_VOID) || (expectdata_cyclecount != UTL_VOID)) && (actualdata_cyclecount != expectdata_cyclecount)) {
            return_result[*site_iter] = TM_FAIL;
            continue; // with next site
        } // if (((actualdata_cyclecount != UTL_VOID) || ...))
        if (((actualdata_data != UTL_VOID) || (expectdata_data != UTL_VOID)) && (actualdata_data != expectdata_data)) {
            return_result[*site_iter] = TM_FAIL;
            continue; // with next site
        } // if (((actualdata_data != UTL_VOID) || ...))
        if (((actualdata_failcycles != UTL_VOID) || (expectdata_failcycles != UTL_VOID)) && (actualdata_failcycles != expectdata_failcycles)) {
            return_result[*site_iter] = TM_FAIL;
            continue; // with next site
        } // if (((actualdata_failcycles != UTL_VOID) || ...))
    } // for (SiteIter site_iter = ActiveSites.Begin (); ...)
    if (BinInitialized == false) {
	DLOG.Value(IntM((int)TM_FAIL), PassVal, PassVal, UTL_VOID, UTL_VOID, "TestPass");
	BinInitialized = true;
    }
    if (FailBin.Valid()) {
//	IntM FV((int)TM_PASS);
//	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
//	    if (return_result[*s1] != TM_PASS)
//		FV[*s1] = (int)TM_FAIL;
//	DLOG.Value(FV, PassVal, PassVal, UTL_VOID, UTL_VOID, FailBin);
	DLOG.Value((IntM)return_result, PassVal, PassVal, UTL_VOID, UTL_VOID, FailBin);
    }
    return (return_result);
} // CompareDigitalPackedFailsStruct ()

// ---------------------------------------------------------------------------

TMResultM
SetDigitalLevels (StringS TestName, PinML Pins, PinML ForceLowPins, PinML ForceHighPins, FloatM Vil, FloatM Vih, FloatM Vol, FloatM Voh, FloatM Vref, FloatM Iol, FloatM Ioh)
{
    TMResultM test_result = TM_PASS;

    DIGITAL.SetVihVil (Pins, Vih, Vil);
    DIGITAL.SetVohVol (Pins, Voh, Vol);
    DIGITAL.SetVref (Pins, Vref);
    DIGITAL.SetIol (Pins, Iol);
    DIGITAL.SetIoh (Pins, Ioh); 

    if (ForceLowPins != UTL_VOID) {
        DIGITAL.SetVol (ForceLowPins, Vil - 1);
    } // if (ForceLowPins != UTL_VOID)
    if (ForceHighPins != UTL_VOID) {
        DIGITAL.SetVoh (ForceHighPins, Vih  + 1);
    } // if (ForceHighPins != UTL_VOID)

    static const char *BPName = "AfterLevels";
    if ((RunTime.BreakpointActive (BPName)) || (OtherDebugBreakPoint == true)) {
        StringS UserStr = "After SetDigitalLevels";
        EV_BreakPoint (UserStr);  // RunTime.Breakpoint (BPName, UserStr);
    } // if (RunTime.BreakpointActive (BPName))
    return test_result;
} // SetDigitalLevels ()

// ---------------------------------------------------------------------------

TMResultM
CheckCaptureFails (const IntS TestNumber, const StringS TestName, const PinML Pins, const StringS BurstName, const UnsignedS MaxExec, const DigitalPackModeS PackMode, const UnsignedS StartCycle, const UnsignedS MaxFailsCycles, const BoolS DebugPrint) 
{
    TMResultM test_result = TM_PASS;

    // Collect the ActualData
    DigitalPackedFailsStruct ActualData;
    ActualData = DIGITAL.CaptureFailCycles (Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles);
    if (DebugPrint == true) {
        PrintDigitalPackedFailsStruct (TestName + " - Test# " + TestNumber, ActualData);
    } // if (DebugPrint == true)

    // Generate the ExpectData
    DigitalPackedFailsStruct ExpectData;
    GenerateCaptureFailExpectData (TestNumber, ExpectData);
    if (DebugPrint == true) {
        PrintDigitalPackedFailsStruct (TestName + " - Expect, Test# " + TestNumber, ExpectData);
    } // if (DebugPrint == true)

    // Compare the ActualData with ExpectData to make pass/fail decision
    test_result = CompareDigitalPackedFailsStruct (ActualData, ExpectData, "Fail_CapFail");

    // Breakpoint (if enabled)
    static const char *BPName = "AfterCaptureFailCycles";
    if ((RunTime.BreakpointActive (BPName)) || (CaptureFailDebugBreakPoint == true)) {
        UnsignedM1D ActualData_Data         = ActualData.Data;
        UnsignedM   ActualData_DataWordSize = ActualData.DataWordSize;
        UnsignedM   ActualData_CycleCount   = ActualData.CycleCount;
        UnsignedM1D ActualData_FailCycles   = ActualData.FailCycles;
        StringS UserStr = "AfterCaptureFailCycles () : " + TestName + ", Test# " + TestNumber + "\nResult: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin (); !s1.End (); ++s1) {
            char buff[8192];
            if (cnt++ > 0) {
                UserStr += ", ";
            } // if (cnt++ > 0)
            sprintf(buff, "SITE_%d = %s", *s1, (test_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        } // for (SiteIter s1 = ActiveSites.Begin (); ...)
        UserStr += "\n";
        EV_BreakPoint (UserStr);  // RunTime.Breakpoint (BPName, UserStr);
    } // if (RunTime.BreakpointActive (BPName))

    return (test_result);
} // CheckCaptureFails ()

// ---------------------------------------------------------------------------

TMResultM
CheckCaptureAll (const IntS TestNumber, const StringS TestName, const PinML Pins, const StringS BurstName, const UnsignedS MaxExec, const DigitalPackModeS PackMode, const UnsignedS StartCycle, const UnsignedS MaxFailsCycles, const BoolS DebugPrint) 
{
    TMResultM test_result = TM_PASS;

    // Collect the ActualData
    DigitalPackedFailsStruct ActualData;
    ActualData = DIGITAL.CaptureAllCycles (Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles);
    if (DebugPrint == true) {
        PrintDigitalPackedFailsStruct (TestName + " - Test# " + TestNumber, ActualData);
    } // if (DebugPrint == true)

    // Generate the ExpectData
    DigitalPackedFailsStruct ExpectData;
    GenerateCaptureAllExpectData (TestNumber, ExpectData);
    if (DebugPrint == true) {
        PrintDigitalPackedFailsStruct (TestName + " - Expect, Test# " + TestNumber, ExpectData);
    } // if (DebugPrint == true)

    // Compare the ActualData with ExpectData to make pass/fail decision
    test_result = CompareDigitalPackedFailsStruct (ActualData, ExpectData, "Fail_CapAll");

    // Breakpoint (if enabled)
    static const char *BPName = "AfterCaptureAllCycles";
    if ((RunTime.BreakpointActive (BPName)) || (CaptureAllDebugBreakPoint == true)) {
        UnsignedM1D ActualData_Data         = ActualData.Data;
        UnsignedM   ActualData_DataWordSize = ActualData.DataWordSize;
        UnsignedM   ActualData_CycleCount   = ActualData.CycleCount;
        UnsignedM1D ActualData_FailCycles   = ActualData.FailCycles;
        StringS UserStr = "AfterCaptureAllCycles () : " + TestName + ", Test# " + TestNumber + "\nResult: ";
        int cnt = 0;
        for (SiteIter s1 = ActiveSites.Begin (); !s1.End (); ++s1) {
            char buff[8192];
            if (cnt++ > 0) {
                UserStr += ", ";
            } // if (cnt++ > 0)
            sprintf(buff, "SITE_%d = %s", *s1, (test_result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
            UserStr += buff;
        } // for (SiteIter s1 = ActiveSites.Begin (); ...)
        UserStr += "\n";
        EV_BreakPoint (UserStr);  // RunTime.Breakpoint (BPName, UserStr);
    } // if (RunTime.BreakpointActive (BPName))

    return (test_result);
} // CheckCaptureAll ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

TEST (XSTestCaptureFailCycles_MSDI)
{
        std::cout << "- Start of XSTestCaptureFailCycles_MSDI () -" << endl;

    BinInitialized = false;

    UnitTestSetupObjects setupObjects("Test_CapFail__0", "DCMask", "Mask1", "FuncLevels", "MSDICaptureFail1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        // Connect the DUT
        PinML AllPins = "AllPins";
        DIGITAL.Connect (AllPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetVihVil (AllPins, 3, 0);
        DIGITAL.SetVohVol (AllPins, 2, 1);
        DIGITAL.SetVref (AllPins, 1.5);
        DIGITAL.SetIol (AllPins, 4e-3);
        DIGITAL.SetIoh (AllPins, -4e-3); 

        //
        // Checking variations of DIGITAL.CaptureFailCycles ()
        //

        {
            // Pins=AllCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 1;
            StringS TestName = "CapFailTest1 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_1 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_1 == TM_PASS);
        }
        {
            // Pins=AllCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 2;
            StringS TestName = "CapFailTest2 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_2 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_2 == TM_PASS);
        }


        {
            // Pins=AllEvenCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 3;
            StringS TestName = "CapFailTest3 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_3 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_3 == TM_PASS);
        }

        {
            // Pins=AllEvenCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 4;
            StringS TestName = "CapFailTest4 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_4 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_4 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 5;
            StringS TestName = "CapFailTest5 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_5 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_5 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 6;
            StringS TestName = "CapFailTest6 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_6 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_6 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 7;
            StringS TestName = "CapFailTest7 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_7 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_7 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 8;
            StringS TestName = "CapFailTest8 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_8 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_8 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 11;
            StringS TestName = "CapFailTest11 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_11 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_11 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 12;
            StringS TestName = "CapFailTest12 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_12 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_12 == TM_PASS);
        }

        {
            // Pins=AllEvenCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 13;
            StringS TestName = "CapFailTest13 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_13 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_13 == TM_PASS);
        }

        {
            // Pins=AllEvenCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 14;
            StringS TestName = "CapFailTest14 - CaptureFailCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_14 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_14 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 15;
            StringS TestName = "CapFailTest15 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_15 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_15 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 16;
            StringS TestName = "CapFailTest16 - CaptureFailCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_16 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_16 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100
            IntS TestNumber = 17;
            StringS TestName = "CapFailTest17 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_17 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_17 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pattern=DPM, MaxExec=1, PACK=BY_PINS, Start=1, MaxCycles=100
            IntS TestNumber = 18;
            StringS TestName = "CapFailTest18 - CaptureFailCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_18 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_18 == TM_PASS);
        }
#if 0

	{
            // Pins=AllCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100; test is modeled after test #1, but uses the evX2 pattern
            IntS TestNumber = 101;
            StringS TestName = "CapFailTest101 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_CPM_evX2, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM_evX2.LabelMain";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_101 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_101 == TM_PASS);
	}

	{
            // Pins=AllCapturePins1, Pattern=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, MaxCycles=100; test is modeled after test #1, but uses the evX2 pattern
            IntS TestNumber = 102;
            StringS TestName = "CapFailTest102 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_CPM2_evX2, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM_evX2.LabelEvenOddFails";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_102 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_102 == TM_PASS);
        }
#endif
        if (CaptureFailRunGenericSimple == true) {

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=5000
            IntS TestNumber = 21;
            StringS TestName = "CapFailTest21 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 1, PACK_BY_CYCLE, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_21 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_21 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=2, PACK=BY_CYCLE, Start=1, Stop=5000
            IntS TestNumber = 22;
            StringS TestName = "CapFailTest22 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 2, PACK_BY_CYCLE, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 2;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_22 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_22 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=3, PACK=BY_CYCLE, Start=1, Stop=5000
            IntS TestNumber = 23;
            StringS TestName = "CapFailTest23 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 3, PACK_BY_CYCLE, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 3;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_23 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_23 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=4, PACK=BY_CYCLE, Start=1, Stop=5000
            IntS TestNumber = 24;
            StringS TestName = "CapFailTest24 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 4, PACK_BY_CYCLE, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 4;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_24 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_24 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=5, PACK=BY_CYCLE, Start=1, Stop=5000
            IntS TestNumber = 25;
            StringS TestName = "CapFailTest25 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 5, PACK_BY_CYCLE, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 5;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_25 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_25 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=6, PACK=BY_CYCLE, Start=1, Stop=5000
            IntS TestNumber = 26;
            StringS TestName = "CapFailTest26 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 6, PACK_BY_CYCLE, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 6;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_26 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_26 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=1, PACK=BY_PINS, Start=1, Stop=5000
            IntS TestNumber = 31;
            StringS TestName = "CapFailTest31 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 1, PACK_BY_PINS, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_31 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_31 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=2, PACK=BY_PINS, Start=1, Stop=5000
            IntS TestNumber = 32;
            StringS TestName = "CapFailTest32 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 2, PACK_BY_PINS, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 2;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_32 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_32 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=3, PACK=BY_PINS, Start=1, Stop=5000
            IntS TestNumber = 33;
            StringS TestName = "CapFailTest33 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 3, PACK_BY_PINS, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 3;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_33 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_33 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=4, PACK=BY_PINS, Start=1, Stop=5000
            IntS TestNumber = 34;
            StringS TestName = "CapFailTest34 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 4, PACK_BY_PINS, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 4;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_34 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_34 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=5, PACK=BY_PINS, Start=1, Stop=5000
            IntS TestNumber = 35;
            StringS TestName = "CapFailTest35 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 5, PACK_BY_PINS, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 5;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_35 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_35 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=6, PACK=BY_PINS, Start=1, Stop=5000
            IntS TestNumber = 36;
            StringS TestName = "CapFailTest36 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 6, PACK_BY_PINS, 1, 5000)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 6;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 5000;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_36 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_36 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*0, Stop=128*10
            IntS TestNumber = 41;
            StringS TestName = "CapFailTest41 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*0, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*0;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_41 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_41 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*1, Stop=128*10
            IntS TestNumber = 42;
            StringS TestName = "CapFailTest42 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*1, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*1;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_42 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_42 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*2, Stop=128*10
            IntS TestNumber = 43;
            StringS TestName = "CapFailTest44 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*2, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*2;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_43 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_43 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*3, Stop=128*10
            IntS TestNumber = 44;
            StringS TestName = "CapFailTest44 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*3, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*3;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_44 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_44 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*4, Stop=128*10
            IntS TestNumber = 45;
            StringS TestName = "CapFailTest45 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*4, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*4;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_45 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_45 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*5, Stop=128*10
            IntS TestNumber = 46;
            StringS TestName = "CapFailTest46 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*5, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*5;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_46 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_46 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*6, Stop=128*10
            IntS TestNumber = 47;
            StringS TestName = "CapFailTest47 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*6, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*6;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_47 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_47 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*7, Stop=128*10
            IntS TestNumber = 48;
            StringS TestName = "CapFailTest48 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*7, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*7;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_48 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_48 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*8, Stop=128*10
            IntS TestNumber = 49;
            StringS TestName = "CapFailTest49 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*8, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*8;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_49 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_49 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*9, Stop=128*10
            IntS TestNumber = 50;
            StringS TestName = "CapFailTest50 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*9, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*9;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_50 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_50 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*10, Stop=128*10
            IntS TestNumber = 51;
            StringS TestName = "CapFailTest51 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*10, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*10;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_51 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_51 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*11, Stop=128*10
            IntS TestNumber = 52;
            StringS TestName = "CapFailTest52 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*11, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*11;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_52 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_52 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*12, Stop=128*10
            IntS TestNumber = 53;
            StringS TestName = "CapFailTest53 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*12, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*12;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_53 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_53 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*13, Stop=128*10
            IntS TestNumber = 54;
            StringS TestName = "CapFailTest54 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*13, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*13;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_54 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_54 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*14, Stop=128*10
            IntS TestNumber = 55;
            StringS TestName = "CapFailTest55 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*14, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*14;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_55 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_55 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*15, Stop=128*10
            IntS TestNumber = 56;
            StringS TestName = "CapFailTest56 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*15, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*15;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_56 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_56 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*16, Stop=128*10
            IntS TestNumber = 57;
            StringS TestName = "CapFailTest57 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*16, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*16;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_57 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_57 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*17, Stop=128*10
            IntS TestNumber = 58;
            StringS TestName = "CapFailTest58 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*17, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*17;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_58 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_58 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*18, Stop=128*10
            IntS TestNumber = 59;
            StringS TestName = "CapFailTest59 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*18, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*18;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_59 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_59 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*19, Stop=128*10
            IntS TestNumber = 60;
            StringS TestName = "CapFailTest60 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*19, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*19;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_60 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_60 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*20, Stop=128*10
            IntS TestNumber = 61;
            StringS TestName = "CapFailTest61 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*20, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*20;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_61 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_61 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*21, Stop=128*10
            IntS TestNumber = 62;
            StringS TestName = "CapFailTest62 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*21, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*21;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_62 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_62 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*22, Stop=128*10
            IntS TestNumber = 63;
            StringS TestName = "CapFailTest63 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*22, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*22;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_63 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_63 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*23, Stop=128*10
            IntS TestNumber = 64;
            StringS TestName = "CapFailTest64 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*23, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*23;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_64 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_64 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*24, Stop=128*10
            IntS TestNumber = 65;
            StringS TestName = "CapFailTest65 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*24, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*24;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_65 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_65 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*25, Stop=128*10
            IntS TestNumber = 66;
            StringS TestName = "CapFailTest66 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*25, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*25;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_66 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_66 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*26, Stop=128*10
            IntS TestNumber = 67;
            StringS TestName = "CapFailTest67 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*26, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*26;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_67 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_67 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*27, Stop=128*10
            IntS TestNumber = 68;
            StringS TestName = "CapFailTest68 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*27, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*27;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_68 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_68 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*28, Stop=128*10
            IntS TestNumber = 69;
            StringS TestName = "CapFailTest69 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*28, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*28;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_69 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_69 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic_simple, MaxExec=7, PACK=BY_PINS, Start=129+128*29, Stop=128*10
            IntS TestNumber = 70;
            StringS TestName = "CapFailTest70 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic_simple, 7, PACK_BY_PINS, 129+128*29, 128*10)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic_simple";
            UnsignedS MaxExec = 7;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 129+128*29;
            UnsignedS MaxFailsCycles = 128*10;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_70 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_70 == TM_PASS);
        }

        } // if (CaptureFailRunGenericSimple == true)

        {
            // Pins=AllCapturePins1, Pat=Generic, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 90;
            StringS TestName = "CapFailTest90 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM.LabelPassing";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_90 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_90 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 91;
            StringS TestName = "CapFailTest91 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM.LabelPassing";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_91 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_91 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic, MaxExec=1, PACK=BY_CYCLE, Start=142, Stop=70
            IntS TestNumber = 92;
            StringS TestName = "CapFailTest92 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_CYCLE, 142, 70)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 142;
            UnsignedS MaxFailsCycles = 70;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_92 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_92 == TM_PASS);
            RunTime.Breakpoint("StopCF", "Stop");
        }

        {
            // Pins=AllCapturePins1, Pat=Generic, MaxExec=1, PACK=BY_PINS, Start=142, Stop=70
            IntS TestNumber = 93;
            StringS TestName = "CapFailTest93 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 1, PACK_BY_PINS, 142, 70)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 142;
            UnsignedS MaxFailsCycles = 70;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_93 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_93 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic, MaxExec=2, PACK=BY_CYCLE, Start=3521, Stop=100
            IntS TestNumber = 94;
            StringS TestName = "CapFailTest94 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 2, PACK_BY_CYCLE, 3521, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic";
            UnsignedS MaxExec = 2;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 3521;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_94 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_94 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=Generic, MaxExec=4, PACK=BY_PINS, Start=3521, Stop=100
            IntS TestNumber = 95;
            StringS TestName = "CapFailTest95 - CaptureFailCycles (AllCapturePins1, MFailCapturePins1_Generic, 4, PACK_BY_PINS, 3521, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_Generic";
            UnsignedS MaxExec = 4;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 3521;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureFailDebugPrint;
            TMResultM ResultsM_95 = CheckCaptureFails (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_95 == TM_PASS);
        }

        // Disconnect the DUT
        DIGITAL.Disconnect (AllPins, DIGITAL_DCL_TO_DUT);
    }

    if (OtherDebugPrint == true) {
        std::cout << "- End   of XSTestCaptureFailCycles_MSDI () -" << endl;
    } // if (OtherDebugPrint == true)
    if (OtherDelayAfterTest == true) {
        msecDelay (1000);
    } // if (OtherDelayAfterTest == true)
} // TEST (XSTestCaptureFailCycles_MSDI)

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------



TEST (XSTestCaptureAllCycles_MSDI)
{
        std::cout << "- Start of XSTestCaptureAllCycles_MSDI () -" << endl;

    UnitTestSetupObjects setupObjects("Test_CapAll__0", "DCMask", "Mask1", "FuncLevels", "MSDICaptureFail1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        // Connect the DUT
        PinML AllPins = "AllPins";
        DIGITAL.Connect (AllPins, DIGITAL_DCL_TO_DUT);

        //
        // Checking variations of DIGITAL.CaptureAllCycles ()
        //
        {
            // Pins=AllCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 1;
            StringS TestName = "CapAllTest1 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_1 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_1 == TM_PASS);
        }
        {
            // Pins=AllCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 2;
            StringS TestName = "CapAllTest2 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_2 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_2 == TM_PASS);
        }

        {
            // Pins=AllEvenCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 3;
            StringS TestName = "CapAllTest3 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_3 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_3 == TM_PASS);
        }

        {
            // Pins=AllEvenCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 4;
            StringS TestName = "CapAllTest4 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_4 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_4 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 5;
            StringS TestName = "CapAllTest5 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_5 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_5 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 6;
            StringS TestName = "CapAllTest6 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_6 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_6 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 7;
            StringS TestName = "CapAllTest7 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_7 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_7 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pat=CPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 8;
            StringS TestName = "CapAllTest8 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_CPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_CPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_8 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_8 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 11;
            StringS TestName = "CapAllTest11 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_11 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_11 == TM_PASS);
        }

        {
            // Pins=AllCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 12;
            StringS TestName = "CapAllTest12 - CaptureAllCycles (AllCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "AllCaptureFailPins1";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_12 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_12 == TM_PASS);
        }

        {
            // Pins=AllEvenCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 13;
            StringS TestName = "CapAllTest13 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_13 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_13 == TM_PASS);
        }

        {
            // Pins=AllEvenCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 14;
            StringS TestName = "CapAllTest14 - CaptureAllCycles (AllEvenCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P00+P02+P04+P06+P16+P18+P20+P22";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_14 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_14 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 15;
            StringS TestName = "CapAllTest15 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_15 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_15 == TM_PASS);
        }

        {
            // Pins=AllOddCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 16;
            StringS TestName = "CapAllTest16 - CaptureAllCycles (AllOddCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P01+P03+P05+P07+P17+P19+P21+P23";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_16 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_16 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_CYCLE, Start=1, Stop=100
            IntS TestNumber = 17;
            StringS TestName = "CapAllTest17 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_CYCLE, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_CYCLE;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_17 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_17 == TM_PASS);
        }

        {
            // Pins=RandomCapturePins1, Pat=DPM, MaxExec=1, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 18;
            StringS TestName = "CapAllTest18 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_DPM, 1, PACK_BY_PINS, 1, 100)";
            PinML Pins = "P04+P05+P17+P16+P23+P00";
            StringS BurstName = "MFailCapturePins1_DPM";
            UnsignedS MaxExec = 1;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 1;
            UnsignedS MaxFailsCycles = 100;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_18 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_18 == TM_PASS);
        }
#if 0
        {
 // need to fix infrastructure so SEGEN/XSEGF are set correctly

	   tr_write_int(SEGEN, 0, 0x10001, TR_SECURITY_CODE);
	   tr_write_int(XSEGF, 0, 0x10001, TR_SECURITY_CODE);

            // Pins=RandomCapturePins1, Pat=DPM, MaxExec=4, PACK=BY_PINS, Start=1, Stop=100
            IntS TestNumber = 19;
            StringS TestName = "CapAllTest19 - CaptureAllCycles (RandomCapturePins1, MFailCapturePins1_CPM_evX2, 4, PACK_BY_PINS, 3, 3000)";
            PinML Pins = "P00+P01+P02+P03+P04+P05";
            StringS BurstName = "MFailCapturePins1_CPM_evX2.Label3000Fails";
            UnsignedS MaxExec = 4;
            DigitalPackModeS PackMode = DIGITAL_PACK_BY_PINS;
            UnsignedS StartCycle = 3;
            UnsignedS MaxFailsCycles = 3000;
            BoolS DebugPrint = CaptureAllDebugPrint;
            TMResultM ResultsM_19 = CheckCaptureAll (TestNumber, TestName, Pins, BurstName, MaxExec, PackMode, StartCycle, MaxFailsCycles, DebugPrint);
            CHECK (ResultsM_19 == TM_PASS);
        }
#endif
//#endif

        // Disconnect the DUT
        DIGITAL.Disconnect (AllPins, DIGITAL_DCL_TO_DUT);
    }

    if (OtherDebugPrint == true) {
        std::cout << "- End of XSTestCaptureAllCycles_MSDI () -" << endl;
    } // if (OtherDebugPrint == true)
    if (OtherDelayAfterTest == true) {
        msecDelay (1000);
    } // if (OtherDelayAfterTest == true)
} // TEST (XSTestCaptureAllCycles_MSDI)

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

struct AliasFromTo {
    char Drive;
    char Compare;
    bool Pass;
    char FChar;
    char PChar;
} MSDIExpect[] = {
    { 'X', 'X', true, '.', '.' },
    { 'X', 'M', true, 'F', '~' },
    { 'X', 'V', false, 'V', '=' },
    { 'X', 'L', false, '*', '0' },
    { 'X', 'H', false, '-', '1' },
    { '0', 'X', true, '.', '.' },
    { '0', 'M', false, 'F', '~' },
    { '0', 'V', true, 'V', '=' },
    { '0', 'L', true, '*', '0' },
    { '0', 'H', false, '-', '1' },
    { '1', 'X', true, '.', '.' },
    { '1', 'M', false, 'F', '~' },
    { '1', 'V', true, 'V', 'V' },
    { '1', 'L', false, '*', '0' },
    { '1', 'H', true, '-', '1' }
};

static bool GetStat(char dr, char cp, char &dlchar)
{
    for (int ii = 0; ii < sizeof(MSDIExpect)/sizeof(MSDIExpect[0]); ii++) {
	if ((MSDIExpect[ii].Drive == dr) && (MSDIExpect[ii].Compare == cp)) {
	    dlchar = (MSDIExpect[ii].Pass) ? MSDIExpect[ii].PChar : MSDIExpect[ii].FChar;
	    return MSDIExpect[ii].Pass;
	}
    }
    dlchar = '.';
    return true;
}

static int CalculateExpectedFails(const char *PatName, std::vector<unsigned int> &Cycles, std::vector<unsigned int> &Vec, std::vector<unsigned int> &PinMask, std::vector<std::string> &DLStr, const std::map<int, int> &D2C)
{
    Cycles.clear();
    Vec.clear();
    PinMask.clear();
    DLStr.clear();
    if (PatName != NULL) {
	Pattern Pat(PatName);
	if (Pat.Valid()) {
	    int npins = 0;
	    for (std::map<int, int>::const_iterator it = D2C.begin(); it != D2C.end(); ++it) {
		if (it -> first >= npins)
		    npins = it -> first + 1;
		if (it -> second >= npins)
		    npins = it -> second + 1;
	    }
	    int nvecs = Pat.GetNumberOfVectors();
	    int nfails = 0;
	    int cycle = 1;
	    for (int vec = 0; vec < nvecs; vec++) {
	 	int rpt_val = 1;
		StringS UInst = Pat.GetMicroInstruction(vec);
		char ubuff[1024];
		strcpy(ubuff, (const char *)UInst);
		char *repeat = strstr(ubuff, "RPT");
		if (repeat != NULL) {
		    rpt_val = atoi(repeat + 4);
		}
		StringS VecStr = Pat.GetAliasData(vec);
		bool has_fail = false;
		unsigned int mask = 0;
		std::string dlstr(npins, '.');
		int bit = 0;
		for (std::map<int, int>::const_iterator it1 = D2C.begin(); it1 != D2C.end(); ++it1) {
		    int dr_index = it1 -> first;
		    int cp_index = it1 -> second;
		    if ((dr_index < VecStr.Length()) && (cp_index < VecStr.Length())) {
			char dlchar = '.';
		    	bool pass = GetStat(VecStr[dr_index], VecStr[cp_index], dlchar);
			dlstr[cp_index] = dlchar;
			if (pass == false) {
			    has_fail = true;
			    mask |= (1 << bit);
			}
		    	bit++;
		    }
		}
		for (int zz = 0; zz < rpt_val; zz++) {
		    if (has_fail) {
		    	Cycles.push_back(cycle);
			Vec.push_back(vec);
			PinMask.push_back(mask);
			DLStr.push_back(dlstr);
		    }
		    cycle++;
		}
	    }
	    return Cycles.size();
	}
    }
    return 0;
}

static std::string GetPFString(const std::string &ref, char pchar, char fchar)
{
    std::string str = ref;
    for (int ii = 0; ii < ref.size(); ii++) {
	switch(ref[ii]) {
	    case '~':
	    case '=':
	    case '0':
	    case '1':
		str[ii] = pchar;
		break;
	    case 'F':
	    case 'V':
	    case '*':
	    case '-':
		str[ii] = fchar;
		break;
	    default:
		break;
	}
    }
    return str;
}

static int GetMSMin(int original, const IntM &Nums)
{
    int val = original;
    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
	if ((Nums[*s1] != UTL_VOID) && (Nums[*s1] < val))
	    val = Nums[*s1];
    return val;
}

static void AdjustExpectedFails(std::vector<std::string> &DLStr, int numFailCycles)
{
// After re-working Capture Fails to use new mechanism, calculated data log differs from the actual.
// This function is for adjusting the old Expected to new.
//Here is deffernce:    
//  Cycle 6:   Dlog: ........11111111........111*1111  Expect: ................111*111111111111    
//   Dlog: ........11111111........111*1111  
// Expect: ................111*111111111111
    
//This mapping is to refer from the comments in the code.    
//        |    A   |    B   |    C   |    D   |
// Expect: ........ ........ 111*1111 11111111    
    
    int ii;
    int pos;
    for (ii = 0; ii < numFailCycles; ii++) {
		std::string origStr = DLStr[ii];
        for (pos = 8; pos < 16; pos++) //copy D to B
            DLStr[ii][pos] = origStr[pos + 16];
        for (pos = 24; pos < 32; pos++) //copy C to D
            DLStr[ii][pos] = origStr[pos - 8];
        for (pos = 16; pos < 24; pos++) //copy B to C
            DLStr[ii][pos] = origStr[pos - 8];
    }
}

TEST (XSTestDatalog_MSDI)
{
        std::cout << "- Start of XSTestDatalog_MSDI () -" << endl;

    BinInitialized = false;

    UnitTestSetupObjects setupObjects("Test_CapFail__0", "DCMask", "Mask1", "FuncLevels", "MSDICaptureFail1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        // Connect the DUT
        PinML AllPins = "AllPins";
        DIGITAL.Connect (AllPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetVihVil (AllPins, 3, 0);
        DIGITAL.SetVohVol (AllPins, 2, 1);
        DIGITAL.SetVref (AllPins, 1.5);
        DIGITAL.SetIol (AllPins, 4e-3);
        DIGITAL.SetIoh (AllPins, -4e-3); 

				// Calculate fail conditions
	std::vector<unsigned int> FCycles;
	std::vector<unsigned int> Vecs;
	std::vector<unsigned int> FPins;
	std::vector<std::string> DLStr;
	std::map<int, int> D2C;
	int ii;
	for (ii = 0; ii < 16; ii++)
	    D2C[ii] = ii + 16;
	int nfail_cycles = CalculateExpectedFails("MFailCapturePins1_Generic", FCycles, Vecs, FPins, DLStr, D2C);
    AdjustExpectedFails(DLStr, nfail_cycles);

	if (nfail_cycles > 1000) nfail_cycles = 1000;

	PatternSetup Setup("MSDICaptureFail1");
	Pattern Pat("MFailCapturePins1_Generic");
	CHECK(Pat.Valid());
	StringS EvoFile("MFailCapturePins1_Generic");

	double Time1 = ev_GetTime();
	TMResultM res = DIGITAL.TestPattern("MFailCapturePins1_Generic", false, TM_FAIL);
	double Time2 = ev_GetTime();
	fprintf(stdout, "Basic TestPattern took %sS\n", feng(Time2-Time1,0));
	if (RunTime.BreakpointActive ("DatalogBurst1"))
	     RunTime.Breakpoint("DatalogBurst1", "Stopped after basic pattern burst");
	

		// Test DIGITAL_COLLECT_PATTERN

	Time1 = ev_GetTime();
	res = DIGITAL.TestPattern("MFailCapturePins1_Generic", DigitalBurstModes(DIGITAL_COLLECT_PATTERN, nfail_cycles), true, TM_FAIL);
	Time2 = ev_GetTime();
	DigitalPatternInfoStruct Info = DIGITAL.GetPatternInfo();
  	DigitalPatternPinStruct PInfo = DIGITAL.GetPatternPinInfo();
	double Time3 = ev_GetTime();
	fprintf(stdout, "NFails = %8d : TestPattern took %sS, GetPatternInfo/GetPatternPinInfo took %sS\n", nfail_cycles, feng(Time2-Time1,0), feng(Time3-Time2,0));

	SITE first_site = UTL_SiteInfo::GetFirstActiveSite();
	int TotalFails = 0;
	if (RunTime.ConnectedToTester()) {
	    CHECK(Info.Mode == DIGITAL_COLLECT_PATTERN);
	    CHECK(Info.Setup == Setup);
	    CHECK(Info.Result == res);
	    CHECK(Info.NumRecords == nfail_cycles);
	    int fails_to_test = GetMSMin(nfail_cycles, Info.NumRecords);
	    if (fails_to_test < nfail_cycles)
		fprintf(stdout, "Test was supposed to return %d fails but it returned %d fails!!!\n", nfail_cycles, fails_to_test);
	    int first_evo_line = (Info.NumRecords[first_site] > 1) ? Info.SourceLine[first_site][0] : 0;
	    for (ii = 0; ii < fails_to_test; ii++) {
		if (Info.Count[ii] != FCycles[ii])
		    TotalFails++;
		CHECK(Info.Count[ii] == FCycles[ii]);
		if (Info.PatternObject[ii] != Pat)
		    TotalFails++;
		CHECK(Info.PatternObject[ii] == Pat);
		if (Info.VecOffset[ii] != Vecs[ii])
		    TotalFails++;
		CHECK(Info.VecOffset[ii] == Vecs[ii]);
		if (Info.SourceFile[ii] != EvoFile)
		    TotalFails++;
		CHECK(Info.SourceFile[ii] == EvoFile);
		if (Info.SourceLine[ii] < first_evo_line)
		    TotalFails++;
		CHECK(Info.SourceLine[ii] >= first_evo_line);
		if (Info.SourceLine[first_site][ii] > first_evo_line)
		    first_evo_line = Info.SourceLine[first_site][ii];		// Make sure it ascends

		if (TotalFails > 100)
		    break;
	    }
	}
// cj - inactive for now... this code errors out in simulation
//  else {
//      CHECK(Info.NumRecords == nfail_cycles);
//  }

		// Test DIGITAL_COLLECT_PIN_FAILS
//	if (nfail_cycles > 5) nfail_cycles = 5;

	Time1 = ev_GetTime();
	res = DIGITAL.TestPattern("MFailCapturePins1_Generic", DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, nfail_cycles), true, TM_FAIL);
	Time2 = ev_GetTime();
	Info = DIGITAL.GetPatternInfo();
  	PInfo = DIGITAL.GetPatternPinInfo();
	Time3 = ev_GetTime();
	fprintf(stdout, "NFails = %8d : TestPattern took %sS, GetPatternInfo/GetPatternPinInfo took %sS\n", nfail_cycles, feng(Time2-Time1,0), feng(Time3-Time2,0));

	if (RunTime.ConnectedToTester()) {
	    CHECK(Info.Mode == DIGITAL_COLLECT_PIN_FAILS);
	    CHECK(Info.Setup == Setup);
	    CHECK(Info.Result == res);
	    CHECK(Info.NumRecords == nfail_cycles);
	    int first_evo_line = (Info.NumRecords[first_site] > 1) ? Info.SourceLine[first_site][0] : 0;
	    for (ii = 0; ii < nfail_cycles; ii++) {
		CHECK(Info.Count[ii] == FCycles[ii]);
		if (Info.Count[ii] != FCycles[ii])
		    TotalFails++;
		CHECK(Info.PatternObject[ii] == Pat);
		if (Info.PatternObject[ii] != Pat)
		    TotalFails++;
		CHECK(Info.VecOffset[ii] == Vecs[ii]);
		if (Info.VecOffset[ii] != Vecs[ii])
		    TotalFails++;
		CHECK(Info.SourceFile[ii] == EvoFile);
		if (Info.SourceFile[ii] != EvoFile)
		    TotalFails++;
		CHECK(Info.SourceLine[ii] >= first_evo_line);
		if (Info.SourceLine[ii] < first_evo_line)
		    TotalFails++;

		if (Info.SourceLine[first_site][ii] > first_evo_line)
		    first_evo_line = Info.SourceLine[first_site][ii];		// Make sure it ascends

		if (TotalFails > 100)
		    break;
	    }
								// Test pin info
	    CHECK(PInfo.Pins == Setup.GetPatternPins());
	    CHECK(PInfo.NumRecords == nfail_cycles);
	    for (ii = 0; ii < nfail_cycles; ii++) {
		CHECK(PInfo.FailingPinsCount > 0);		// there should be failing pins for every fail cycle
		CHECK(PInfo.FailingPinsCount <= 16);		// pattern only has 16 output pins
		if ((PInfo.FailingPinsCount < 1) || (PInfo.FailingPinsCount > 16))
		    TotalFails++;
		for (int pi = 0; pi < 32; pi++) {
		    bool expect = (pi < 16) ? true : (FPins[ii] & (1 << (pi - 16))) ? false : true;
		    CHECK(PInfo.PinStatus[ii][pi] == expect);
		    if (PInfo.PinStatus[ii][pi] != expect)
		    	TotalFails++;
		}
//		StringS DlogStr;
//		std::string ExpectStr = GetPFString(DLStr[ii], '.', 'F');
//		PInfo.StuffPassFailString(DlogStr, first_site, ii, '.', 'F');
//		CHECK(DlogStr == ExpectStr.c_str());
//		if (DlogStr != ExpectStr.c_str())
//		    TotalFails++;
//		PInfo.StuffComplexString(DlogStr, first_site, ii);
//		cout << "Cycle " << ii << "    Dlog: " << DlogStr << "  Expect: " << DLStr[ii] << endl;
//		CHECK(DlogStr == DLStr[ii].c_str());
//		if (DlogStr != DLStr[ii].c_str())
//		    TotalFails++;

		if (TotalFails > 100)
		    break;
	    }

	}
// cj - inactive for now... this code errors out in simulation
//	else {
//	    CHECK(Info.NumRecords == nfail_cycles);
//	}

		// Test DIGITAL_COLLECT_ALL_PINS

	Time1 = ev_GetTime();
	res = DIGITAL.TestPattern("MFailCapturePins1_Generic", DigitalBurstModes(DIGITAL_COLLECT_ALL_PINS, nfail_cycles), true, TM_FAIL);
	Time2 = ev_GetTime();
	Info = DIGITAL.GetPatternInfo();
  	PInfo = DIGITAL.GetPatternPinInfo();
	Time3 = ev_GetTime();
	fprintf(stdout, "NFails = %8d : TestPattern took %sS, GetPatternInfo/GetPatternPinInfo took %sS\n", nfail_cycles, feng(Time2-Time1,0), feng(Time3-Time2,0));

	if (RunTime.ConnectedToTester()) {
	    CHECK(Info.Mode == DIGITAL_COLLECT_ALL_PINS);
	    CHECK(Info.Setup == Setup);
	    CHECK(Info.Result == res);
	    CHECK(Info.NumRecords == nfail_cycles);
	    int first_evo_line = (Info.NumRecords[first_site] > 1) ? Info.SourceLine[first_site][0] : 0;
	    for (ii = 0; ii < nfail_cycles; ii++) {
		CHECK(Info.Count[ii] == FCycles[ii]);
		if (Info.Count[ii] != FCycles[ii])
		    TotalFails++;
		CHECK(Info.PatternObject[ii] == Pat);
		if (Info.PatternObject[ii] != Pat)
		    TotalFails++;
		CHECK(Info.VecOffset[ii] == Vecs[ii]);
		if (Info.VecOffset[ii] != Vecs[ii])
		    TotalFails++;
		CHECK(Info.SourceFile[ii] == EvoFile);
		if (Info.SourceFile[ii] != EvoFile)
		    TotalFails++;
		CHECK(Info.SourceLine[ii] >= first_evo_line);
		if (Info.SourceLine[ii] < first_evo_line)
		    TotalFails++;

		if (Info.SourceLine[first_site][ii] > first_evo_line)
		    first_evo_line = Info.SourceLine[first_site][ii];		// Make sure it ascends

		if (TotalFails > 100)
		    break;
	    }
								// Test pin info
	    CHECK(PInfo.Pins == Setup.GetPatternPins());
	    CHECK(PInfo.NumRecords == nfail_cycles);
	    for (ii = 0; ii < nfail_cycles; ii++) {
		CHECK(PInfo.FailingPinsCount > 0);		// there should be failing pins for every fail cycle
		CHECK(PInfo.FailingPinsCount <= 16);		// pattern only has 16 output pins
		if ((PInfo.FailingPinsCount < 1) || (PInfo.FailingPinsCount > 16))
		    TotalFails++;
		for (int pi = 0; pi < 32; pi++) {
		    bool expect = (pi < 16) ? true : (FPins[ii] & (1 << (pi - 16))) ? false : true;
		    CHECK(PInfo.PinStatus[ii][pi] == expect);
		    if (PInfo.PinStatus[ii][pi] != expect)
		    	TotalFails++;
		}
		StringS DlogStr;
		std::string ExpectStr = GetPFString(DLStr[ii], '.', 'F');
		PInfo.StuffPassFailString(DlogStr, first_site, ii, '.', 'F');
		CHECK(DlogStr == ExpectStr.c_str());
		if (DlogStr != ExpectStr.c_str())
		    TotalFails++;
		PInfo.StuffComplexString(DlogStr, first_site, ii);
		CHECK(DlogStr == DLStr[ii].c_str());
		if (DlogStr != DLStr[ii].c_str()) {
		    TotalFails++;
		    cout << "Cycle " << ii << ":   Dlog: " << DlogStr << "  Expect: " << DLStr[ii] << endl;
		}

		if (TotalFails > 100)
		    break;
	    }

	}
	else {
	    CHECK(Info.NumRecords == 1);	
	}

				// Test with ignore fail into pattern
    }

    if (OtherDebugPrint == true)
        std::cout << "- End of XSTestDatalog_MSDI () -" << endl;
    if (OtherDelayAfterTest == true)
        msecDelay (1000);
}
