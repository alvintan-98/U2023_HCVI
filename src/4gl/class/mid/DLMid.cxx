/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: DLMid_internal.cxxDLMid.cxx

	History:
	  6-25-93  vas  Added test_current_ppmu and test_voltage_ppmu
	  940322   wmk  Corrected datalog event argument for Summary. Re-ordered Summary
                        to be after Reset.
	  950602   med  Added Wafer and Characterize methods.
          971031   jfa  Added test_frequency support.
          980715   rst  Adding evm_DLMidData constructor for accepting param list.
	  4-07-99  vas  Deleted test_current_ppmu and test_voltage_ppmu and added test_capacitance (LTXun02291)
	  5-19-99  vas  Restored TestCurrentPPMU and TestVoltagePPMU (LTXun02291)

 ***************************************************************************/

#include <cinttypes> //32_to_64_porting
#include <ev_datalog.hxx>

/* ***************************************************************************** */

const char *EV_DlogTypeName(EV_DlogType dt)
{
    switch(dt) {
	case EV_DLSetup:			return "Setup";
	case EV_DLExecStart:			return "ExecStart";
	case EV_DLExecEnd:			return "ExecEnd";
	case EV_DLStartTest:			return "StartOfTest";
	case EV_DLEndTest:			return "EndOfTest";
	case EV_DLReset:			return "Reset";
	case EV_DLSummary:			return "Summary";
	case EV_DLWafer:			return "Wafer";
	case EV_DLCharacterize:			return "Characterize";
	case EV_DLRelease:			return "Release";
	case EV_DLTestVoltagePMU:		return "TestVoltagePMU";
	case EV_DLTestVoltageADC:		return "TestVoltageADC";
	case EV_DLTestCurrentPMU:		return "TestCurrentPMU";
	case EV_DLTestCurrentPS:		return "TestCurrentPS";
	case EV_DLTestCurrentPSPattern:		return "TestCurrentPSPattern";
	case EV_DLTestPatterns:			return "TestPatterns";
	case EV_DLTestPins:			return "TestPins";
	case EV_DLTestPinsSeq:			return "TestPinsSeq";
	case EV_DLTestPinType:			return "TestPinsType";
	case EV_DLTestFloat:			return "TestFloat";
	case EV_DLTestInt:			return "TestInt";
	case EV_DLTestCapacitance:		return "TestCapacitance";
	case EV_DLText:				return "Text";
	case EV_DLTestLinearity:		return "TestLinearity";
	case EV_DLTestFrequency:		return "TestFrequency";
	case EV_DLProgramLoad:			return "ProgramLoad";
	case EV_DLProgramUnload:		return "ProgramUnLoad";
	case EV_DLProcessStart:			return "ProcessStart";
	case EV_DLProcessEnd:			return "ProcessEnd";
	case EV_DLResetRecover:			return "ResetRecover";
	case EV_DLTestRedundancy:		return "TestRedundancy";
	case EV_DLDefaultFormat:		return "DefaultFmt";
	case EV_DLGenericEvent:			return "GenericEvent";
	case EV_DLNoType:
	default:
	    break;
    }
    return "";
}

/*****************************************************************************************************
					evm_BaseDlogMethod
 *****************************************************************************************************/

evm_BaseDlogMethod::function_names_struct DLfunc_names[] = {
/*
static struct {
    evm_BaseDlogMethod::DLFunction function;
    const char *name;
    const char *function_name;
    const char *prototype_name;
    const char *func_definition;
} function_names[] = {
*/

    {
	evm_BaseDlogMethod::SETUP_EVENT, evDLBit(EV_DLSetup), "DLB(EV_DLSetup)", EV_DlogTypeName(EV_DLSetup),
	"virtual void Setup( EV_SetupDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::Setup( EV_SetupDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLSetup
    },
    {
	evm_BaseDlogMethod::EXEC_START_EVENT, evDLBit(EV_DLExecStart), "DLB(EV_DLExecStart)", EV_DlogTypeName(EV_DLExecStart),
	"virtual void ExecStart( EV_ExecStartDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::ExecStart(EV_ExecStartDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLExecStart
    },
    {
	evm_BaseDlogMethod::EXEC_END_EVENT, evDLBit(EV_DLExecEnd), "DLB(EV_DLExecEnd)", EV_DlogTypeName(EV_DLExecEnd),
	"virtual void ExecEnd( EV_ExecEndDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::ExecEnd(EV_ExecEndDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLExecEnd
    },
    {
	evm_BaseDlogMethod::START_OF_TEST_EVENT, evDLBit(EV_DLStartTest), "DLB(EV_DLStartTest)", EV_DlogTypeName(EV_DLStartTest),
	"virtual void StartOfTest( EV_TestDlog& dlog,FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::StartOfTest( EV_TestDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLStartTest
    },
    {
	evm_BaseDlogMethod::END_OF_TEST_EVENT, evDLBit(EV_DLEndTest), "DLB(EV_DLEndTest)", EV_DlogTypeName(EV_DLEndTest),
	"virtual void EndOfTest( EV_EndOfTestDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::EndOfTest( EV_EndOfTestDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLEndTest
    },
    {
	evm_BaseDlogMethod::RESET_EVENT, evDLBit(EV_DLReset), "DLB(EV_DLReset)", EV_DlogTypeName(EV_DLReset),
	"virtual void Reset( EV_ResetDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );",
	"void %s::Reset( EV_ResetDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLReset
    },
    {
	evm_BaseDlogMethod::SUMMARY_EVENT, evDLBit(EV_DLSummary), "DLB(EV_DLSummary)", EV_DlogTypeName(EV_DLSummary),
	"virtual void Summary( EV_SummaryDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::Summary( EV_SummaryDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLSummary
    },
    {
	evm_BaseDlogMethod::WAFER_EVENT, evDLBit(EV_DLWafer), "DLB(EV_DLWafer)", EV_DlogTypeName(EV_DLWafer),
	"virtual void Wafer( EV_WaferDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );",
	"void %s::Wafer( EV_WaferDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLWafer
    },
    {
	evm_BaseDlogMethod::CHARACTERIZE_EVENT, evDLBit(EV_DLCharacterize), "DLB(EV_DLCharacterize)", EV_DlogTypeName(EV_DLCharacterize),
	"virtual void Characterize( EV_CharacterizeDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );",
	"void %s::Characterize( EV_CharacterizeDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLCharacterize
    },
    {
	evm_BaseDlogMethod::RELEASE_EVENT, evDLBit(EV_DLRelease), "DLB(EV_DLRelease)", EV_DlogTypeName(EV_DLRelease),
	"virtual void Release( EV_ReleaseDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );",
	"void %s::Release( EV_ReleaseDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLRelease
    },
    {
	evm_BaseDlogMethod::TEST_VOLTAGE_PMU_EVENT, evDLBit(EV_DLTestVoltagePMU), "DLB(EV_DLTestVoltagePMU)", EV_DlogTypeName(EV_DLTestVoltagePMU),
	"virtual void TestVoltagePMU( EV_VoltagePMUDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestVoltagePMU( EV_VoltagePMUDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestVoltagePMU
    },
    {
	evm_BaseDlogMethod::TEST_VOLTAGE_ADC_EVENT, evDLBit(EV_DLTestVoltageADC), "DLB(EV_DLTestVoltageADC)", EV_DlogTypeName(EV_DLTestVoltageADC),
	"virtual void TestVoltageADC( EV_VoltageAdcDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );",
	"void %s::TestVoltageADC( EV_VoltageAdcDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestVoltageADC
    },
    {
	evm_BaseDlogMethod::TEST_CURRENT_PMU_EVENT, evDLBit(EV_DLTestCurrentPMU), "DLB(EV_DLTestCurrentPMU)", EV_DlogTypeName(EV_DLTestCurrentPMU),
	"virtual void TestCurrentPMU( EV_CurrentPMUDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestCurrentPMU( EV_CurrentPMUDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestCurrentPMU
    },
    {
	evm_BaseDlogMethod::TEST_CURRENT_PS_EVENT, evDLBit(EV_DLTestCurrentPS), "DLB(EV_DLTestCurrentPS)", EV_DlogTypeName(EV_DLTestCurrentPS),
	"virtual void TestCurrentPS( EV_CurrentPSDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestCurrentPS( EV_CurrentPSDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestCurrentPS
    },
    {
	evm_BaseDlogMethod::TEST_CURRENT_PS_PATTERN_EVENT, evDLBit(EV_DLTestCurrentPSPattern), "DLB(EV_DLTestCurrentPSPattern)", EV_DlogTypeName(EV_DLTestCurrentPSPattern),
	"virtual void TestCurrentPSPattern( EV_CurPSPatDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );",
	"void %s::TestCurrentPSPattern( EV_CurPSPatDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestCurrentPSPattern
    },
    {
	evm_BaseDlogMethod::TEST_PATTERNS_EVENT, evDLBit(EV_DLTestPatterns), "DLB(EV_DLTestPatterns)", EV_DlogTypeName(EV_DLTestPatterns),
	"virtual void TestPatterns( EV_PatsDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestPatterns( EV_PatsDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestPatterns
    },
    {
	evm_BaseDlogMethod::TEST_PINS_EVENT, evDLBit(EV_DLTestPins), "DLB(EV_DLTestPins)", EV_DlogTypeName(EV_DLTestPins),
	"virtual void TestPins( EV_PinsDlog&, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestPins( EV_PinsDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestPins
    },
    {
	evm_BaseDlogMethod::TEST_PINS_SEQ_EVENT, evDLBit(EV_DLTestPinsSeq), "DLB(EV_DLTestPinsSeq)", EV_DlogTypeName(EV_DLTestPinsSeq),
	"virtual void TestPinsSeq( EV_PSeqDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestPinsSeq( EV_PSeqDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestPinsSeq
    },
    {
	evm_BaseDlogMethod::TEST_PINS_TYPE_EVENT, evDLBit(EV_DLTestPinType), "DLB(EV_DLTestPinType)", EV_DlogTypeName(EV_DLTestPinType),
	"virtual void TestPinsType( EV_PinsTypeDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestPinsType( EV_PinsTypeDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestPinType
    },
    {
	evm_BaseDlogMethod::TEST_FLOAT_EVENT, evDLBit(EV_DLTestFloat), "DLB(EV_DLTestFloat)", EV_DlogTypeName(EV_DLTestFloat),
	"virtual void TestFloat( EV_FloatDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestFloat( EV_FloatDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestFloat
    },
    {
	evm_BaseDlogMethod::TEST_INT_EVENT, evDLBit(EV_DLTestInt), "DLB(EV_DLTestInt)", EV_DlogTypeName(EV_DLTestInt),
	"virtual void TestInt( EV_IntDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestInt( EV_IntDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestInt
    },
    {
	evm_BaseDlogMethod::TEST_CAPACITANCE_EVENT, evDLBit(EV_DLTestCapacitance), "DLB(EV_DLTestCapacitance)", EV_DlogTypeName(EV_DLTestCapacitance),
	"virtual void TestCapacitance( EV_CapacitanceDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestCapacitance( EV_CapacitanceDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestCapacitance
    },
    {
	evm_BaseDlogMethod::TEXT_EVENT, evDLBit(EV_DLText), "DLB(EV_DLText)", EV_DlogTypeName(EV_DLText),
	"virtual void Text( EV_TextDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::Text( EV_TextDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLText
    },
    {
	evm_BaseDlogMethod::TEST_LINEARITY_EVENT, evDLBit(EV_DLTestLinearity), "DLB(EV_DLTestLinearity)", EV_DlogTypeName(EV_DLTestLinearity),
	"virtual void TestLinearity( EV_LinearityDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestLinearity( EV_LinearityDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestLinearity
    },
    {
	evm_BaseDlogMethod::TEST_FREQUENCY_EVENT, evDLBit(EV_DLTestFrequency), "DLB(EV_DLTestFrequency)", EV_DlogTypeName(EV_DLTestFrequency),
	"virtual void TestFrequency( EV_FrequencyDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );",
	"void %s::TestFrequency( EV_FrequencyDlog& dlog, FILE* fout, boolean immediate, void* ptr )", EV_DLTestFrequency
    },
    {
	evm_BaseDlogMethod::PROGRAM_LOAD, evDLBit(EV_DLProgramLoad), "DLB(EV_DLProgramLoad)", EV_DlogTypeName(EV_DLProgramLoad),
	"static  void ProgramLoad( void );",
	"void %s::ProgramLoad( void )", EV_DLProgramLoad
    },
    {
	evm_BaseDlogMethod::PROGRAM_UNLOAD, evDLBit(EV_DLProgramUnload), "DLB(EV_DLProgramUnload)", EV_DlogTypeName(EV_DLProgramUnload),
	"static  void ProgramUnLoad( void );",
	"void %s::ProgramUnLoad( void )", EV_DLProgramUnload
    },
    {
	evm_BaseDlogMethod::PROCESS_START, evDLBit(EV_DLProcessStart), "DLB(EV_DLProcessStart)", EV_DlogTypeName(EV_DLProcessStart),
	"static  void ProcessStart( void );",
	"void %s::ProcessStart( void )", EV_DLProcessStart
    },
    {
	evm_BaseDlogMethod::PROCESS_END, evDLBit(EV_DLProcessEnd), "DLB(EV_DLProcessEnd)", EV_DlogTypeName(EV_DLProcessEnd),
	"static  void ProcessEnd( void );",
	"void %s::ProcessEnd( void )", EV_DLProcessEnd
    },
    {
	evm_BaseDlogMethod::RESET_RECOVER, evDLBit(EV_DLResetRecover), "DLB(EV_DLResetRecover)", EV_DlogTypeName(EV_DLResetRecover),
	"static void ResetRecover( void );",
	"void %s::ResetRecover( void )", EV_DLResetRecover
    },
    {
	evm_BaseDlogMethod::TEST_REDUNDANCY_EVENT, evDLBit(EV_DLTestRedundancy), "DLB(EV_DLTestRedundancy)", EV_DlogTypeName(EV_DLTestRedundancy),
	"virtual void TestRedundancy(EV_RedundancyDlog&,FILE*,boolean,void*ptr=NULL);",
	"void %s::TestRedundancy(EV_RedundancyDlog&dlog, FILE* fout, boolean immediate, void* ptr)", EV_DLTestRedundancy
    },
    {
	evm_BaseDlogMethod::END_FUNCTIONS, evDLBit(EV_DLDefaultFormat), "DLB(EV_DLDefaultFormat)", EV_DlogTypeName(EV_DLDefaultFormat),
	"virtual void DefaultFmt(EV_DlogType,EV_DlogBase &,FILE *,boolean,void*ptr=NULL);",
	"void %s::DefaultFmt(EV_DlogType dltype, EV_DlogBase &dlog, FILE *fout, boolean immediate, void *ptr)", EV_DLDefaultFormat
    },
    {
	evm_BaseDlogMethod::END_FUNCTIONS, evDLBit(EV_DLGenericEvent), "DLB(EV_DLGenericEvent)", EV_DlogTypeName(EV_DLGenericEvent),
	"virtual void GenericEvent(EV_DlogType,EV_DlogBase &,FILE *,boolean);",
	"void %s::GenericEvent(EV_DlogType dltype, EV_DlogBase &dlog, FILE *fout, boolean immediate)", EV_DLGenericEvent
    },
    {
	evm_BaseDlogMethod::DLFunction (0), evm_BaseDlogMethod::DLEntryFlags(0), "", ""
    }
};

// this call is moved to $ms/rtm/globals.cxx, so it can get initialized from a dynamic library 10-27-94 VG
// evm_BaseDlogMethod::function_names_struct *evm_BaseDlogMethod::function_names = &DLfunc_names[0];

const char *evm_BaseDlogMethod::
Name (DLEntryFlags func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].name;
    return "";
};				       /* Name() */

const char *evm_BaseDlogMethod::
FunctionName (DLEntryFlags func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].function_name;
    return "";
};				       /* FunctionName() */

const char *evm_BaseDlogMethod::
PrototypeName (DLEntryFlags func, const char* indent, const char*, const char*)
{
	if (indent == NULL) indent = "";

	for (int ii = 0; function_names[ii].function; ii++)
		if (function_names[ii].function == func)
			{
			char buffer[200];
			sprintf (buffer, function_names[ii].prototype_name, indent); /* create the wrapper for execute */
			return EV_Buffer::Submit(buffer);
			}
    return "";
};				       /* PrototypeName() */

const char *evm_BaseDlogMethod::
FunctionDefinition (DLEntryFlags func, const char* class_name, const char*)
{
	if (class_name == NULL) class_name = "";
	for (int ii = 0; function_names[ii].function; ii++)
		if (function_names[ii].function == func)
			{
         char buffer[200];
         sprintf (buffer, function_names[ii].func_definition, class_name); /* create the wrapper for execute */
         return EV_Buffer::Submit(buffer);
			}
    return "";
}


int evm_BaseDlogMethod::
NumOfFlags ()
{
    int ii = 0;
    for (ii = 0; strcmp(function_names[ii].function_name,""); ii++);
    return ii;
};				       /* NumOfFlags() */

int evm_BaseDlogMethod::
NumOfFlagsSet (DLEntryFlags func)
{
    int count = 0;
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function & func)
	    count++;
    return count;
};				       /* NumOfFlagsSet() */


int evm_BaseDlogMethod::
Which (DLEntryFlags func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return ii;
    return -1;
};				       /* Which() */

boolean evm_BaseDlogMethod::
IsFlagSet (DLEntryFlags func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	return (function_names[which].function & func) ? TRUE : FALSE;
    return FALSE;
};				       /* IsFlagSet() */

void evm_BaseDlogMethod::
SetFlag (DLEntryFlags & func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	func = (DLEntryFlags)(func | function_names[which].function);
};				       /* SetFlag() */


evm_BaseDlogMethod::DLEntryFlags evm_BaseDlogMethod::
GetFlag(evm_BaseDlogMethod::DLFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].old_func == func)
	    return function_names[ii].function;
    return (DLEntryFlags)0;
}

#if defined(PHASE_EXEC_LIB) 
evm_BaseDlogMethod::
evm_BaseDlogMethod ():evm_BaseMethod (EV_DLOG_FORMATING, 1)
{
};				       /* evm_BaseDlogMethod */

evm_BaseDlogMethod::~evm_BaseDlogMethod( void )
{}

/* The following virtual functions are defaults. Each is used only if the DlogMethod programmer
	doesn't supply it. */

void evm_BaseDlogMethod::
ExecStart (EV_ExecStartDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLExecStart,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
ExecEnd (EV_ExecEndDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLExecEnd,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
Setup (EV_SetupDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLSetup,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
StartOfTest (EV_TestDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLStartTest,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
Summary (EV_SummaryDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLSummary,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
Wafer (EV_WaferDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLWafer,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
Characterize (EV_CharacterizeDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLCharacterize,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
EndOfTest (EV_EndOfTestDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLEndTest,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
Reset (EV_ResetDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLReset,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
Release (EV_ReleaseDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLRelease,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestVoltagePMU (EV_VoltagePMUDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestVoltagePMU,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestVoltageADC (EV_VoltageAdcDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestVoltageADC,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestCurrentPMU (EV_CurrentPMUDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestCurrentPMU,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestCurrentPS (EV_CurrentPSDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestCurrentPS,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestCurrentPSPattern (EV_CurPSPatDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestCurrentPSPattern,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestPatterns (EV_PatsDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestPatterns,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestPins (EV_PinsDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestPins,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestPinsSeq (EV_PSeqDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestPinsSeq,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestPinsType (EV_PinsTypeDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestPinType,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestFloat (EV_FloatDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestFloat,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestInt (EV_IntDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestInt,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestCurrentPPMU (EV_CurrentPMUDlog &, FILE *, boolean, void *)
{
};
void evm_BaseDlogMethod::
TestVoltagePPMU (EV_VoltagePMUDlog &, FILE *, boolean, void *)
{
};
void evm_BaseDlogMethod::
TestCapacitance (EV_CapacitanceDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestCapacitance,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
Text (EV_TextDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLText,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestLinearity (EV_LinearityDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestLinearity,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestRedundancy (EV_RedundancyDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestRedundancy,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
TestFrequency (EV_FrequencyDlog &dlog, FILE *fout, boolean immed, void *ptr)
{
    DefaultFmt(EV_DLTestFrequency,dlog,fout,immed,ptr);
};
void evm_BaseDlogMethod::
DefaultFmt(EV_DlogType,EV_DlogBase &,FILE *,boolean,void*)
{
}
void evm_BaseDlogMethod::
GenericEvent(EV_DlogType,EV_DlogBase &,FILE *,boolean)
{
}




void evm_BaseDlogMethod::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_BaseDlogMethod::DebugDump. this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64_porting
    evm_BaseMethod::DebugDump (fout, indent + 1);
    fprintf (fout, "%sExit evm_BaseDlogMethod::DebugDump\n", EV_NS(BaseSymbol::Indent (indent)));
};				       /* DebugDump() */

#endif

/*****************************************************************************************************
					evm_DLMidData
 *****************************************************************************************************/

#if defined(PHASE_EXEC_LIB) 
evm_DLMidData::
evm_DLMidData (const char *name,
	       int rev,
	       const char *file,
	       const char *date,
	       const char *descr,
	       evm_BaseDlogMethod::DLFunction function,
	       const char *filter,
	       method_siteType ms_type,
	       const char *build_info):

evm_BaseMidData (EV_DLOG_FORMATING, 1, name, rev, file, date, descr, EXPR_NONE,
		 "", NULL, 0, NULL, 0, filter, ms_type, build_info),
FunctionFlags (evm_BaseDlogMethod::GetFlag(function))
{
};				       /* evm_DLMidData() */

evm_DLMidData::
evm_DLMidData (const char *name,
	       int rev,
	       const char *file,
	       const char *date,
	       const char *descr,
	       evm_BaseDlogMethod::DLEntryFlags function,
	       const char *filter,
	       method_siteType ms_type,
	       const char *build_info):

evm_BaseMidData (EV_DLOG_FORMATING, 1, name, rev, file, date, descr, EXPR_NONE,
		 "", NULL, 0, NULL, 0, filter, ms_type, build_info),
FunctionFlags (function)
{
};				       /* evm_DLMidData() */

evm_DLMidData::evm_DLMidData( const char*                     the_name,
                              int                             the_rev,
                              const char*                     the_file,
                              const char*                     the_date,
                              const char*	              the_descr,
                              EV_Enum*	                      the_elist,
                              int		              the_elist_size,
                              EV_MidParam*	              the_plist,
                              int		              the_plist_size,
                              evm_BaseDlogMethod::DLFunction  the_function,
                              const char*	              the_filter,
                              method_siteType                 the_ms_type,
                              const char*                     the_build_info )
   : evm_BaseMidData( EV_DLOG_FORMATING,
                      1,
                      the_name,
                      the_rev,
                      the_file,
                      the_date,
                      the_descr,
                      EXPR_NONE,
                      "",
                      the_elist,
                      the_elist_size,
                      the_plist,
                      the_plist_size,
                      the_filter,
                      the_ms_type,
                      the_build_info ),
     FunctionFlags(evm_BaseDlogMethod::GetFlag(the_function))
{} // evm_DLMidData::evm_DLMidData */

evm_DLMidData::evm_DLMidData( const char*                     the_name,
                              int                             the_rev,
                              const char*                     the_file,
                              const char*                     the_date,
                              const char*	              the_descr,
                              EV_Enum*	                      the_elist,
                              int		              the_elist_size,
                              EV_MidParam*	              the_plist,
                              int		              the_plist_size,
                              evm_BaseDlogMethod::DLEntryFlags  the_function,
                              const char*	              the_filter,
                              method_siteType                 the_ms_type,
                              const char*                     the_build_info )
   : evm_BaseMidData( EV_DLOG_FORMATING,
                      1,
                      the_name,
                      the_rev,
                      the_file,
                      the_date,
                      the_descr,
                      EXPR_NONE,
                      "",
                      the_elist,
                      the_elist_size,
                      the_plist,
                      the_plist_size,
                      the_filter,
                      the_ms_type,
                      the_build_info ),
     FunctionFlags(the_function)
{} // evm_DLMidData::evm_DLMidData */

static void update_DlogArray( EVO_DLMid1d*       the_dlog,
                              EVO_DLMid*         the_new_mid,
                              const EVO_DLMid*   the_old_mid,
                              boolean            the_same_date )
{
   if( the_dlog == NULL ) return;

   int total = the_dlog->LargestDefined() + 1;
   for( int ii = 0; the_same_date && ( ii < total ); ii++ )
   {
      if(( *the_dlog )[ii] == *the_old_mid )
         ( *the_dlog )[ii] = *the_new_mid;
   }
} // update_DlogArray */
// local ghost pid to avoid deleting of absolute Vptr on dlog
static int my_dlghost_pid = -1;
boolean evm_DLMidData::
InstallIntoSharedMemory ()
{
    TR_DEBUG2 (MID_DL, BIT_6, 0, "Executing evm_DLMidData::InstallIntoSharedMemory() this=%08x (%s)", this, GetName ());

    BaseSymbol *symbol_ptr = TR_FindSymbol (GetName ());
    TR_DEBUG2 (MID_DL, BIT_7, 0, "In evm_DLMidData::InstallIntoSharedMemory(%s) : TR_FindSymbol=%08x", GetName (), symbol_ptr);

    if (symbol_ptr == NULL) {
	EVO_DLMid *evo_mid_ptr = new(BASE_SHMINFO) EVO_DLMid (*this);
	symbol_ptr = TR_FindSymbol (GetName ());
	if (symbol_ptr == NULL) {
	    EV_WARNING1 (0, "Installation of EVO_DLMid into symbol table failed. Mid's name=%s", GetName ());
	    return FALSE;
	}
    }

    if (symbol_ptr -> GetType () != EV_MID_DLOG_FORMAT) {
       EV_WARNING3( 0, "%s is in symbol table, but its type is wrong for "
                    "EVO_DLMid! (type=%d; %s)", GetName(),
                    symbol_ptr->GetType(),
                    EV_NS( ev_GetTypeStr( symbol_ptr->GetType())));
	return FALSE;
    }
    //To remove the dangling mid_ptr from dlogs 
    if(( my_dlghost_pid < 0 ) || 
       ( my_dlghost_pid != shmem_struct::get_Lghost_pid_index() ))
    {
       EVO_DLMid1d *immed = EV_CURTP->GetImmediateArray();
       EVO_DLMid1d *buff = EV_CURTP->GetBufferedArray();
       int size1 = immed->LargestDefined() + 1;
       int size2 = buff->LargestDefined() + 1;
       int ii = 0;
       for (ii = 0; ii < size1; ii++)
       {
	    EVO_DLMid *mid = (*immed)[ii].dref();
	    if (mid != NULL)
	    {
	        evm_DLMidData *data = mid->GetMidPtr();
		if(data != NULL)
		   mid->ZapMidPtr();
	    }
       }
       for ( ii = 0; ii < size2; ii++)
       {
	    EVO_DLMid *mid = (*buff)[ii].dref();
	    if (mid != NULL)
	    {
	        evm_DLMidData *data = mid->GetMidPtr();
		if(data != NULL)
		   mid->ZapMidPtr();
	    }
       }
       my_dlghost_pid = shmem_struct::get_Lghost_pid_index();
    }
    
    EVO_DLMid *mid_ptr = (EVO_DLMid *) symbol_ptr;
    mid_ptr -> SetMidPtr (this);
    mid_ptr -> SetUserRevision (GetUserRevision());
    SetSMMidPtr (mid_ptr);

    if( get_dll_handle() )
    {
       mid_ptr->set_dll_path( get_dll_path() );
       mid_ptr->link_method();          // indicate a new linking has occurred
       mid_ptr->PutExtFileRef( to_save_as_extref() );
    }
    else
       mid_ptr->set_dll_path( 0 );

#ifdef UNUSED_CADENCE
    int num_modules = 0;
    if(( CadenceModuleSelect( num_modules ) == 1 ) && ( num_modules > 0 ))
    {
       mid_ptr->delete_all_module_name();
       for( int ii = 0; ii < num_modules; ii++ )
       {
          const char* module_name = ModuleName( ii );
          if( module_name ) mid_ptr->add_module_name( module_name );
       }
       mid_ptr->set_checksum( CheckSum() );
    }
#endif // UNUSED_CADENCE

    if (TR_DEBUG1 (MID_DL, BIT_8, 0, "In evm_DLMidData::InstallIntoSharedMemory(%s) - DebugDumps:", GetName ())) {
	DebugDump (stderr, 2);
	mid_ptr -> DebugDump (stderr, 2, NULL);
    }

    boolean same_date = boolean( strcmp( CompileDate (),
                                         mid_ptr->GetMethodDate()) == 0 );
    if( !same_date )
    {
       mid_ptr->Rename(mid_ptr->MakeNewName( "EVMIDNAME" ));
       EVO_DLMid* new_mid_ptr = new(BASE_SHMINFO) EVO_DLMid( *this );
       EV_ASSERT0( new_mid_ptr != 0, "Couldn't recreate mid in shared memory "
                   "for resync" );
       same_date
          = ( ( strcmp( CompileDate(), new_mid_ptr->GetMethodDate()) == 0 )
              ? TRUE : FALSE );

       update_DlogArray( EV_CURTP->GetImmediateArray(), new_mid_ptr, mid_ptr,
                         same_date );
       update_DlogArray( EV_CURTP->GetBufferedArray(), new_mid_ptr, mid_ptr,
                         same_date );

       mid_ptr->Destruct();
       if( get_dll_handle() )
       {
          new_mid_ptr->set_dll_path( get_dll_path() );
          new_mid_ptr->link_method();          // indicate a new linking has occurred
          new_mid_ptr->PutExtFileRef( to_save_as_extref() );
       }
       new_mid_ptr->SetMidPtr( this );
       new_mid_ptr->SetUserRevision( GetUserRevision() );
       SetSMMidPtr( new_mid_ptr );

#ifdef UNUSED_CADENCE
       int num_modules_1 = 0;
       if(( CadenceModuleSelect( num_modules_1 ) == 1 ) && ( num_modules_1 > 0 ))
       {
          new_mid_ptr->delete_all_module_name();
          for( int ii = 0; ii < num_modules_1; ii++ )
          {
             const char* module_name = ModuleName( ii );
             if( module_name ) new_mid_ptr->add_module_name( module_name );
          }
          new_mid_ptr->set_checksum( CheckSum() );
       }
#endif // UNUSED_CADENCE
    } // if not same_date
    return same_date;
};				       /* InstallIntoSharedMemory() */


boolean evm_DLMidData::
VerifySharedMemory ()
{
    EVO_DLMid *mid_ptr = (EVO_DLMid *) TR_FindSymbol (GetName (), EV_MID_DLOG_FORMAT);
    EV_ASSERT2 (mid_ptr != NULL, "evm_DLMidData::VerifySharedMemory(): TR_FindSymbol(%s,%s) failed!", GetName (), ev_GetTypeStr (EV_MID_DLOG_FORMAT));
    return TRUE;		       /* HELP */

};				       /* VerifySharedMemory() */

void evm_DLMidData::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_DLMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64_porting
    evm_BaseMidData::DebugDump (fout, indent + 1);
    int num_flags = NumOfFlagsSet ();
    fprintf (fout, "%sFunctionFlags=%08lx,\tNumOfFlagsSet=%d:\n", EV_NS(BaseSymbol::Indent (indent + 1)), GetFunctionFlags (), NumOfFlagsSet ()); //SPR 161389
    for (int ii = 0; ii < num_flags; ii++)
        fprintf (fout, "%sFunctionFlag #%d=%08lx (%s)\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, GetFunctionFlag (ii),  //SPR 161389
                 EV_NS(evm_BaseDlogMethod::Name (GetFunctionFlag (ii))));
    fprintf (fout, "%sExit evm_DLMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);
};				       /* DebugDump() */

#endif
