////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2015
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Kui Gong
// Module:      PDPatternLoaderPerformanceTestHUTLIB.cpp  
//
// Description:
//  Hardware unit test for testing PD pattern loader perofrmance.
//
////////////////////////////////////////////////////////////////////////////////

#include "set"
#include "iosfwd"
#include <UnisonDriver.h>
#include "UTL_CosmosExceptions.h"
#include <unit_test/LtxUtso.h>
#include "PD_PatternLV.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

// *****************************************************************************


unsigned int hut_debug_code = 0;
const int32 ENABLE_PerformanceTest           = 0x00000001;

int usePatterns = 0;


// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
	unsigned int code;
	std::istringstream(s) >> std::hex >> code;
	return (code);
}

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("PDPatternLoaderPerformanceTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "PDPatternLoaderPerformanceTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING 
                  << " - hut_debug_code = " << hut_debug_code << " (0x" 
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_PerformanceTest",           ENABLE_PerformanceTest            }
        };
        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
} // TEST (SetGlobalDebugEnvironment)

//----------------------------------------------------------------------------

static bool DBDone = false;
TEST(AdapterBoardSetup)
{

    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";   
    int number_of_PDboards = 0;
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
//        std::cout << slotInfo.PartName << std::endl;
        if ((isSoltValid)&&((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
            ++number_of_PDboards;
    }
    if (number_of_PDboards == 0)
        return;
    
    switch(number_of_PDboards){
        case 1:
            AdapterObjectName = "AutoConfig_320pins_1site";
            usePatterns = 0;
        break;
        case 2:
            AdapterObjectName = "AutoConfig_640pins_1site";
            usePatterns = 1;
        break;
        default:
            AdapterObjectName = "AutoConfig_960pins_1site";
            usePatterns = 2;
    }
    
    std::cout << number_of_PDboards << " PD3x boards were found on this system" << std::endl;
    
    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    } else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }
    CHECK(DBDone == true);
    
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

const unsigned int MaxPatternPerSetup = 3;
struct PatternLoadInfoStruct {
    char PatName[256];
    float minLoad;
    float maxLoad;
};

const unsigned int TotalPats = MaxPatternPerSetup;
PatternLoadInfoStruct PatternLoaderPatternInfo320[TotalPats] = {
      //PatName           minLoad   maxLoad
      { "DIG016kVec320P",   0,    0.1113778 },
      { "DIG065kVec320P",   0,    0.3752954 },
      { "DIG262kVec320P",   0,    1.4474537 },
                                      
};

PatternLoadInfoStruct PatternLoaderPatternInfo640[TotalPats] = {
      //PatName         minLoad maxLoad
      { "DIG016kVec640P", 0,     0 },
      { "DIG065kVec640P", 0,     0 },
      { "DIG262kVec640P", 0,     0 },

};

PatternLoadInfoStruct PatternLoaderPatternInfo960[TotalPats] = {
      //PatName         minLoad maxLoad
      { "DIG016kVec960P", 0,     0 },
      { "DIG065kVec960P", 0,     0 },
      { "DIG262kVec960P", 0,     0 },

};


TEST(PDPatternLoaderTestHUT)
{
    try {
        if (!(hut_debug_code & ENABLE_PerformanceTest)) {
            cout << "Skipping TEST(PDPatternLoaderPerformanceTest)" << endl << endl;
            return;
        }
        
        std::string patternSetups[3] = {"DIGSetup320","DIGSetup640","DIGSetup960"};
        std::string patternLevels[3] = {"diag_levels320","diag_levels640","diag_levels"};
        
        std::cout << "Executing PDPatternLoaderPerformanceTest ......" << std::endl;
        std::cout << "Using Pattern Setup: " << patternSetups[usePatterns].c_str() << endl;
        
        TIME.StartTimer(); 
        
        std::cout << "Modify Patterns  ......" << std::endl;
        // Modify the patterns
        for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {
            UTL::Pattern pat;
            switch(usePatterns){
                case 0:
                    pat = UTL::Pattern(StringS(PatternLoaderPatternInfo320[ii].PatName));
                break;
                case 1:
                    pat = UTL::Pattern(StringS(PatternLoaderPatternInfo640[ii].PatName));
                break;
                default:
                    pat = UTL::Pattern(StringS(PatternLoaderPatternInfo960[ii].PatName));
            }
            CHECK_EQUAL(pat.Valid(), true);
            bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 4"));
            CHECK_EQUAL(bstatus, true);
            bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
            CHECK_EQUAL(bstatus, true);
        }
        
        FloatS timeModifyPatterns = TIME.GetTimer();
        cout << "Modify Patterns Time = " << timeModifyPatterns << " seconds." << endl;


        std::cout << "Setup Objects  ......" << std::endl;
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	UnitTestSetupObjects setupObjects("DIGTest", "Mask1", patternLevels[usePatterns].c_str(), patternSetups[usePatterns].c_str());
	CHECK(setupObjects.Valid());
        FloatS timeSetupObjects = TIME.GetTimer();
        cout << "Setub Objects Time = " << (timeSetupObjects - timeModifyPatterns) << " seconds." << endl;
        
        FloatS ElapsedTime = TIME.StopTimer();
        
        UTLDigitalSlice digSlice(0,1);
        for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {
        PD_PatternLV* patlv;
        double OpcodeTime = 0;
        double VecDataTime = 0;
        string patname = "";
        switch(usePatterns){
            case 0:
                patname = PatternLoaderPatternInfo320[ii].PatName;
                patlv = PD_PatternLV::GetPatternLV(patname, digSlice);
                OpcodeTime  = patlv->GetTimeLoadOpCodes();
                VecDataTime = patlv->GetTimeLoadVecData();
            break;
            case 1:
                patname = PatternLoaderPatternInfo640[ii].PatName;
                patlv = PD_PatternLV::GetPatternLV(patname, digSlice);
                OpcodeTime  = patlv->GetTimeLoadOpCodes();
                VecDataTime = patlv->GetTimeLoadVecData();
                if(PatternLoaderPatternInfo640[ii].maxLoad > 0) CHECK_RANGE(PatternLoaderPatternInfo640[ii].minLoad, PatternLoaderPatternInfo640[ii].maxLoad, (VecDataTime+OpcodeTime));
            break;
            default:
                patname = PatternLoaderPatternInfo960[ii].PatName;
                patlv = PD_PatternLV::GetPatternLV(patname, digSlice);
                OpcodeTime  = patlv->GetTimeLoadOpCodes();
                VecDataTime = patlv->GetTimeLoadVecData();
                if(PatternLoaderPatternInfo960[ii].maxLoad > 0) CHECK_RANGE(PatternLoaderPatternInfo960[ii].minLoad, PatternLoaderPatternInfo960[ii].maxLoad, (VecDataTime+OpcodeTime));
        }
        std::cout << patname << " took " << (VecDataTime+OpcodeTime) << "seconds to load. " << VecDataTime << "seconds to load VecData and " << OpcodeTime << "seconds to load OpCodeData." << std::endl;
            
        }

        cout << "Execution Time = " << ElapsedTime << " seconds." << endl;
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// *****************************************************************************











