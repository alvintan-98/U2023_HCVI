/*//////////////////////////////////////////////////////////////////////////////// */
/*                                                                                */
/*       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       */
/*                         San Jose, California.                                  */
/*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. */
/*                         All Rights Reserved.                                   */
/*                                                                                */
/*  LTX/Trillium reserves all rights, title and interest with respect to copying, */
/*  modification or the distribution of such software programs and associated     */
/*  documentation.                                                                */
/*                                                                                */
/*                                                                                */
/*  Module:   HWT_Support.cxx -  Hardware Object Methods file.                    */
/*                                                                                */
/*  Created:  B. Sharma   September 9, 1991                                       */
/*                                                                                */
/*  Purpose:  This is the Methods file for the Hardware Object class.             */
/*                                                                                */
/*  TR_DEBUG: Bit 0 is used.                                                      */
/*                                                                                */
/*  History:  Rev     Date   Intls  Comments                                      */
/*            ---   -------- -----  --------------------------------------------  */
/*            1.0   09/03/91  BS    Initial Implementation                        */
/*             ?    08/19/97  VS    Deleted RTLS 'execute_patterns' (LTXtr12059)  */
/*                  06/04/98  VS    Temp fix for "MultiPass"  (LTXsj21441)        */
/*                  08/19/98  VS    Enable datalogging (LTXsj22592)               */
/*                  04/21/99  VS    Added Pattern Verify (LTXun03158)             */
/*                  08/20/99  RST   change exec_fp[xx] to get_execfp(xx) because  */
/*                                  of possible NULL pointer.                     */
/*                                                                                */
/*                  11/19/99  TSM   LTXtr0768: Save HWT info - added new methods: */
/*                                        EVH_DisplayRow::Save()                  */
/*                                        EVH_TriggerRow::Save()                  */
/*                                                                                */
/*                  12/03/99  TSM   LTXtr0768: Added EHH_DisplayRow utility       */
/*                                  functions:                                    */
/*                                        boolean evH_MemoryType()                */
/*                                        evh_trigger_alg TriggerAlgorithmIndex() */
/*                  05/25/00  VS    Revised for Scope Sync (LTXun10606)		  */
/*                  06/04/01  eyy   Added TRIGNTLog to the memory lookup          */
/*				    (SPR LTXun16803)		    		  */
/*////////////////////////////////////////////////////////////////////////////////*/

#include <HWT_Support.hxx>
#include <HWT_Primitives.hxx>
#include <exec_io.hxx>
#include <TestProg.hxx>
#include <TestProg_TRIL.hxx>
#if !defined(PHASE_EV_LIB)
#include <rtls_stubs.h>
#endif
#include <tr_typedefs.h>
#include <GhostExec.hxx>
#include <Test.hxx>
#include <Levels.hxx>
#include <TIPattern.hxx>
#if !defined(PHASE_EV_LIB)
#include <etic/EVe_ExecutePatterns.hxx>
#include <etic/EVe_ScopeTrigger.hxx>
#include <pattern_exec.hxx>
#include <Profiler/RT_Timer.hxx>
#endif
#include "UTLErrorHandler.hxx"
#define EVh_NULL_STR	"(null)"
/* ***************************************************************************** */
/* String formatting routines                                                    */
/* ***************************************************************************** */

const char *ExecStateName (evh_exec_state state)
{
    switch (state) {
    case EVH_ExecPat:		return "ExecPattern";
    case EVH_LoopPat:		return "LoopPattern";
    case EVH_ContinuePat:	return "ContinuePattern";
    case EVH_Halt:		return "HaltPattern";
    case EVH_Refresh:		return "RefreshDisplay";
    default:			return "Unknown";
    }
}

const char *DatalogControlName (evh_datalog_control dlc)
{
    switch (dlc) {
    case EVH_NoLogging:		return "NoLogging";
    case EVH_MultiPass:		return "MultiPass";
    case EVH_SinglePass:	return "SinglePass";
    default:			return "Unknown";
    }
}

             // LTXtr07658 - New DatalogControlNameIndex utility funtion to
             //  perform lookup of the datalog control on the name.
             //                                               TSM (12/7/99)    
evh_datalog_control DatalogControlNameIndex(char *dlname)
{
  for(unsigned int index = 0; index <=
                                    EVH_MAX_DATALOG_CONTROL_INDEX; ++index)
    {
      if(strcmp("NoLogging", EV_NS(dlname)) == 0)
	return(EVH_NoLogging);
      if(strcmp("MultiPass", EV_NS(dlname)) == 0)
	return(EVH_MultiPass);
      if(strcmp("SinglePass", EV_NS(dlname)) == 0)
	return(EVH_SinglePass);
    }
        // If the datalog control given is invalid, then return an invalid
        // datalog control type.
  return(EVH_InvalidDatalogControlName);

}   // End module DatalogControlNameIndex().

const char *DatalogOutputName (evh_datalog_output dlo)
{
    switch (dlo) {
    case EVH_OutputToExec:	return "DataViewer";
    case EVH_OutputToPatTool:	return "PatternTool";
    default:			return "Unknown";
    }
}

             // LTXtr07658 - New DatalogOutputNameIndex utility funtion to
             //  perform lookup of the datalog control on the name.
             //                                               TSM (12/7/99)    
evh_datalog_output DatalogOutputNameIndex(char *dloname)
{
  for(unsigned int index = 0; index <= EVH_MAX_DATALOG_OUTPUT_INDEX; ++index)
    {
      if(strcmp("DataViewer", EV_NS(dloname)) == 0)
	return(EVH_OutputToExec);
      if(strcmp("PatternTool",  EV_NS(dloname)) == 0)
	return(EVH_OutputToPatTool);
    }
        // If the datalog output given is invalid, then return an invalid
        // datalog output type.
  return(EVH_InvalidDatalogOutputName);

}   // End module DatalogOutputNameIndex().

const char *PatStatusName (evh_pattern_status_type sn)
{
    switch (sn) {

    case EVH_SegName:		return "SegmentName";
    case EVH_NumSegs:		return "NumberOfSegments";
    case EVH_SegId:		return "SegmentId";
    case EVH_VSegId:		return "VSegmentId";
    case EVH_SeqStartAbs:	return "SequenceStartAddr";
    case EVH_SeqStopAbs:	return "SequenceStopAddr";
    case EVH_CpmStartLabel:	return "CpmStartLabel";
    case EVH_CpmStartAbs:	return "CpmStartAddr";
    case EVH_DpmStartLabel:	return "DpmStartLabel";
    case EVH_DpmStartAbs:	return "DpmStartAddr";
    case EVH_CpmStopLabel:	return "CpmStopLabel";
    case EVH_CpmStopAbs:	return "CpmStopAddr";
    case EVH_DpmStopLabel:	return "DpmStopLabel";
    case EVH_DpmStopAbs:	return "DpmStopAddr";
    case EVH_StopCountAct:	return "ActStopCount";
    case EVH_StopCountUser:	return "UserStopCount";
    case EVH_FailStatus:	return "FailStatus";
    case EVH_NumPatStatus:
    default:			return "Unknown";
    }
}

const char *PatSetupName (evh_pat_setup_type st) {
    switch (st) {
    case EVH_FailLimit:		return "FailLimit";
    case EVH_PatternStart:	return "PatternStart";
    case EVH_StopOnAddress:	return "StopOnAddress";
    case EVH_ABDivisor:  	return "ABDivisor";
    case EVH_StopOnCount:	return "StopOnCount";
    case EVH_IgnoreAddress:	return "IgnoreAddress";
    case EVH_IgnoreCount:	return "IgnoreCount";
    case EVH_IgnoreFails:	return "IgnoreFails";
    case EVH_NumPatSetups:
    default:			return "Unknown";
    }
}

const char *PatternStatusName (evh_execution_status sn)
{
    switch (sn) {
    case EVH_Pass:		return "Pass";
    case EVH_Fail:		return "Fail";
    case EVH_Continuous:	return "Continuous";
    case EVH_Looping:		return "Looping";
    case EVH_Running:		return "Running";
    default:			return "Unknown";
    }
}

const char *TriggerAlgName (evh_trigger_alg alg)
{
    switch (alg) {
    case EVH_HWT_Trigger:	return "Trigger";
    case EVH_HWT_Toggle:	return "Toggle";
    case EVH_HWT_Clear:		return "Clear";
    default:			return "Unknown";
    }
}

const char *TriggerIndexName (evh_trigger_index ti)
{
    switch (ti) {
    case EVH_TriggerAddr:	return "Address";
    case EVH_TriggerCount:	return "Count";
    case EVH_TimePhase:		return "Phase";
    case EVH_TriggerTCNum:	return "Tester Channel";
    case EVH_NumTriggerIndex:
    default:			return "Unknown";
    }
}

const char *UpdateSelectName (evh_obj_update_sel sel)
{
    switch (sel) {
    case EVH_UDLevels:		return "Levels";
    case EVH_UDPatSeq:		return "PatSeq";
    case EVH_UDThread:		return "Thread";
    case EVH_UDAll:		return "All";
    case EVH_NumUpdates:
    default:			return "Unknown";
    }
}

const char *ExecuteControlName (evh_execute_control exec)
{
    switch (exec) {
	case EVH_Normal:		return "Normal";
	case EVH_X2Both:		return "X2 Mode";
	case EVH_X2APass:		return "X2 Phase A";
	case EVH_X2BPass:		return "X2 Phase B";
	default:			return "Unknown";
    }
}

             // LTXtr07658 - New DatalogOutputNameIndex utility funtion to
             //  perform lookup of the datalog control on the name.
             //                                               TSM (12/7/99)    
evh_execute_control ExecuteControlNameIndex(char *ex_name)
{
  for(unsigned int index = 0; index <= EVH_MAX_EXECUTE_CONTROL_INDEX; ++index)
    {
      if(strcmp("Normal", EV_NS(ex_name)) == 0)
	return(EVH_Normal);
      if(strcmp("EVH_X2Both", EV_NS(ex_name)) == 0)
	return(EVH_X2Both);
      if(strcmp("X2 Phase A", EV_NS(ex_name)) == 0)
	return(EVH_X2APass);
      if(strcmp("X2 Phase B", EV_NS(ex_name)) == 0)
	return(EVH_X2BPass);
    }
        // If the execute control given is invalid, then return an invalid
        // execute control type.
  return(EVH_InvalidExecuteControlName);

}   // End module ExecuteControlNameIndex().

/* ***************************************************************************** */

struct evH_memory_lookup_t {
    evh_memory type;
    const char *DisplayName;
    const char *TokenName;
    const char *PreTokenName;
    boolean StartStop;
    boolean Enabled;
};

#define EVh_ApgEnable	FALSE
#define EVh_WFMem	""
#define EVh_WFToken	""
#define EVh_WFEnable	FALSE
#define EVh_TSMem	""
#define EVh_TSToken	""
#define EVh_TSEnable	FALSE
#define EVh_MMEnable	FALSE
#define EVh_DSEnable	TRUE
#define EVh_AspuEnable	FALSE
#define EVh_SEQEnable   TRUE


static struct evH_memory_lookup_t evH_mem_lookup[] = {
       { EVH_PATTERN,		"Pattern", 	"pattern",	"",		TRUE, 	TRUE },
       { EVH_TSSM,		EVh_TSMem, 	EVh_TSToken,	"",		TRUE, 	EVh_TSEnable },
       { EVH_WCM,		EVh_WFMem, 	EVh_WFToken,	"",		TRUE, 	EVh_TSEnable },
       { EVH_RESPONSE_LOG,	"ResponseLog", 	"response_log",	"",		TRUE, 	TRUE },
       { EVH_PATTERN_LOG,	"PatternLog", 	"pat_log",	"",		TRUE, 	TRUE },
       { EVH_MARKERS,		"Markers", 	"markers",	"",		TRUE, 	TRUE },
       { EVH_COMMAND_LINE,	"", 		"",		"",		TRUE, 	FALSE },
       { EVH_PIN_SETUP,		"", 		"",		"",		TRUE, 	FALSE },
       { EVH_SEQ,		"SequenceTable","seq",		"",		TRUE, 	EVh_SEQEnable },
       { EVH_CPM,		"CPM", 		"cpm",		"",		TRUE, 	TRUE },
       { EVH_DPM,		"DPM", 		"dpm",		"",		TRUE, 	TRUE },
       { EVH_PATTERN_SELECT,	"PatSelect", 	"pat_select",	"",		TRUE, 	TRUE },
       { EVH_ACTION_LOG,	"ACTIONLog",	"action_log",	"",		TRUE, 	TRUE },
       { EVH_EFM,		"EFM", 		"efm",		"",		TRUE, 	EVh_MMEnable },
       { EVH_APG,		"APG", 		"apg",   	"",		TRUE, 	TRUE },
       { EVH_APG_ALOG,		"ApgAddrLog", 	"apg_alog",	"",		TRUE, 	EVh_ApgEnable },
       { EVH_APG_TOP_SCRM,	"TopScrambler", "aps_top",	"",		TRUE, 	EVh_ApgEnable },
       { EVH_APG_SHADOW,	"ApgShadow", 	"apg_shadow",	"",		TRUE, 	FALSE },
       { EVH_APG_MAXTRIX,	"ApgMatrix", 	"APG_matrix",	"pin_setup",	FALSE, 	EVh_ApgEnable },
       { EVH_LEVELS,		"Levels", 	"levels",	"pin_setup",	FALSE, 	TRUE },
       { EVH_PIN_STATE,		"PinState", 	"pin_state",	"pin_setup",	FALSE, 	TRUE },
       { EVH_PMU,		"PMU", 		"PMU",		"pin_setup",	FALSE, 	TRUE },
       { EVH_PPMU,		"PPMU", 	"PPMU",		"pin_setup",	FALSE, 	FALSE },
       { EVH_DPS,		"DPS", 		"PS",		"pin_setup",	FALSE, 	TRUE },
       { EVH_ASPU_HR,		"ASPU-HR", 	"aspu_hr",	"pin_setup",	FALSE, 	EVh_AspuEnable },
       { EVH_CBIT,		"CBITs", 	"cbits",	"pin_setup",	FALSE, 	FALSE },
       { EVH_SS_MARKERS,	"SSMarkers", 	"ss_markers",	"",		FALSE, 	EVh_DSEnable },
       { EVH_HSIO_SDRAM,	"SDRAM",   "hsio_sdram",     "",  TRUE,   TRUE },
       { EVH_HSIO_BRAM,	"BRAM",   "hsio_bram",     "",  TRUE,   TRUE },
       { EVH_HSIO_TX_SEQUENCER, "TX SEQ",   "hsio_tx_sequencer",     "",  TRUE,   TRUE },
       { EVH_HSIO_RX_SEQUENCER, "RX SEQ",   "hsio_rx_sequencer",     "",  TRUE,   TRUE },
       { EVH_HSIO_SEQUENCER, "SEQUENCER",   "hsio_sequencer",     "",  FALSE,   TRUE },
       { EVH_MAX_MEMORY_ENTRY,	"", 		"",		"pin_setup",	FALSE, 	FALSE },
};


const char *evH_MemoryName (evh_memory mem)
{
    tr_assert ((mem >= 0) && (mem <= EVH_MAX_MEMORY_ENTRY) && (evH_mem_lookup[mem].type == mem));
    return evH_mem_lookup[mem].DisplayName;
}

const char *evH_MemoryToken (evh_memory mem)
{
    tr_assert ((mem >= 0) && (mem <= EVH_MAX_MEMORY_ENTRY) && (evH_mem_lookup[mem].type == mem));
    return evH_mem_lookup[mem].TokenName;
}

const char *evH_MemoryPreToken (evh_memory mem)
{
    tr_assert ((mem >= 0) && (mem <= EVH_MAX_MEMORY_ENTRY) && (evH_mem_lookup[mem].type == mem));
    return evH_mem_lookup[mem].PreTokenName;
}

boolean evH_StartStop (evh_memory mem)
{
    tr_assert ((mem >= 0) && (mem <= EVH_MAX_MEMORY_ENTRY) && (evH_mem_lookup[mem].type == mem));
    return evH_mem_lookup[mem].StartStop;
}

boolean evH_MemoryValid (evh_memory mem)
{
    tr_assert ((mem >= 0) && (mem <= EVH_MAX_MEMORY_ENTRY) && (evH_mem_lookup[mem].type == mem));
    return evH_mem_lookup[mem].Enabled;
}

             // LTXtr07658 - New EVH_DisplayType utility funtion to perform lookup 
             // of the display memory type based on the displytype name.
             //                                                      TSM (12/3/99)    
evh_memory evH_MemoryType(char *memory_name)
{
  for(unsigned int index = 0; index <= EVH_MAX_MEMORY_ENTRY; ++index)
    {
      if(strcmp(EV_NS(memory_name), evH_mem_lookup[index].DisplayName) == 0)
	return(evH_mem_lookup[index].type);
    }
        // If the memory name given is invalid, then return an invalid memory type.  
  return(EVH_MAX_MEMORY_ENTRY);
}   // End module evH_MemoryType().

evh_trigger_alg TriggerAlgorithmIndex(char *scope_trigger_name)
{
  for(unsigned int index = 0; index < EVH_HWT_MAX_Trigger_Algorithm; ++index)
    {
      if(strcmp(EV_NS(scope_trigger_name), TriggerAlgName(EVH_HWT_Trigger)) == 0)
	return(EVH_HWT_Trigger);
      if(strcmp(scope_trigger_name, TriggerAlgName(EVH_HWT_Toggle)) == 0)
	return(EVH_HWT_Toggle);
      if(strcmp(scope_trigger_name, TriggerAlgName(EVH_HWT_Clear)) == 0)
	return(EVH_HWT_Clear);
    }
   // If the algorithm name given is invalid, then return an invalid algorithm
  return(EVH_HWT_MAX_Trigger_Algorithm);

}   // End module TriggerAlgorithmIndex().


/* ***************************************************************************** */
/* Member fuction definitions for base class EVH_Setup                           */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_Setup::
EVH_Setup (BaseSymbol &obj, HWT_subunit index, unsigned state) : BaseSharedObject (), Parent (obj), type (index), status (state)
{
    TR_DEBUG3 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Setup::EVH_Setup (%s, %d, %d)", obj.Id (), (int) index, state);
}

EVH_Setup::
EVH_Setup (BaseSymbol &parent, const EVH_Setup &obj) : BaseSharedObject (), type (obj.type), status (obj.status), Parent (parent)
{
}


EVH_Setup::
~EVH_Setup ()
{
    Parent.SetNull(); 
}


BaseSymbol *EVH_Setup::
GetParent () const
{
    return Parent.dref ();
}


void EVH_Setup::
Notify ()
{
#if defined(PHASE_EV_LIB)
    EVO_Hardware *parent = (EVO_Hardware *)Parent.dref ();
    if (parent != NULL)
	parent -> Notify (EV_CHANGE_USER_MODE, type);
#endif
}

extern void EVH_SetVPtr(void * object, int sizeofobj, int type);

void EVH_Setup::
SetVPtr (int which) const 
{
     EVH_SetVPtr ((EVH_Setup *) this, sizeof (EVH_Setup), which);
} 

boolean EVH_Setup::
Execute ()
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Setup::Execute (%d)", type);
    boolean ret = TRUE;
#if defined(PHASE_EV_LIB)
    EVO_Hardware *parent = (EVO_Hardware *)GetParent ();
    if (parent != NULL) {
	tr_assert (parent -> GetType () == EV_HARDWARE);
	parent -> set_which_unit (type);
        extern int ev_i_am_object_mgr;
        if (ev_i_am_object_mgr == 0)
            ret = EV_Command (EXEC_HWTOOL, Parent);
    }
#endif
    return ret;
}

void EVH_Setup::
DebugDump__vtl (FILE * file, unsigned int indent, const char *) const 
{
	fprintf (file, "\n");
	fprintf (file, "%sParent Object : %s, type = %d, status = %d\n", 
			EV_NS(Indent (indent)), EV_NS((GetParent ()) -> GetFullName ()), type, status);
}

void EVH_Setup::
DebugDump (FILE * file, unsigned int indent, const char *selector) const 
{
	fprintf (file, "\n");
	fprintf (file, "%sParent Object : %s, type = %d, status = %d\n", 
			EV_NS(Indent (indent)), EV_NS((GetParent ()) -> GetFullName ()), type, status);
	SetVPtr (type);
	DebugDump__vtl (file, indent, selector);
}
#endif		// if !defined(PHASE_XS_EXEC)

#if defined(PHASE_XS_EXEC)
boolean EVH_Setup::
ExecCommand()
{
    switch(type) {
        case EVH_HWT_CommandLine: 	return ((EVH_CommandLine *)this) -> Execute__vtl();
        case EVH_HWT_Display: 		return ((EVH_Display *)this) -> Execute__vtl();
        case EVH_HWT_Execute: 		return ((EVH_Execute *)this) -> Execute__vtl();
        case EVH_HWT_ScopeTrigger: 	return ((EVH_ScopeTrigger *)this) -> Execute__vtl();
        case EVH_HWT_ObjUpdate: 	return ((EVH_ObjectUpdate *)this) -> Execute__vtl();
        default:
            break;
    }
    return FALSE;
}
#endif

/* ***************************************************************************** */
/*	        Member fuction definitions for class EVH_CommandLine             */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_CommandLine::
EVH_CommandLine (BaseSymbol &parent)
  : EVH_Setup (parent, EVH_HWT_CommandLine, 0),
    Commands (BASE_SHARED_SHMINFO), NextCommand (0), From (EVh_CL_USE_LAST),
    To (EVh_CL_USE_LAST), CommandDepth (EVh_CL_DEF_DEPTH)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_CommandLine::EVH_CommandLine()");
    (void) Commands[CommandDepth - 1];
}

EVH_CommandLine::
EVH_CommandLine (BaseSymbol &parent, const EVH_CommandLine & obj)
  : EVH_Setup (parent, obj),
    Commands (BASE_SHARED_SHMINFO), NextCommand (obj.NextCommand),
    From (obj.From), To (obj.To), CommandDepth (obj.CommandDepth)
{
		/* Do a deep copy of command strings or it is crash code */
    for (int ii = 0; ii < CommandDepth; ii++) {
	const char *str = obj.GetCommand (ii);
	if (str != NULL) {
	  // As part of replacement of shmptr with templates, I replaced the
	  // Commands array with a Chrptr1dArray, which is an array of 
	  // sm_chrptr -- let it do the strcpy for us -- diana.
	  Commands[ii].strcpy(str, BASE_SHARED_SHMINFO);
	}
    }
}

EVH_CommandLine::
~EVH_CommandLine ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_CommandLine::~EVH_CommandLine()");
    for (int ii = 0; ii < CommandDepth; ii++) {
	const char *str = Commands[ii].dref ();
	if (str != NULL) {
	    Commands[ii].free ();
	    Commands[ii].Zap ();
	}
    }
}

int EVH_CommandLine::
GetActualIndex (int which) const
{
    if (which == EVh_CL_USE_NEXT)
	return NextCommand % CommandDepth;
    if (which == EVh_CL_USE_LAST)
	return (NextCommand - 1) % CommandDepth;
    if ((which > (NextCommand - CommandDepth)) && (which <= CommandDepth))
    	return which % CommandDepth;
    return -1;
}

void EVH_CommandLine::
SetCommandDepth (int new_depth)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_CommandLine::SetCommandDepth (%d)", new_depth);
    if (new_depth > 0) {
	CommandDepth = new_depth;
	(void) Commands[CommandDepth - 1];		/* PreSize */
	Notify ();
    }
}

int EVH_CommandLine::
GetCommandDepth () const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "EXIT  EVH_CommandLine::GetCommandDepth () = %d", CommandDepth);
    return CommandDepth;
}


boolean EVH_CommandLine::
SetCommand (const char *str, int which)
{
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_CommandLine::SetCommand (%s, %d)",
	(str == NULL) ? EVh_NULL_STR : str, which);
    int act = GetActualIndex (which);
    if (ValidIndex (act) && (str != NULL)) {
	const char *prev = Commands[act].dref ();
	if (prev != NULL)
	    Commands[act].free ();

	// Commands array with a Chrptr1dArray, which is an array of 
	// sm_chrptr -- let it do the strcpy for us -- diana.
	Commands[act].strcpy(str, BASE_SHARED_SHMINFO);
	
	if (act == (NextCommand % CommandDepth))
	    NextCommand++;
	Notify ();
	return TRUE;
    }
    return FALSE;
}

const char *EVH_CommandLine::
GetCommand (int which) const
{
    const char *ret = NULL;
    int act = GetActualIndex (which);
    if (ValidIndex (act)) {
	ret = Commands[act].dref ();
	if (ret == NULL) {
    	    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "EXIT  EVH_CommandLine::GetCommand (%d) = \"\"", which);
	    return "";
	}
    }
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_0, FALSE, "EXIT  EVH_CommandLine::GetCommand (%d) = %s", which, (ret == NULL) ? EVh_NULL_STR : ret);
    return ret;
}


boolean EVH_CommandLine::
SetExecRange (int from, int to)
{
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_CommandLine::SetExecRange (%d, %d)", from, to);
    int from_act = GetActualIndex (from);
    int to_act = GetActualIndex (to);

    if ((from_act >= 0) && (to_act >= 0)) {
	From = (from == EVh_CL_USE_LAST) ? NextCommand - 1 : from;
	To = (to == EVh_CL_USE_LAST) ? NextCommand - 1 : to;
	Notify ();
	return TRUE;
    }
    return FALSE;
}

void EVH_CommandLine::
DebugDump__vtl (FILE * file, unsigned int indent, const char *) const 
{
    fprintf (file, "%sEVH_CommandLine - NextCommand %d, From %d, To %d, CommandDepth %d\n", 
			EV_NS(Indent (indent)), NextCommand, From, To, CommandDepth);
    int start = NextCommand - CommandDepth - 1;
    if (start < 0) start = 0;
    for (int ii = start; ii < NextCommand; ii++) {
	const char *str = GetCommand (ii);
	if (str != NULL)
	    fprintf (file, "%s%3d> \"%s\"\n", EV_NS(Indent (indent + 1)), ii, EV_NS(str));
    }
}
#endif		// if !defined(PHASE_XS_EXEC)

#if defined(PHASE_XS_EXEC) 
boolean EVH_CommandLine::
Execute__vtl ()
{
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_CommandLine::Execute__vtl (), From = %d, To = %d", From, To);

    FILE *FileID = get_execfp( IO_HWT, stdout );

    for (int ii = From; ii <= To; ii++) {
	const char *str = GetCommand (ii);
	if (str != NULL) {
/*	    fprintf (FileID, "\nCommand: %s\n", str); */
	    evH_dispatch_command ((char *)str, FileID);
	}
    }
    return TRUE;
}
#endif

/* ***************************************************************************** */
/* Member functions for class EVH_DisplayRow                                     */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_DisplayRow::
EVH_DisplayRow (EVH_Display &parent) : BaseSharedObject (), Parent (parent), 
			MemType (EVH_PATTERN), PinGroup (), Start (), Stop ()
{
}

EVH_DisplayRow::
EVH_DisplayRow (EVH_Display &parent, const EVH_DisplayRow &other) : BaseSharedObject (), Parent (parent),
		MemType (other.MemType), PinGroup (), Start (), Stop ()
{
    const Expr *other_ee = other.GetPinExpr ();
    if (other_ee != NULL) {
	Expr *ee = new(BASE_SHARED_SHMINFO) Expr (*other_ee);
	PinGroup = *ee;
    }
    other_ee = other.GetStartExpr ();
    if (other_ee != NULL) {
	Expr *ee = new(BASE_SHARED_SHMINFO) Expr (*other_ee);
	Start = *ee;
    }
    other_ee = other.GetStopExpr ();
    if (other_ee != NULL) {
	Expr *ee = new(BASE_SHARED_SHMINFO) Expr (*other_ee);
	Stop = *ee;
    }
}

EVH_DisplayRow::
~EVH_DisplayRow ()
{
    Expr *ee = PinGroup.dref ();
    if (ee != NULL) {
	delete ee;
	PinGroup.SetNull(); 
    }
    ee = Start.dref ();
    if (ee != NULL) {
	delete ee;
	Start.SetNull(); 
    }
    ee = Stop.dref ();
    if (ee != NULL) {
	delete ee;
	Stop.SetNull(); 
    }
}

EVH_Display *EVH_DisplayRow::
GetParent () const
{
    return Parent.dref ();
}

boolean EVH_DisplayRow::
StartValid () const
{
    return evH_StartStop (MemType);
}

boolean EVH_DisplayRow::
StopValid () const
{
    return evH_StartStop (MemType);
}

evh_memory EVH_DisplayRow::
GetMemType () const
{
    return MemType;
}

void EVH_DisplayRow::
Notify ()
{
#if defined(PHASE_EV_LIB)
    EVH_Display *parent = Parent.dref ();
    if (parent != NULL)
	parent -> Notify ();
#endif
}

void EVH_DisplayRow::
SetMemType (evh_memory memtype)
{
    if (evH_MemoryValid (memtype)) {
    	MemType = memtype;
	Notify ();
    }
}

const Expr *EVH_DisplayRow::
GetPinExpr () const
{
    return PinGroup.dref ();
}

Expr *EVH_DisplayRow::
ObtainPinExpr ()
{
    Expr *ee = PinGroup.dref ();
    if (ee == NULL) {
	ee = new(BASE_SHARED_SHMINFO) Expr ();
	ee -> FixType (EXPR_PIN);
	PinGroup = *ee;
	Notify ();
    }
    return ee;
}

const Expr *EVH_DisplayRow::
GetStartExpr () const
{
    return Start.dref ();
}

Expr *EVH_DisplayRow::
ObtainStartExpr ()
{
    Expr *ee = Start.dref ();
    if (ee == NULL) {
	ee = new(BASE_SHARED_SHMINFO) Expr ();
	Start = *ee;
	Notify ();
    }
    return ee;
}

const Expr *EVH_DisplayRow::
GetStopExpr () const
{
    return Stop.dref ();
}

Expr *EVH_DisplayRow::
ObtainStopExpr ()
{
    Expr *ee = Stop.dref ();
    if (ee == NULL) {
	ee = new(BASE_SHARED_SHMINFO) Expr ();
	Stop = *ee;
	Notify ();
    }
    return ee;
}

boolean EVH_DisplayRow::
Execute ()
{
#if defined(PHASE_EV_LIB)
    EVH_Display *parent = GetParent ();
    tr_assert (parent != NULL);
    int RowNum = parent -> FindRow (this);
    if (RowNum >= 0) {
	if (parent -> ReadPtr > (parent -> WritePtr - EVH_MAX_EXEC_BUFF)) {
	    parent -> ExecBuffer[parent -> WritePtr % EVH_MAX_EXEC_BUFF] = RowNum;
	    parent -> WritePtr++;		/* S/B last thing before parent is executed */
	}
	return parent -> Execute ();		/* Incase Ev_exec went away, we still try even if buffer is full */
    }
#endif
    return FALSE;
}

void EVH_DisplayRow::
DebugDump (FILE *fp, int indent) const
{
    EVH_Display *parent = GetParent ();
    tr_assert (parent != NULL);
    const Expr *ee = GetPinExpr ();
    const char *PinStr = (ee != NULL) ? ee -> GetString () : NULL;
    ee = GetStartExpr ();
    const char *StartStr = (ee != NULL) ? ee -> GetString () : NULL;
    ee = GetStopExpr ();
    const char *StopStr = (ee != NULL) ? ee -> GetString () : NULL;
    fprintf (fp, "%s%3d = %s, PinGroup %s, Start %s, Stop %s\n", EV_NS(Indent (indent)), parent -> FindRow (this),
		EV_NS(evH_MemoryName (MemType)), EV_NS((PinStr != NULL) ? PinStr : EVh_NULL_STR), 
		EV_NS((StartStr != NULL) ? StartStr : EVh_NULL_STR), EV_NS((StopStr != NULL) ? StopStr : EVh_NULL_STR));
}
#endif		// if !defined(PHASE_XS_EXEC)

/* ***************************************************************************** */
/* Member functions for class EVH_Display                                        */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_Display::
EVH_Display (BaseSymbol &parent)
  : EVH_Setup (parent, EVH_HWT_Display, 0),
    DefPins (), DRows (BASE_SHARED_SHMINFO), WritePtr (0), ReadPtr (0)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::EVH_Display ()");
    memset (ExecBuffer, char (0), sizeof (ExecBuffer));
}

EVH_Display::
EVH_Display (BaseSymbol &parent, const EVH_Display &obj)
  : EVH_Setup (parent, obj), 
    DefPins (), DRows (BASE_SHARED_SHMINFO), WritePtr (0), ReadPtr (0)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::EVH_Display (const EVH_Display &)");
    memset (ExecBuffer, char (0), sizeof (ExecBuffer));
    int NumOther = obj.DRows.LargestDefined () + 1;
    if (NumOther > 0)
	(void) DRows[NumOther - 1];
    for (int ii = 0; ii < NumOther; ii++) {
	const EVH_DisplayRow *other = obj.GetRow (ii);
	if (other != NULL) {
	    EVH_DisplayRow *row = new(BASE_SHARED_SHMINFO) EVH_DisplayRow (*this, *other);
	    DRows[ii] = *row;
	}
    }
    const Expr *otherPins = obj.GetDefPinExpr ();
    if (otherPins != NULL) {
	Expr *ee = new(BASE_SHARED_SHMINFO) Expr (*otherPins);
	DefPins = *ee;
    }
}

EVH_Display::
~EVH_Display ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::~EVH_Display ()");

    int num_rows = DRows.LargestDefined () + 1;
    for (int ii = 0; ii < num_rows; ii++) {
	EVH_DisplayRow *row = (EVH_DisplayRow *)GetRow (ii);
	if (row != NULL) {
	    delete row;
	    DRows[ii].Zap ();
	}
    }
}

int EVH_Display::
FindRow (const EVH_DisplayRow *row) const
{
   if (row != NULL) {
	return DRows.FindPtr (EVH_DisplayRowPtr(row));
   }
   return -1;
}

int EVH_Display::
NumRows () const
{
    return DRows.LargestDefined () + 1;
}

const Expr *EVH_Display::
GetDefPinExpr () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::GetDefPinExpr ()");
    const Expr *ee = DefPins.dref ();
    return ee;
}

Expr *EVH_Display::
ObtainDefPinExpr ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::ObtainDefPinExpr ()");
    Expr *ee = DefPins.dref ();
    if (ee == NULL) {
	ee = new(BASE_SHARED_SHMINFO) Expr ();
	ee -> FixType (EXPR_PIN);
	DefPins = *ee;
	Notify ();
    }
    return ee;
}

const EVH_DisplayRow *EVH_Display::
GetRow (int which) const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::GetRow (%d)", which);
    if (ValidRow (which))
	return DRows[which].dref ();
    return NULL;
}
             // LTXtr07658 - New EVH_Display::GetRow() method to return non-constant
             // value so non-constant methods may be invoked 
             //                                                      TSM (11/19/99)    
EVH_DisplayRow *EVH_Display::GetRow(int which)
{
  TR_DEBUG1(HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::GetRow (%d)", which);

  if(ValidRow(which))
    return(DRows[which].dref());

  return(NULL);

}    // End method EVH_Display::GetRow().

EVH_DisplayRow *EVH_Display::
ObtainRow (int which)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::ObtainRow (%d)", which);
    if (which >= 0) {
	EVH_DisplayRow *row = DRows[which].dref ();
	if (row == NULL) {
	    row = new(BASE_SHARED_SHMINFO) EVH_DisplayRow (*this);
	    DRows[which] = *row;
	    Notify ();
	}
	return row;
    }
    return NULL;
}

void EVH_Display::
ClearRow (int which)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::ClearRow (%d)", which);
    if (ValidRow (which)) {
	EVH_DisplayRow *row = DRows[which].dref ();
	if (row != NULL) {
	    delete row;
	    DRows[which].Zap ();
	    Notify ();
	}
    }
}

void EVH_Display::
DeleteRow (int which)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::DeleteRow (%d)", which);
    if (ValidRow (which)) {
	EVH_DisplayRow *row = DRows[which].dref ();
	if (row != NULL) {
	    delete row;
	    DRows[which].Zap ();
	}
	DRows.Squeeze (which);
	Notify ();
    }
}

void EVH_Display::
InsertRow (int which)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::InsertRow (%d)", which);
    if (which >= 0) {
	DRows.Skootch (which);
	Notify ();
    }
}

void EVH_Display::
DebugDump__vtl (FILE * file, unsigned int indent, const char *) const 
{
    int num_rows = NumRows ();
    fprintf (file, "%sEVH_Display - NumRows %d, WritePtr %d, ReadPtr %d\n", EV_NS(Indent (indent)), num_rows, WritePtr, ReadPtr);
    fprintf (file, "%sDefaultPins = %s\n", EV_NS(Indent (indent)), EV_NS(GetDefPinExpr () -> Id ()));
    for (int ii = 0; ii < num_rows; ii++) {
	const EVH_DisplayRow *row = GetRow (ii);
	if (row != NULL)
	    row -> DebugDump (file, indent + 1);
    }
}

#endif		// if !defined(PHASE_XS_EXEC)

#if defined(PHASE_XS_EXEC)
boolean EVH_Display::
Execute__vtl ()
{
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Display::Execute () - WritePtr = %d, ReadPtr = %d", WritePtr, ReadPtr);

    if (ReadPtr > WritePtr)
	return FALSE;				/* It's possible for too many requests to be made */

    int RowToExec = ExecBuffer[ReadPtr++ % EVH_MAX_EXEC_BUFF];
    const EVH_DisplayRow *row = GetRow (RowToExec);
    if (row != NULL) {
	evh_memory MemType = row -> GetMemType ();
	const Expr *PinExpr = row -> GetPinExpr ();
	const char *PinName = ((PinExpr != NULL) && (EV_Pgid (PinExpr -> GetPgid ()).Valid ())) ? PinExpr -> GetString () : NULL;
	if (PinName == NULL) {			/* GetDefault expression */
	    PinExpr = GetDefPinExpr ();
	    if ((PinExpr != NULL) && (EV_Pgid (PinExpr -> GetPgid ()).Valid ()))
		PinName = PinExpr -> GetString ();
	    if (PinName == NULL)
		return FALSE;
	}

	char buff[2048];
	if (row -> StartValid ()) {
	    const Expr *ee = row -> GetStartExpr ();
	    const char *StartStr = (ee != NULL) ? ee -> GetString () : NULL;
	    if (StartStr == NULL) {
		fprintf (stdout, "Display %s, row %d : Please enter Start condition.\n", EV_NS(evH_MemoryName (MemType)), RowToExec);
		return FALSE;
	    }
	    ee = row -> GetStopExpr ();
	    const char *StopStr = (ee != NULL) ? ee -> GetString () : NULL;

	    sprintf (buff, "%s (%s) (%s) (%s)", EV_NS(evH_MemoryToken (MemType)), EV_NS(PinName), EV_NS(StartStr), EV_NS((StopStr != NULL) ? StopStr : "1"));
	}
	else {
	    const char *PreTok = evH_MemoryPreToken (MemType);
            if ((PreTok != NULL) && (strlen (PreTok) > 1))
	    	sprintf (buff, "%s (%s) %s", EV_NS(PreTok), EV_NS(PinName), EV_NS(evH_MemoryToken (MemType)));
	    else
	    	sprintf (buff, "%s (%s)", EV_NS(evH_MemoryToken (MemType)), EV_NS(PinName));
	}

	FILE *FileID = get_execfp( IO_HWT, stdout );

/*	fprintf (FileID, "\nCommand: %s\n", buff); */
	evH_dispatch_command (buff, FileID);
    }
    
    return TRUE;
}
#endif

/* ***************************************************************************** */
/* Member functions for class EVH_Execute                                        */ 
/* ***************************************************************************** */
#if !defined(PHASE_XS_EXEC)
EVH_Execute::
EVH_Execute (BaseSymbol &parent)
  : EVH_Setup (parent, EVH_HWT_Execute, 0), ExecState (EVH_ExecPat), 
    ExecStatus (EVH_Pass), StatusStr (BASE_SHARED_SHMINFO), DLControl (EVH_NoLogging), 
    DLOutput (EVH_OutputToExec), Setups (BASE_SHARED_SHMINFO), StatusTC (0), 
    ExecControl (EVH_Normal), ExecMode (EVH_Normal), segen_data (0), segment_display (0)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Execute::EVH_Execute ()");
}

EVH_Execute::
EVH_Execute (BaseSymbol &parent, const EVH_Execute & obj)
  : EVH_Setup (parent, obj),  
    ExecState (EVH_ExecPat), ExecStatus (EVH_Pass), StatusStr (BASE_SHARED_SHMINFO),
    DLControl (obj.DLControl), DLOutput (obj.DLOutput), Setups (BASE_SHARED_SHMINFO), 
    StatusTC (0), ExecControl (obj.ExecControl), ExecMode (obj.ExecMode), 
    segen_data (obj.segen_data), segment_display (obj.segment_display)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute:EVH_Execute (const EVH_Exexcute &)");
    for (int ii = 0; ii < EVH_NumPatSetups; ii++) {
	const Expr *ee = obj.GetSetupExpr (evh_pat_setup_type (ii));
	if (ee != NULL) {
	    Expr *temp = new(BASE_SHARED_SHMINFO) Expr (*ee);
	    Setups[ii] = *temp;
	}
    }
}

EVH_Execute::
~EVH_Execute ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::~EVH_Execute()");
    int ii = 0;
    for (ii = 0; ii < EVH_NumPatStatus; ii++) {
	if (StatusStr[ii].dref () != NULL) {
	    StatusStr[ii].free ();
	    StatusStr[ii].Zap ();
	}
    }
    for (ii = 0; ii < EVH_NumPatSetups; ii++) {
	Expr *ee = Setups[ii].dref ();
	if (ee != NULL) {
	    delete ee;
	    Setups[ii].Zap ();
	}
    }
}

boolean EVH_Execute::
Loop ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::Loop ()");
#if defined(PHASE_EV_LIB)
    ExecState = EVH_LoopPat;
    return Execute ();
#else
    return TRUE;
#endif
}

boolean EVH_Execute::
Halt ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::Halt ()");
#if defined(PHASE_EV_LIB)
    ExecState = EVH_Halt;
    if (ExecStatus != EVH_Running)
	return Execute ();
#endif
    return TRUE;
}

boolean EVH_Execute::
Verify ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::Verify ()");
#if defined(PHASE_EV_LIB)
    ExecState = EVH_PatVerify;
    return Execute ();
#else
    return TRUE;
#endif
}

evh_execution_status EVH_Execute::
GetExecStatus () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::GetExecStatus ()");
    return ExecStatus;
}

const char *EVH_Execute::
GetStatusStr (evh_pattern_status_type ptype) const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::GetStatusStr (%s)", PatStatusName (ptype));
    if ((ExecState != EVH_Refresh) && (EV_CURTP -> Stage2 () -> HWStatusOutOfDate ())) {
	((EVH_Execute *) this) -> ExecState = EVH_Refresh;
	(void) (((EVH_Execute *) this) -> Execute ());
    }
    ((EVH_Execute *) this) -> UpdateStatusStrs ();
    return StatusStr[ptype].dref ();
}

void EVH_Execute::
SetExecStr (evh_pattern_status_type ptype, int value)
{
    char buff[128];
    sprintf (buff, "%d", value);
    SetExecStr (ptype, buff);
}

void EVH_Execute::
SetExecStr (evh_pattern_status_type ptype, const char *str)
{
  
  // As part of replacement of shmptr with templates, I replaced the StatusStr
  // array with a Chrptr1dArray, which is an array of sm_chrptr -- let it do the
  // strcpy for us -- diana.
  StatusStr[ptype].strcpy(str, BASE_SHARED_SHMINFO);
  Notify ();
}

evh_datalog_control EVH_Execute::
GetDLControl () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::GetDLControl ()");
    return DLControl;
}

void EVH_Execute::
SetDLControl (evh_datalog_control dlc)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::SetDLControl (%s)", DatalogControlName (dlc));
    DLControl = dlc;
    Notify ();
}

evh_datalog_output EVH_Execute::
GetDLOutput () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::GetDLOutput ()");
    return DLOutput;
}

void EVH_Execute::
SetDLOutput (evh_datalog_output dlo)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::SetDLOutput (%s)", DatalogOutputName (dlo));
    DLOutput = dlo;
    Notify ();
}

evh_execute_control EVH_Execute::
GetExecuteControl () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::GetExecuteControl ()");
    return ExecControl;
}

void EVH_Execute::
SetExecuteControl (evh_execute_control exec)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Execute::SetExecuteControl (%s)", ExecuteControlName (exec));
    ExecControl = exec;
#if defined(PHASE_EV_LIB)
    ExecState = EVH_SetExecControl;
    (void) Execute ();
#endif
}

const Expr *EVH_Execute::
GetSetupExpr (evh_pat_setup_type stype) const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::GetSetupExpr (%s)", PatSetupName (stype));
    return Setups[stype].dref ();
}

Expr *EVH_Execute::
ObtainSetupExpr (evh_pat_setup_type stype)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_Exexcute::ObtainSetupExpr (%s)", PatSetupName (stype));
    Expr *ee = Setups[stype].dref ();
    if (ee == NULL) {
	ee = new(BASE_SHARED_SHMINFO) Expr ();
	Setups[stype] = *ee;
	switch (stype) {
    	case EVH_StopOnAddress:
    	case EVH_IgnoreAddress:
	    ee -> FixType (EXPR_PAT_LABEL);
	    break;
	case EVH_FailLimit:
	case EVH_ABDivisor:
    	case EVH_StopOnCount:
    	case EVH_IgnoreCount:
	    ee -> FixType (EXPR_INTEGER);
	    break;
	case EVH_IgnoreFails:
	    ee -> FixType (EXPR_BOOLEAN);
	    break;
    	case EVH_PatternStart:
    	case EVH_NumPatSetups:
	default:
	    break;
	}
	Notify ();
    }
    return ee;
}
#endif		// if !defined(PHASE_XS_EXEC)

struct evH_fail_status_lookup_t {
    int bit;
    const char *str;
    int ftype;
};

struct evH_fail_status_lookup_t evH_fail_lookup[] = {
    {	0x40000,	"DF ",	-1	},
// TEMPORARY FIX TO IGNORE STOP_MICRO_INST_FAIL BIT STUCK ON
//    {	0x20000,	"IF ", 	STOP_MICRO_INST_FAIL	},
    {	0x10000,	"FF ", 	PATTERN_EXECUTION_FAIL	}
};

// A pointer to this is stored in shared memory in TestProg_Stage2
// As part of shmptr replacement with templates, make this a BaseSharedObject.
// That way it can do memory allocation for us too -- diana
class evH_StatusCacheRec : public BaseSharedObject {
public:
  evH_StatusCacheRec() {};
  
    char CpmStartLabel[256];
    char DpmStartLabel[256];
    char CpmStopLabel[256];
    char DpmStopLabel[256];
    char ApgStopLabel[256];
    char SegName[256];
    int NumSegs;
    int SegId;
    int VSegId;
    int SeqStartAbs;
    int SeqStopAbs;
    int CpmStartAbs;
    int DpmStartAbs;
    int CpmStopAbs;
    int DpmStopAbs;
    int ApgStopAbs;
    int StopCountA;
    int StopCountB;
    int FailWord; 
    ev_RTLS_func_fail_type FailType;
    int ExecMode;
    int Spare1;
    int Spare2;
};

void EVh_InitStatusRec(evH_StatusCacheRec *Rec)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_6, FALSE, "Initialising Status Rec ...");
    memset(Rec->CpmStartLabel, '\0', sizeof(Rec->CpmStartLabel));
    memset(Rec->DpmStartLabel, '\0', sizeof(Rec->DpmStartLabel));
    memset(Rec->CpmStopLabel, '\0', sizeof(Rec->CpmStopLabel));
    memset(Rec->DpmStopLabel, '\0', sizeof(Rec->DpmStopLabel));
    memset(Rec->ApgStopLabel, '\0', sizeof(Rec->ApgStopLabel));
    memset(Rec->SegName, '\0', sizeof(Rec->SegName));
    Rec->NumSegs = 0;
    Rec->SegId = 0;
    Rec->VSegId = 0;
    Rec->SeqStartAbs = 0;
    Rec->SeqStopAbs = 0;
    Rec->CpmStartAbs = 0;
    Rec->DpmStartAbs = 0;
    Rec->CpmStopAbs = 0;
    Rec->DpmStopAbs = 0;
    Rec->ApgStopAbs = 0;
    Rec->StopCountA = 0;
    Rec->StopCountB = 0;
    Rec->FailWord = 0;
    Rec->FailType = PATTERN_EXECUTION_PASS;
    Rec->ExecMode = EVH_Normal;
    Rec->Spare1 = 0;
    Rec->Spare2 = 0;
}


ev_RTLS_func_fail_type EVh_GetFailType (int FailWord)
{
    for (int ii = 0; ii < EV_DIM (evH_fail_lookup); ii++)
	if ((FailWord & evH_fail_lookup[ii].bit) && (evH_fail_lookup[ii].ftype >= 0))
	    return ev_RTLS_func_fail_type (evH_fail_lookup[ii].ftype);
    return PATTERN_EXECUTION_PASS;
}

static void evH_GetAdjustedRec (const evH_StatusCacheRec &Ref, evH_StatusCacheRec &Rec)
{
    memcpy (reinterpret_cast<void*>(&Rec), &Ref, sizeof (evH_StatusCacheRec));
    switch (Rec.ExecMode) {
	case EVH_X2APass:
	    Rec.StopCountA = (Rec.StopCountA * 2) - 1;
	    Rec.StopCountB = (Rec.StopCountB * 2) - 1;
	    break;
	case EVH_X2BPass:
	    Rec.StopCountA *= 2;
	    Rec.StopCountB *= 2;
	    break;
	case EVH_Normal:
	case EVH_X2Both:
	default:
	    break;
    }
}


#if !defined(PHASE_XS_EXEC)
void EVH_Execute::
UpdateStatusStrs ( boolean update )
{
    if (StatusTC < EV_CURTP -> Stage2 () -> GetStatusTC () || update ) {
    	TR_DEBUG3 (HARDWARE_SUPPORT, BIT_8, 0, "UpdateStatusStrs () StatusTC = %d, SWStatusTC = %d, HWStatusTC = %d",
		StatusTC,  EV_CURTP -> Stage2 () -> GetStatusTC (),  EV_CURTP -> Stage2 () -> GetHardwareTC ());
	evH_StatusCacheRecPtr &RecPtr = EV_CURTP -> Stage2 () -> GetHWStatus ();
	evH_StatusCacheRec *SRec = (evH_StatusCacheRec *) RecPtr.dref ();
	if (SRec != NULL) {
	    evH_StatusCacheRec &Rec = SRec[segment_display];
	    evH_StatusCacheRec AdjRec;
	    evH_GetAdjustedRec (Rec, AdjRec);

	    SetExecStr (EVH_SegName, AdjRec.SegName);
	    SetExecStr (EVH_NumSegs, AdjRec.NumSegs);
	    SetExecStr (EVH_SegId, AdjRec.SegId);
	    SetExecStr (EVH_VSegId, AdjRec.VSegId);
	    SetExecStr (EVH_SeqStartAbs, AdjRec.SeqStartAbs);
	    SetExecStr (EVH_SeqStopAbs, AdjRec.SeqStopAbs);
	    SetExecStr (EVH_CpmStartLabel, AdjRec.CpmStartLabel);
	    SetExecStr (EVH_CpmStartAbs, AdjRec.CpmStartAbs);
	    SetExecStr (EVH_DpmStartLabel, AdjRec.DpmStartLabel);
	    SetExecStr (EVH_DpmStartAbs, AdjRec.DpmStartAbs);
	    SetExecStr (EVH_CpmStopLabel, AdjRec.CpmStopLabel);
	    SetExecStr (EVH_CpmStopAbs, AdjRec.CpmStopAbs);
	    SetExecStr (EVH_DpmStopLabel, AdjRec.DpmStopLabel);
	    SetExecStr (EVH_DpmStopAbs, AdjRec.DpmStopAbs);
	    SetExecStr (EVH_StopCountAct, AdjRec.StopCountA);
	    SetExecStr (EVH_StopCountUser, AdjRec.StopCountB);

	    char buff[ExecStrMaxSize];
	    buff[0] = '\0';
	    switch (AdjRec.FailType) {
  	    case PATTERN_EXECUTION_PASS:
		strcat (buff, "Pass ");
		break;
  	    case EXTERNAL_SYNC_TIMEOUT_FAIL:
		strcat (buff, "External Fail - ");
		break;
  	    case CONTINUOUS_MODE_FAIL:
		strcat (buff, "Continuous Fail - ");
		break;
  	    case STOP_MICRO_INST_FAIL:
		strcat (buff, "Instruction Fail - ");
		break;
  	    case PATTERN_EXECUTION_FAIL:
		strcat (buff, "Fail - ");
		break;
  	    case PATTERN_IN_CONTINUOUS_MODE:
		strcat (buff, "In Continuous - ");
		break;
	    default:
		break;
	    }
	    for (int ii = 0; ii < EV_DIM (evH_fail_lookup); ii++)
		if (AdjRec.FailWord & evH_fail_lookup[ii].bit)
		    strcat (buff, evH_fail_lookup[ii].str);
	    if (AdjRec.ExecMode != EVH_Normal) {
		strcat (buff, "     - ");
		strcat (buff, ExecuteControlName (evh_execute_control (AdjRec.ExecMode)));
	    }
	    SetExecStr (EVH_FailStatus, buff);

	    StatusTC = EV_CURTP -> Stage2 () -> GetStatusTC ();
	}
    }
}
#endif		// if !defined(PHASE_XS_EXEC)

/* ***************************************************************************** */
#if defined(PHASE_XS_EXEC)
#include <rtts_stubs.h>


#define EVx_MODE_REG		TSSMODE
#define EVx_DPM_START		DPMSTART
#define EVx_FCOUNT_REG		TSFCDA	// Used in Single Pass datalog mode for back tracing all the fail counts.
#define EVx_RESTART_END		1

#define EVx_FAIL_REG		TSFS
#define EVx_SMD_REG		IGTSMD

#define EVx_CPM_START		IGSTART
#define EVx_STOPA_REG		TSTCA
#define EVx_STOPB_REG		TSTCB
#define EVx_FCPTR_REG		TSFCP

static void SetPatternInX2Mode ()
{
    tr_write_int (EXECMODE, ~0, EVr_EXECMD_WP | 0x1, TR_SECURITY_CODE);
}

static void SetPatternInNormalMode ()
{
    tr_write_int (EXECMODE, ~0, EVr_EXECMD_WP, TR_SECURITY_CODE);
}

static void SetACycle ()
{
}

static void SetBCycle ()
{
}

static void UpdateExecControl (evh_execute_control ExecControl)
{
    if ((ev_ts != NULL) && (ev_ts -> UserConfig.tester_type & (EVs_FDM_G | EVs_DM))) {
        switch (ExecControl) {
	case EVH_Normal:
	    SetPatternInNormalMode ();
	    break;
	case EVH_X2Both:
	    SetPatternInX2Mode ();
	    break;
	case EVH_X2APass:
	    SetPatternInX2Mode ();
	    SetACycle ();
	    break;
	case EVH_X2BPass:
	    SetPatternInX2Mode ();
	    SetBCycle ();
	    break;
	default:
	    break;
 	}
    }
}


static int evH_GetAdjustedOffset (int offset, int ExecMode)
{ 
    switch (ExecMode) {
            case EVH_X2APass:		return offset * 2;
            case EVH_X2BPass:		return (offset * 2) + 1;
            case EVH_Normal:
            case EVH_X2Both:
            default:			return offset;
    }
}

const char *EVh_FormatLabelStr (char *str, int Addr, int PType, int ExecMode)
{
    tr_assert (str != NULL);
    const char *return_evo_str = NULL;
    str[0] = '\0';
    int Pid = 0;
    int Offset = 0;
    switch (PType) {
    case EVr_DPM:
	Pid = ev_PT_size (TPA_0, EVr_DPM_REV_LOOKUP, Addr, &Offset, NULL);
	Offset = evH_GetAdjustedOffset (Offset, ExecMode);
	break;
    case EVr_CPM:
	Pid = ev_PT_size (TPA_0, EVr_CPM_REV_LOOKUP, Addr, &Offset, NULL);
	break;
    case EVr_APG:
	Pid = ev_PT_size (TPA_0, EVr_APG_REV_LOOKUP, Addr, &Offset, NULL);
	break;
    default:
	break;
    }
    if (Pid > 0) {
	const char *Str = "Not used"; // ev_RunTime.GetPatternString (Pid, Offset, (int) TRUE);
	if (Str != NULL)
	    strcpy (str, Str);
	return_evo_str = "Not used"; //ev_RunTime.GetPatternEVOString (Pid, Offset, (int) TRUE);
    }
    return (return_evo_str);
}



int EVh_CalculateFailCount (double failTime, int vsegid)
{
  int fail_count = 0;
  return fail_count;
}


void EVh_StuffStatusRec (evH_StatusCacheRec *Rec, double failTime, int Count = -1)
{
    int error;
    tr_assert (Rec != NULL);

    // Get the start and stop address of SequenceTable
    Rec -> SeqStartAbs = tr_read_int (TPA_0, SQST, ~0, &error);
    Rec -> SeqStopAbs = tr_read_int (TPA_0, SQSP, ~0, &error);

    int dpstr_cache = tr_read_int (TPA_0, DPASTR, ~0, &error);
    // set DPM pointer to begining of Sequence Table
    tr_write_int (DPASTR, ~0, Rec -> SeqStartAbs, TR_SECURITY_CODE);
    
    boolean cpm_start_found = FALSE;
    boolean dpm_start_found = FALSE;
    
    // set the cpm & dpm start to 0 (will be used in case there is no cpm/dpm pattern in this thread)
    Rec -> CpmStartAbs = 0; 
    Rec -> DpmStartAbs = 0; 
    
    for (int seq_addr = Rec -> SeqStartAbs; seq_addr <= Rec -> SeqStopAbs;) {
	
	// Read SQSO to get the pattern type of current entry.
	int pat_type = tr_read_int (TPA_0, SQSO, ~0, &error) & EVP_SEQ_TYPE_MASK;
	if ((cpm_start_found == FALSE) && (pat_type == EVP_SEQ_CPM_PAT || pat_type == EVP_SEQ_CPMK_PAT)) {
	    // Read SQCN to get the cpm start address
	    Rec -> CpmStartAbs = tr_read_int (TPA_0, SQCN, ~0, &error) & EVP_SEQ_CPM_MASK;
	    cpm_start_found = TRUE;
	}
	else if ((dpm_start_found == FALSE) && (pat_type == EVP_SEQ_DPM_PAT)) {
	    // Read SQSA to get the DPM Start address
	    Rec -> DpmStartAbs = tr_read_int (TPA_0, SQSA, ~0, &error) & EVP_SEQ_DPM_MASK;
	    dpm_start_found = TRUE;
	}
	else if ((dpm_start_found == FALSE) && (pat_type == EVP_SEQ_DPMOS)) {
	    // Read SQSA to get the DPM Start address
	    Rec -> DpmStartAbs = tr_read_int (TPA_0, SQSA, ~0, &error) & EVP_SEQ_DPM_MASK;
	    dpm_start_found = TRUE;
	}
	if ((cpm_start_found == TRUE) && (dpm_start_found == TRUE)) {
	    break;
	}
	
	seq_addr += 4;     // each Sequence Table entry takes 4 DPM vector locations.
	// move DPM pointer to next entry of Sequence Table
	tr_write_int (DPASTR, ~0, seq_addr, TR_SECURITY_CODE);
    }
          
    /* restore DPASTR */
    tr_write_int (DPASTR, ~0, dpstr_cache, TR_SECURITY_CODE);

    // For VX4 finding the stop address and counts needs software help.
    // If a segment stops due to a failure then we need the counts of all
    // segments at that point in time.  However the hardware does not log
    // the counts at the time of a segment fail.  The other segment's counts continue
    // until the segment passes or fails.
    // Software is needed to set the counts and stop addresses in relation to the 
    // first fail.  The failTime that is passed in is the time the first failure occured.

    UTLPatternContent pat_content = UTL_LOGIC_PAT;
    int user_count = EVh_CalculateFailCount (failTime, Rec -> VSegId);

    
    // read the fail status 
    Rec -> FailWord = tr_read_int (TPA_0, EVx_FAIL_REG, ~0, &error);
    Rec -> FailType = EVh_GetFailType (Rec -> FailWord);
    Rec -> ExecMode = EVH_Normal;

    if (Count < 0) {
      Rec -> StopCountA = user_count;  // cycle count including the inhibit mode.
      Rec -> StopCountB = user_count;  // cycle count excluding the inhibit mode.
    }
    else {
      Rec -> StopCountA = Rec -> StopCountB = Count;
      Rec -> FailType = PATTERN_EXECUTION_FAIL;	/* Can only get here by SinglePass Datalog, infer a fail so full */
    }
    

    TR_DEBUG6 (HARDWARE_SUPPORT, BIT_8, 0, "FailWord : %d, FailType : %d, StopCountA : %d, StopCountB : %d, CpmStopAbs : %x, DpmStopAbs : %x",
	       Rec -> FailWord,Rec -> FailType, Rec -> StopCountA, Rec -> StopCountB, Rec -> CpmStopAbs, Rec -> DpmStopAbs);
}


int EVH_Execute::
GetNumberOfSegments ()
{
  // If not in context then return 1
  // PatternSetup does not support multisegments return 1;
  int nsegs = 1;
  return nsegs;
}


int EVH_Execute::
WriteVSegEn (int segment)
{
     return 0;
}



void EVH_Execute::
StoreSegEn ()
{

  int error = 0;
  segen_data = (tr_read_int (TPA_0, SEGEN, ~0, &error) & EVr_SEGEN_DATA_MASK);
}


void EVH_Execute::
WriteSegEn ()
{

  tr_write_int (SEGEN, ~0, segen_data | EVr_SEGEN_WRITE_BIT, TR_SECURITY_CODE);
}


int EVH_Execute::
GetSegEn ()
{
  int error = 0;
  int value = 0;


  int segen = (tr_read_int (TPA_0, SEGEN, ~0, &error) & EVr_SEGEN_DATA_MASK);

  // Find what bits are set.
  for (int ii = 0; ii < ev_MaxSegment; ii++) {
    if (segen & (1 << ii))
      value += ii;
  }

  return value;
}


boolean EVH_Execute::

GetSegmentFailTime (double &failTime)
{
  // get the number of segments and then see how many of the segments failed.
  int ret = FALSE;

return ret;
}



void EVH_Execute::
UpdateStatus ()
{
    if (Looping () == FALSE) {
    	if (EV_CURTP -> Stage2 () -> HWStatusOutOfDate ()) {	/* Fetch new values and update global data */
    	    TR_DEBUG3 (HARDWARE_SUPPORT, BIT_8, 0, "UpdateStatus () StatusTC = %d, SWStatusTC = %d, HWStatusTC = %d",
		StatusTC,  EV_CURTP -> Stage2 () -> GetStatusTC (),  EV_CURTP -> Stage2 () -> GetHardwareTC ());
	    evH_StatusCacheRecPtr &RecPtr = EV_CURTP -> Stage2 () -> GetHWStatus ();
	    evH_StatusCacheRec *Rec = RecPtr.dref ();
	    if (Rec == NULL) {
		RecPtr.malloc (sizeof (evH_StatusCacheRec) * ev_MaxSegment, BASE_SHARED_SHMINFO);
		Rec = (evH_StatusCacheRec *) RecPtr.dref ();
		for (int ii = 0; ii < ev_MaxSegment; ii++)
		  EVh_InitStatusRec(&Rec[ii]);
	    }
	    int num_segs = GetNumberOfSegments ();	    
	    StoreSegEn ();
	    double fail_time = TR_MULTI_FLOAT; // Large number as invalid value
	    GetSegmentFailTime (fail_time);
	    int nseg = 0;
	    for (nseg = 0; nseg < num_segs; nseg++) {
	        int vsegid = WriteVSegEn (nseg);
	        evH_StatusCacheRec *SRec = &Rec[nseg];
		// stuff segment information
                EVP_DomainId domainId(vsegid);	
		const char * seg_name = domainId.GetDomainName();
		SRec -> NumSegs = num_segs;
		SRec -> SegId = GetSegEn ();
		SRec -> VSegId = vsegid;
		strcpy (SRec -> SegName, seg_name);
	        EVh_StuffStatusRec (SRec, fail_time);
		evh_execute_control StartExecMode = (SRec -> ExecMode == EVH_Normal) ? EVH_Normal : EVH_X2APass;
		EVh_FormatLabelStr (SRec -> CpmStartLabel, SRec -> CpmStartAbs, EVr_CPM, StartExecMode);
		EVh_FormatLabelStr (SRec -> DpmStartLabel, SRec -> DpmStartAbs, EVr_DPM, StartExecMode);
		EVh_FormatLabelStr (SRec -> CpmStopLabel, SRec -> CpmStopAbs, EVr_CPM, SRec -> ExecMode);
		EVh_FormatLabelStr (SRec -> DpmStopLabel, SRec -> DpmStopAbs, EVr_DPM, SRec -> ExecMode);
		EVh_FormatLabelStr (SRec -> ApgStopLabel, SRec -> ApgStopAbs, EVr_APG, SRec -> ExecMode);
	    }
	    WriteSegEn ();
	    EV_CURTP -> Stage2 () -> SetStatusTC (EV_CURTP -> Stage2 () -> GetHardwareTC ());
	}
    }
    UpdateStatusStrs ();
}

boolean EVH_Execute::
Looping () const
{
    if ((ExecStatus == EVH_Continuous) || (ExecStatus == EVH_Looping))
	return TRUE;
    return FALSE;
}

boolean EVh_LabelIsDpm (EV_Plid &lid)
{
    return FALSE;
}

int EVh_GetAbsoluteVecAddr (EV_Plid &lid, boolean ExpectDPM = FALSE)
{
    if (lid.Valid () && (EVh_LabelIsDpm (lid) == ExpectDPM)) {
	int Pid = lid.Pid ();
	if (Pid > 0) {
	    int Base = ev_PT_size (TPA_0, EVr_BASE_ADDRESS, Pid, NULL, NULL);
	    if (Base < EVe_RTTS_ERRORS)
		return Base + lid.Vector ();
	}
    }
    return -1;
}

void EVH_Execute::
ProcessSetups ()
{
    int error;
    const Expr *ee = GetSetupExpr (EVH_PatternStart);
    if (ee != NULL) {				/* Start can be label or absolute */
	ExprFundementalType etype = ee -> GetFundementalType ();
	int AbsAddress = -1;
	int CpmAddress = tr_read_int (TPA_0, EVx_CPM_START, ~0, &error);
	switch (etype) {
	case EXPR_REAL:
	    if (ee -> GetValue () != TR_NO_FLOAT)
	    	AbsAddress = (int) ee -> GetValue ();
	    break;
	case EXPR_INTEGER:
	    if (ee -> GetIntValue () != TR_NO_INT)
	    	AbsAddress = ee -> GetIntValue ();
	    break;
	case EXPR_PAT_LABEL: {
		EV_Plid lid = ee -> GetPlid ();
		AbsAddress = EVh_GetAbsoluteVecAddr (lid, boolean (CpmAddress <= EVx_RESTART_END));
	    }
	    break;
	default:
	    break;
 	}
	if (AbsAddress >= 0) {

// Add code here
 
	}
    }

    int StopOnMode = 0;
    ee = GetSetupExpr (EVH_StopOnAddress);
    if (ee != NULL) {
	EV_Plid lid = ee -> GetPlid ();
	int AbsAddress = EVh_GetAbsoluteVecAddr (lid);
	if (AbsAddress >= 0) {
	    StopOnMode |= (EVr_AC_STPADD_ON | EVr_AC_STPCNT_OFF);
	    tr_write_int (CPASOA, ~0, AbsAddress, TR_SECURITY_CODE);
	}
    }
    ee = GetSetupExpr (EVH_StopOnCount);
    if (ee != NULL) {
	int Count = ee -> GetIntValue ();
	if ((Count >= 0) && (Count != TR_NO_INT)) {
	    StopOnMode |= (EVr_AC_STPCNT_ON | EVr_AC_STPADD_OFF);
	    if (EV_CURTP -> GetExecutionContext () == EVP_ExecuteDVM)
	    	tr_write_int (CPASOC, ~0, (Count + 1) / 2, TR_SECURITY_CODE);
	    else
	    	tr_write_int (CPASOC, ~0, Count, TR_SECURITY_CODE);
	}
    }
    if (StopOnMode != 0)
	tr_write_int (CPATM1, ~0, StopOnMode, TR_SECURITY_CODE);

    ee = GetSetupExpr (EVH_IgnoreFails);
    boolean IgnoreFails = (ee != NULL) ? boolean (ee -> GetValue ()) : FALSE;
    if (IgnoreFails) {
    	int IgnoreMode = 0;
    	ee = GetSetupExpr (EVH_IgnoreAddress);
    	if (ee != NULL) {
	    EV_Plid lid = ee -> GetPlid ();
	    int AbsAddress = EVh_GetAbsoluteVecAddr (lid);
	    if (AbsAddress >= 0) {
	    	IgnoreMode |= (EVr_AC_IGNADD_ON | EVr_AC_IGNCNT_OFF);
	    	tr_write_int (CPAIFA, ~0, AbsAddress, TR_SECURITY_CODE);
	    }
    	}
    	ee = GetSetupExpr (EVH_IgnoreCount);
    	if (ee != NULL) {
	    int Count = ee -> GetIntValue ();
	    if ((Count >= 0) && (Count != TR_NO_INT)) {
	    	IgnoreMode |= (EVr_AC_IGNCNT_ON | EVr_AC_IGNADD_OFF);
	    	if (EV_CURTP -> GetExecutionContext () == EVP_ExecuteDVM)
	    	    tr_write_int (CPAIFC, ~0, (Count + 1) / 2, TR_SECURITY_CODE);
		else
	    	    tr_write_int (CPAIFC, ~0, Count, TR_SECURITY_CODE);
	    }
    	}
    	if (IgnoreMode != 0)
	    tr_write_int (CPATM1, ~0, IgnoreMode, TR_SECURITY_CODE);
    }
    else if (ee != NULL)
	tr_write_int (CPATM1, ~0, EVr_AC_IGNADD_OFF | EVr_AC_IGNCNT_OFF, TR_SECURITY_CODE);
}


boolean
check_managed_ecps_burst_ok (int loop_flag)
{    
    return TRUE;
}


boolean EVH_Execute::
BusyLoop ()
{
    int error;
    boolean Busy = TRUE;

    int ModeVal = tr_read_int (TPA_0, EVx_MODE_REG, ~0, &error);
    int SmdVal = tr_read_int (TPA_0, IGTSMD, ~0, &error);

    while (Busy) {
	if (tr_sp->reset_flag != EVs_RUN_MODE)		/* soft reset */
	    Busy = FALSE;
	if (ExecState == EVH_Halt) {
	    StopPat ();
	    return FALSE;
	}
    	ModeVal = tr_read_int (TPA_0, EVx_MODE_REG, ~0, &error);
	SmdVal = tr_read_int (TPA_0, IGTSMD, ~0, &error);
	if (((ModeVal & EVr_AC_BUSY_BIT) == 0) || (SmdVal & EVr_AC_CONT_FLAG)) 
	    Busy = FALSE;
    }
    return TRUE;
}

void EVH_FirePattern ()
{
    if (check_managed_ecps_burst_ok (0))
        tr_write_int (EVx_MODE_REG, ~0, EVr_AC_PATT_EXEC, TR_SECURITY_CODE);
}

void EVH_Execute::
ExecPattern ()
{
/*    UpdateExecControl (ExecControl);  Don't turn this on until it works! */
    /* 
     * This is the bit that keep logging fails in ignore fail mode.
     */
    if (DLControl == EVH_SinglePass) {
      
	
    }
    EVH_FirePattern ();
    ExecStatus = EVH_Running;
    BaseSymbol *parent = GetParent ();
    parent -> Notify (GetType ());			/* show status on Tool */

    EV_CURTP -> Stage2 () -> IncHardwareTC ();		/* dirty the caching system */
    /* 
     * Do the busy polling.
     */
    if (BusyLoop ())
    	UpdateExecState ();	
}

void EVH_Execute::
StartLoop ()
{
    if (check_managed_ecps_burst_ok (1))
        tr_write_int (EVx_MODE_REG, ~0, EVr_AC_PATT_EXEC | 0xC, TR_SECURITY_CODE);
    UpdateExecState ();
}

void EVH_Execute::
ContinuePat ()
{
    if (ExecStatus == EVH_Continuous) {
	tr_write_int (IGTSMD, ~0, EVr_AC_RESET_CONT_FLAG, TR_SECURITY_CODE);

	if (BusyLoop ())
   	    UpdateExecState ();
    }
}

void EVH_Execute::
StopPat ()
{
    if (ExecStatus == EVH_Looping) {
    	tr_write_int (EVx_MODE_REG, ~0, EVr_AC_PATT_END, TR_SECURITY_CODE);
	for (int ii = 0; ii < 2048; ii++) {		/* timeout after so many tries */
	    int error;
	    int ModeVal = tr_read_int (TPA_0, EVx_MODE_REG, ~0, &error);
	    if ((ModeVal & EVr_AC_BUSY_BIT) == 0)    
		break;
	}
    }
    tr_write_int (EVx_MODE_REG, ~0, EVr_AC_PATT_ABORT, TR_SECURITY_CODE);
    EV_CURTP -> Stage2 () -> IncHardwareTC ();		/* dirty the caching system */
    UpdateExecState ();
}

void EVH_Execute::
VerifyPat ()
{
}

void EVH_Execute::
UpdateExecState ()
{

    int error;
    int ModeVal = tr_read_int (TPA_0, EVx_MODE_REG, ~0, &error);
    if (ModeVal & EVr_AC_BUSY_BIT) {			/* Pattern Running */

      int SmdVal = tr_read_int (TPA_0, IGTSMD, ~0, &error);
	if (SmdVal & EVr_AC_CONT_FLAG)
	    ExecStatus = EVH_Continuous;
	else if (ModeVal & 4)
	    ExecStatus = EVH_Looping;
	else
	    ExecStatus = EVH_Running;
    }
    else {
	int FSVal = tr_read_int (TPA_0, EVx_FAIL_REG, ~0, &error);
	if (FSVal & EVr_AC_GLOBAL_F_BIT)
	    ExecStatus = EVH_Fail;
	else
	    ExecStatus = EVH_Pass;
    }

}

boolean EVH_Execute::
NeedDatalog () const
{
    if ((Looping () == FALSE) && (DLControl != EVH_NoLogging)) {
    	switch (ExecState) {
    	case EVH_ExecPat:
    	case EVH_ContinuePat:
	    return TRUE;
    	case EVH_LoopPat:
    	case EVH_Halt:
    	case EVH_Refresh:
    	default:
	    break;
    	}
    }
    return FALSE;
}

PatternLV *EVh_GetMainPattern (evH_StatusCacheRec &Rec, int &Offset)
{
    return NULL;
}

EV_Pgid EVh_GetHeaderPgid (PatternLV *Pat, int Offset)
{
    return EV_Pgid ();
}

#include <ev_datalog.hxx>
#include <rtus_stubs.h>
static boolean GetPassFail (ev_RTLS_func_results result) 
{
    switch (result) {
      case PASS_VALID_LEVEL:
      case PASS_EDGE_LOW:
      case PASS_EDGE_HI:
      case PASS_EDGE_FLOAT:
      case PASS_EDGE_LOW_FLOAT:
      case PASS_EDGE_HI_FLOAT:
      case PASS_EDGE_VALID:
      case PASS_ACTIVE_WINDOW_LOW:
      case PASS_ACTIVE_WINDOW_HI:
      case PASS_FLOAT_WINDOW:
      case PASS_NONDETERMINISTIC:
      case FR_DONT_CARE:
        return TRUE;
    }
    return FALSE;
}



/*
 * MultiPass is to run the pattern multiple times, each time advancing the IFC to the last test count    
 * that caused the fail. On D50, this is the default mode of collecting fails without modifying users setup
 * (such as IFC, IFA etc). There is no ability to mask fail globally on D50. By so doing, it does not only
 * mask fail, but also inhibit logging of failing test counts along the way.
 * SinglePass is to run the pattern one time, and collect all the fails that had occured after the fact.
 * In D50, the only way it can be done is to alter IFC/IFA setups. Under this mode, The user model expects             
 * the users to alter these setups and rerun the test.  
 * For DNT, there is a global mask fail bit on the TSINT which will mask all fails and yet log the fail
 * counts. However, we choose to keep the D50 user model in the HardwareTool just to provide us with
 * a differernt visibility in the workings of fail masking on the hardware.
 */
int EVH_Execute::
ProcessOneDatalog (int FailNum, int Count)
{
    evH_StatusCacheRec RecTemp;
    EVh_InitStatusRec(&RecTemp);
    double fail_time = TR_MULTI_FLOAT; // Large number as invalid value
    GetSegmentFailTime (fail_time);
    EVh_StuffStatusRec (&RecTemp, fail_time, Count);
    evH_StatusCacheRec Rec;
    evH_GetAdjustedRec (RecTemp, Rec);

    int Offset;
    PatternLV *Pat = EVh_GetMainPattern (Rec, Offset);
    EV_Pgid PGPins = EVh_GetHeaderPgid (Pat, Offset);
    if (PGPins.Valid ()) {
	EV_PinGroupData *pg_pins = ev_PG_Get_Group_Data (PGPins);
	if (pg_pins != NULL && !(pg_pins -> GetStatus ())) {
	    load_pin_group (PGPins, (tr_int_array) pg_pins -> GetPinArray (), pg_pins -> NumOfPins (), __FILE__, __LINE__, TRUE);
	    pg_pins -> SetStatus (TRUE);    	/* set the flag to true */
	}
    }

    if (DLOutput == EVH_OutputToExec) {
	if (FailNum == 0)
	    fprintf (stdout, "\n\n");
    	EV_PatsDlog *dlog = new EV_PatsDlog ();
        dlog -> SetTestObject (ev_RunTime.GetTestName ());
        dlog -> SetPinHeader (boolean (FailNum > 0));
	const char *cpm_evo_addr = EVh_FormatLabelStr (Rec.CpmStopLabel, Rec.CpmStopAbs, EVr_CPM, Rec.ExecMode);
    	dlog -> SetCpmAddr (Rec.CpmStopLabel);
	dlog -> SetCpmEVOAddr (cpm_evo_addr);
	const char *dpm_evo_addr = EVh_FormatLabelStr (Rec.DpmStopLabel, Rec.DpmStopAbs, EVr_DPM, Rec.ExecMode);
    	dlog -> SetDpmAddr (Rec.DpmStopLabel);
    	dlog -> SetDpmEVOAddr (dpm_evo_addr);
    	dlog -> SetResult (boolean (Rec.FailType == PATTERN_EXECUTION_PASS));
	dlog -> SetPinDef ((int32) PGPins);
    	dlog -> SetCount (Rec.StopCountB);
    	dlog -> SetInhibitCount (Rec.StopCountA - Rec.StopCountB);
    	dlog -> SetFailType (Rec.FailType);
	
	if ((Rec.FailType != PATTERN_EXECUTION_PASS) && PGPins.Valid ()) {
    	    int num_pins;
    	    int *PinRec = PGPins.GetPinList (num_pins);
	    int LogCount = Rec.StopCountA;
	    int DLInfo[PINS_PER_TPA * 2];
	    memset (DLInfo, char (0), sizeof (DLInfo));
	    int DLInfoSize = 0;
	    (void) ev_get_error_log (TPA_0, PGPins, LogCount, LogCount, &DLInfoSize, 1, DLInfo, 2 * PINS_PER_TPA);
	    if (TR_DEBUG (HARDWARE_SUPPORT, BIT_5, 0)) {
		fprintf (stdout, "PGPins %d, num_pins %d, LogCount %d, InfoSize %d\n", (int) PGPins,
				num_pins, LogCount, DLInfoSize);
		for (int ai = 0; ai < PINS_PER_TPA; ai += 16)
		    fprintf (stdout, "  %2d  %2d  %2d  %2d    %2d  %2d  %2d  %2d    %2d  %2d  %2d  %2d    %2d  %2d  %2d  %2d\n",
			DLInfo[ai+0], DLInfo[ai+1], DLInfo[ai+2], DLInfo[ai+3],
			DLInfo[ai+4], DLInfo[ai+5], DLInfo[ai+6], DLInfo[ai+7],
			DLInfo[ai+8], DLInfo[ai+9], DLInfo[ai+10], DLInfo[ai+11],
			DLInfo[ai+12], DLInfo[ai+13], DLInfo[ai+14], DLInfo[ai+16]);
	    }

	    if (DLInfoSize == num_pins) {
    	    	dlog -> SetResultSize (num_pins);
		int jj = 0;
    	    	for (jj = 0; jj < num_pins; jj++) {
        	    dlog -> SetPins (PinRec[jj], jj);
        	    dlog -> SetDataAIndex (' ', jj);
    	    	}
        	for (jj = 0; jj < num_pins; jj++) {
            	    int channel = EV_Pgid(PinRec[jj]).GetTCInstance (EV_CURTP -> GetDisplayableSite ());
            	    if ((channel >= 0) && (channel < PINS_PER_TPA)) {
                	char c = evH_get_response_log_token ((ev_RTLS_func_results) DLInfo[channel])[0];
                	dlog -> SetDataAIndex (c, jj);
            	    }
        	}
    	    }
	}
    	dlog -> DlogImmediateFormat ();
    }
    else if (DLOutput == EVH_OutputToPatTool) {
	if ((Pat != NULL) && (Pat -> GetType () == EV_PATTERN_LV) && PGPins.Valid ()) {
	    EVW_WFDataLog *wfd = EV_CURTP -> Stage2 () -> GetDataLog ();
	    if (wfd == NULL) {
		wfd = new(BASE_SHARED_SHMINFO) EVW_WFDataLog ();
		EV_CURTP -> Stage2 () -> SetDataLog (wfd);
	    }
            EV_Comm *LocPatComm = EV_CURTP -> Stage2 () -> GetPatComm ();
            if (LocPatComm == NULL) {
	      EV_Comm_Container *commholder = EV_CURTP->GetCommContainer();
	      if (commholder)
		{
		  EV_Comm *mypatcomm = commholder->lookup_comm ( tr_sp->OperatorToolWinID );
		  LocPatComm = commholder->alloc_comm ( mypatcomm, tr_sp->OperatorToolWinID, EVC_pattern);
		}
	      EV_CURTP -> Stage2 () -> SetPatComm (LocPatComm);
            }

	    if (FailNum == 0)
	    	wfd -> Reset ();

	    int num_pins;
	    int *pinlist = PGPins.GetPinList (num_pins);
	    int next_slot = wfd -> NumCycles ();
	    						/* process global failure info */
	    //EV_PatternType patType = Pat -> GetPatternType ();
	    EVW_WFPatternType wfpatType = EVW_WF_DPM;
	    /*
	    if (patType.GetPatternContent() == EV_CPM_PAT)
	    `wfpatType = EVW_WF_CPM;
	    */

	    wfd -> SetHeaderCyclePatternLV (next_slot, Pat -> GetName (), wfpatType);
	    wfd -> SetHeaderCycleActivePattern (next_slot, wfpatType);
	    wfd -> SetHeaderCycleOffset (next_slot, Offset, wfpatType);

	    wfd -> SetHeaderCycle (next_slot, Rec.StopCountB);

	    if (Rec.FailType != PATTERN_EXECUTION_PASS) {
	    					/* setup streams if this is first failure */
	    	if ((FailNum == 0) && (next_slot == 0)) {
	    	    EVW_WFCStreamType *Stypes = new EVW_WFCStreamType[num_pins];
	    	    for (int pin_count = 0; pin_count < num_pins; pin_count++) {
		    	Stypes[pin_count] = EVW_WFCCompare;
	    	    }

		    wfd -> AddStreams (num_pins, (EV_Pgid *) pinlist, Stypes);
	    	    delete[]Stypes;
	    	}
	    						/* process pin failure info */
            	int LogCount = Rec.StopCountA + ((Rec.CpmStartAbs == 0) ? 19 : 0);
	    	int DLInfo[PINS_PER_TPA];
	    	memset (DLInfo, char (0), sizeof (DLInfo));
	    	int DLInfoSize = 0;
	    	(void) ev_get_error_log (TPA_0, PGPins, LogCount, LogCount, &DLInfoSize, 1, DLInfo, PINS_PER_TPA);
	    	if (DLInfoSize == num_pins) {
		    for (int jj = 0; jj < num_pins; jj++) {
			EV_Pgid NextPin = pinlist[jj];
			int channel = NextPin.GetTCInstance (EV_CURTP -> GetDisplayableSite ());
		    	if ((channel >= 0) && (channel < PINS_PER_TPA)) {
			    EVW_WFStreamHdl pinStream = wfd -> GetStream (NextPin, EVW_WFCCompare);
			    if (pinStream != WF_NULL_STREAM_HDL) {
			    	wfd -> ProcessStream (pinStream);
			    	wfd -> PostEvent (next_slot, (short)UTL_XCARE, TRUE, TRUE);
			    	ev_RTLS_func_results result = (ev_RTLS_func_results) DLInfo[channel];
			    	boolean PinPass = GetPassFail (result);
			    	if (PinPass)
				    wfd -> SetCyclePass (next_slot);
			    	else
				    wfd -> SetCycleFail (next_slot);
			    }
		    	}
		    }
	    	}

	    /* Spawn the Pattern Tool with this datalog object */
	    	LocPatComm -> set_uif1 (0);  /* hard code cycle ref number */
	    	LocPatComm -> examine_object (wfd);
	    }
	}
    }
    return Rec.StopCountB;
}
		
static int evH_GetLogStart ()
{
    int error;
    int LogStart = tr_read_int (TPA_0, TSTCA, ~0, &error) - (EV_MAX_LOG_SIZE - 1);
    if (LogStart > 0)
	return LogStart;

    return 1;
}

void EVH_Execute::
ProcessDatalog ()
{

    int error;
    const Expr *ee = GetSetupExpr (EVH_FailLimit);
    int NumFails = EV_CURTP -> GetDlgFuncFails ();
    if (ee != NULL) {
	if (ee -> GetIntValue () != TR_NO_INT)
	    NumFails = ee -> GetIntValue ();
    }
    int SaveIFC = -1;
    int SaveTM1 = -1;
    EV_FILTER_TYPE GlobalDatalog = EV_CURTP -> GetDlogFilter ();
    EV_CURTP -> SetDlogFilter (EV_FILTER_ON);
    if (DLControl == EVH_MultiPass) {
	int FailNum = 0;
	int FailCount = ProcessOneDatalog (FailNum++);
	for (int ii = 1; ii < NumFails; ii++) {
	    if (ExecState == EVH_Halt)
		break; 
	    if ((tr_read_int (TPA_0, EVx_FAIL_REG, ~0, &error) & EVr_AC_GLOBAL_F_BIT) == 0)
		break;
	    if (SaveIFC < 0) {
		SaveIFC = tr_read_int (TPA_0, CPAIFC, ~0, &error);
		SaveTM1 = tr_read_int (TPA_0, CPATM1, ~0, &error);
		tr_write_int (CPATM1, ~0, EVr_AC_IGNADD_OFF | EVr_AC_IGNCNT_ON, TR_SECURITY_CODE);
	    }
	    tr_write_int (CPAIFC, ~0, FailCount, TR_SECURITY_CODE);
	    EVH_FirePattern ();
	    if (BusyLoop () == FALSE)
		break;
	    FailCount = ProcessOneDatalog (FailNum++);
	}
    }
    else if (DLControl == EVH_SinglePass) {
	int FailCounts[2048] = {0};
	int LogStart = evH_GetLogStart ();
	int NumFCount = tr_read_int (TPA_0, EVx_FCPTR_REG, ~0, &error);
	int fail_idx = 0;							// Number of fails as registered in EVx_FCPTR_REG
	int ii = 0;
	for (ii = 0; (fail_idx < NumFCount) && (ii < 2048); ii++) {


	    tr_write_int (EVx_FCPTR_REG, ~0, fail_idx, TR_SECURITY_CODE);	// Index through all fail counts
	    
	    int fail_count = 0;	    
	    /*
	     * Fail count logs only run at half rate. It will log only the even fail counts for either/both
	     * even count and odd count fails. As a result, we need to check the CPM address log to see
	     * which (if not both) fail count is real.
	     */
	    for (int ab_idx = 0; ab_idx < 2; ab_idx++) {
		tr_write_int (CPAALP, ~0, fail_count + ab_idx, TR_SECURITY_CODE);
		
	    }
	    fail_idx++;
	}
	NumFCount = ii;		// ii now has the expanded fail counts after account for odd vectors as well.
	tr_write_int (EVx_FCPTR_REG, ~0, NumFCount, TR_SECURITY_CODE);
	if (NumFCount < NumFails)
	    NumFails = NumFCount;
	int offset = NumFCount - NumFails;
	for (ii = 0; ii < NumFails; ii++) {
	    if (FailCounts[ii + offset] >= LogStart)
	    	(void) ProcessOneDatalog (ii, FailCounts[ii + offset]);
	}
    }
    if (SaveIFC >= 0) {
	tr_write_int (CPAIFC, ~0, SaveIFC, TR_SECURITY_CODE);
	tr_write_int (CPATM1, ~0, SaveTM1 | (EVr_AC_IGNADD_OFF | EVr_AC_IGNCNT_OFF), TR_SECURITY_CODE);
    }
    EV_CURTP -> SetDlogFilter (GlobalDatalog);
    UpdateExecState ();
}

boolean EVH_Execute::
Execute__vtl ()
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_4, FALSE, "ENTER EVH_Execute::Execute__vtl () - ExecState = %d", ExecState);
				/* Interpret control command */
    switch (ExecState) {
    case EVH_ExecPat:
	/*
	 * Read current status of the tester (check if it was:
	 * 1) Still running, 2) looping, 3) in continuous mode, 4) stopped and whether the pattern failed or passed.)
	 */
    	UpdateExecState ();
	if (Looping ())
	    return FALSE;
	ProcessSetups ();
	ExecPattern ();
	break;
    case EVH_LoopPat:
    	UpdateExecState ();
	if (Looping () == FALSE) {
	    ProcessSetups ();
	    StartLoop ();
	}
    	ExecState = EVH_ExecPat;
	return TRUE;
    case EVH_ContinuePat:
    	UpdateExecState ();
	ContinuePat ();
	break;
    case EVH_Halt:
    	UpdateExecState ();
	StopPat ();
	break;
    case EVH_Refresh:
    	UpdateExecState ();
	break;
    case EVH_SetExecControl:
	UpdateExecControl (ExecControl);
	break;
    case EVH_PatVerify:
    	UpdateExecState ();
	StopPat ();
	VerifyPat ();
	break;
    default:
	break;
    }
				/* Process datalogging if needed */
    if (NeedDatalog ())
	ProcessDatalog ();
				/* Update status variables */
    UpdateStatus ();

    if (Looping ())
        EV_CURTP -> Stage2 () -> SetStatusTC (EV_CURTP -> Stage2 () -> GetHardwareTC ());	/* Stop the status loop */
    ExecState = EVH_ExecPat;
    return TRUE;
}
#endif			/* #if PHASE_XS_EXEC */

#if !defined(PHASE_XS_EXEC)
void EVH_Execute::
DebugDump__vtl (FILE * file, unsigned int indent, const char *) const 
{
    fprintf (file, "%sEVH_Execute - ExecState %s, ExecStatus %s\n", EV_NS(Indent (indent)), 
			EV_NS(ExecStateName (ExecState)), EV_NS(PatternStatusName (ExecStatus)));
    int ii = 0;
    for (ii = 0; ii < EVH_NumPatStatus; ii++) {
	const char *str = GetStatusStr (evh_pattern_status_type (ii));
	fprintf (file, "%s%20s - %s\n", EV_NS(Indent (indent)), EV_NS(PatStatusName (evh_pattern_status_type (ii))), EV_NS((str != NULL) ? str : EVh_NULL_STR));
    }
    fprintf (file, "%sDLControl %s, DLOutput %s\n", EV_NS(Indent (indent)), EV_NS(DatalogControlName (GetDLControl ())),
		EV_NS(DatalogOutputName (GetDLOutput ())));
    for (ii = 0; ii < EVH_NumPatSetups; ii++) {
	const Expr *ee = GetSetupExpr (evh_pat_setup_type (ii));
	fprintf (file, "%s%20s - %s\n", EV_NS(Indent (indent)), EV_NS(PatSetupName (evh_pat_setup_type (ii))), EV_NS(ee -> Id ()));
    }
}
#endif		// if !defined(PHASE_XS_EXEC)

/* ***************************************************************************** */
/* Member functions for class EVH_TriggerRow */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_TriggerRow::
EVH_TriggerRow (EVH_ScopeTrigger &parent, const char *name)
  : BaseSharedObject (), Parent (parent), Name (),
    Algorithm (EVH_HWT_Trigger), TInfo (BASE_SHARED_SHMINFO), TPin (-1), VSegmentId (-1)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::EVH_TriggerRow()");
    if (name != NULL)
	Name.strcpy (name, BASE_SHARED_SHMINFO);
}

EVH_TriggerRow::
EVH_TriggerRow (EVH_ScopeTrigger &parent, const EVH_TriggerRow & obj)
  : BaseSharedObject (), Parent (parent), Name (),
    Algorithm (obj.Algorithm), TInfo (BASE_SHARED_SHMINFO), TPin (-1), VSegmentId (obj.VSegmentId)
{
    int NumInfo = obj.TInfo.LargestDefined () + 1;
    for (int ii = 0; ii < NumInfo; ii++) {
	const Expr *ee = obj.GetInfoExpr (evh_trigger_index (ii));
	if (ee != NULL) {
	    Expr *temp = new(BASE_SHARED_SHMINFO) Expr (*ee);
	    TInfo[ii] = *temp;
	}
    }
}

EVH_TriggerRow::
~EVH_TriggerRow ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::~EVH_TriggerRow ()");
    int NumInfo = TInfo.LargestDefined () + 1;
    for (int ii = 0; ii < NumInfo; ii++) {
	Expr *ee = TInfo[ii].dref ();
	if (ee != NULL) {
	    delete ee;
	    TInfo[ii].Zap ();
	}
    }
}

void EVH_TriggerRow::
Rename (const char *name)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::Rename (%s)", (name != NULL) ? name : EVh_NULL_STR);
    Name.strcpy (name, BASE_SHARED_SHMINFO);
    Notify ();
}

void EVH_TriggerRow::
Notify ()
{
#if defined(PHASE_EV_LIB)
    EVH_ScopeTrigger *parent = Parent.dref ();
    if (parent != NULL)
	parent -> Notify ();
#endif
}

const char *EVH_TriggerRow::
GetName () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::GetName ()");
    return Name.dref ();
}

void EVH_TriggerRow::
SetAlgorithm (evh_trigger_alg alg)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::SetAlgorithm (%s)", TriggerAlgName (alg));
    Algorithm = alg;
    Notify ();
}

evh_trigger_alg EVH_TriggerRow::
GetAlgorithm () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::GetAlgorithm ()");
    return Algorithm;
}

void EVH_TriggerRow::
SetVSegmentId (int vsegid)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::SetSegmentId (%d)", vsegid);
    VSegmentId = vsegid;
    Notify ();
}

int EVH_TriggerRow::
GetVSegmentId () const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::GetSegmentId (%d)", VSegmentId);
    return VSegmentId;
}

int EVH_TriggerRow::
GetNumberOfSegments () const
{
    int result = 0;
    evH_StatusCacheRecPtr &RecPtr = EV_CURTP -> Stage2 () -> GetHWStatus ();
    evH_StatusCacheRec *SRec = (evH_StatusCacheRec *) RecPtr.dref ();
    if (SRec != NULL) {
	evH_StatusCacheRec &Rec = SRec[0];
	result = Rec.NumSegs;
    }	
    return result;
}


void EVH_TriggerRow::
GetSegmentData (int seg_ui,  int &seg_id, int &vseg_id, char* seg_name) const
{
    evH_StatusCacheRecPtr &RecPtr = EV_CURTP -> Stage2 () -> GetHWStatus ();
    evH_StatusCacheRec *SRec = (evH_StatusCacheRec *) RecPtr.dref ();
    if (SRec != NULL) {
 	evH_StatusCacheRec &Rec = SRec[seg_ui];
	seg_id = Rec.SegId;
	vseg_id = Rec.VSegId;
	strcpy (seg_name, EV_NS(Rec.SegName));
    }
}


boolean EVH_TriggerRow::
CheckVSegmentIdValid (boolean show_error) 
{
    boolean result = FALSE;

    evH_StatusCacheRecPtr &RecPtr = EV_CURTP -> Stage2 () -> GetHWStatus ();
    evH_StatusCacheRec *SRec = (evH_StatusCacheRec *) RecPtr.dref ();
    int nseg = 0;
    if (SRec != NULL) {
	evH_StatusCacheRec &Rec0 = SRec[0];
	int num_segs = Rec0.NumSegs;
	if (num_segs <= 1) { // single segement program so don't check
	    SetVSegmentId (Rec0.VSegId);
	    result = TRUE;
	}
	else {
	    for (nseg = 0; nseg < num_segs; nseg ++) {
		evH_StatusCacheRec &Rec = SRec[nseg];	
		if (GetVSegmentId () == Rec.VSegId) {
		    result = TRUE;
		    break;
		}
	    }
	}
    }
        
    if ((result == FALSE) &&  (show_error == TRUE)) {
	char buff1[1024] = "";
	sprintf (buff1, "A segment must be selected to program a trigger from hardwareTool.");
	tr_error_handler (ERR_ADVISORY, HARDWARE_TOOL, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1); 
    }

    return result;
}


const Expr *EVH_TriggerRow::
GetInfoExpr (evh_trigger_index ti) const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::GetInfoExpr (%s)", TriggerIndexName (ti));
    return TInfo[ti].dref ();
}

Expr *EVH_TriggerRow::
ObtainInfoExpr (evh_trigger_index ti)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::ObtainInfoExpr (%s)", TriggerIndexName (ti));
    Expr *ee = TInfo[ti].dref ();
    if (ee == NULL) {
	ee = new(BASE_SHARED_SHMINFO) Expr ();
	TInfo[ti] = *ee;
	switch (ti) {
    	case EVH_TriggerAddr:
	    ee -> FixType (EXPR_PAT_LABEL);
	    break;
    	case EVH_TimePhase:
	    ee -> FixType (EXPR_REAL);
	    break;
    	case EVH_TriggerCount:
	case EVH_TriggerTCNum:
	    ee -> FixType (EXPR_INTEGER);
	    break;
    	case EVH_NumTriggerIndex:
	default:
	    break;
	}
	Notify ();
    }
    return ee;
}

void EVH_TriggerRow::
DebugDump (FILE *fp, unsigned int indent) const
{
    const char *name = GetName ();
    fprintf (fp, "%sEVH_TriggerRow %s, %s\n", EV_NS(Indent (indent)), EV_NS((name != NULL) ? name : "not-named"),
		EV_NS(TriggerAlgName (Algorithm)));
    for (int ii = 0; ii < EVH_NumTriggerIndex; ii++) {
	const Expr *ee = GetInfoExpr (evh_trigger_index (ii));
	const char *str = (ee != NULL) ? ee -> GetString () : NULL;
	fprintf (fp, ", %s", EV_NS((str != NULL) ? str : EVh_NULL_STR));
    }
    fprintf (fp, "\n");
}
#endif		// if !defined(PHASE_XS_EXEC)


#if defined(PHASE_XS_EXEC) || defined(PHASE_EV_LIB)
boolean EVH_TriggerRow::
Execute ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "Enter EVH_TriggerRow::GetName ()");
#if defined(PHASE_EV_LIB)
    EVH_ScopeTrigger *parent = Parent.dref ();
    tr_assert (parent != NULL);

    parent -> TriggerToExec = parent -> FindRow (*this);
    return parent -> Execute ();
#elif defined(PHASE_EXEC_LIB)
    EV_Plid lid;
    const Expr *ee = GetInfoExpr (EVH_TriggerAddr);
    if (ee != NULL)
	lid = ee -> GetPlid ();

    ee = GetInfoExpr (EVH_TriggerCount);
    int Count = (ee != NULL) ? ee -> GetIntValue () : 0;
    if (Count == TR_NO_INT)
	Count = 0;

    ee = GetInfoExpr (EVH_TimePhase);
    tr_float_t TPhase = (ee != NULL) ? ee -> GetValue () : 0.0;
    if (TPhase == TR_NO_FLOAT)
	TPhase = 0.0;

    ee = GetInfoExpr (EVH_TriggerTCNum);
    int t_pin = (ee != NULL) ? ee -> GetIntValue () : -1;
    if (t_pin > MAX_TESTER_PINS)
	t_pin = -1;

    // check if VSegmentId is valid for this context
    if (CheckVSegmentIdValid (TRUE) == FALSE) 
	return FALSE;

    if (lid.Valid ()) {
	const char *ObjName = lid.PatObjName ();
	if (ObjName != NULL) {
	    EVO_TIPattern *Pat = (EVO_TIPattern *) TR_FindSymbol (ObjName, EV_TI_PATTERN);
	    if (Pat != NULL) {
  		if (t_pin < 0) {			/* find open pin */
            		    fprintf (stdout, "Trigger %s - Unable to find free tester channel for trigger operation.", EV_NS(GetName ()));
		}
  		else if (TPin != t_pin) {					/* use one selected */
      		    for (int ii = 0; ii < MAX_PINS; ii++)
          		if (EV_CURTP -> GetPinLog (ii) == t_pin) {
			    char buff[128];
			    sprintf (buff, "%d", t_pin);
              		    if (evH_display_warning(buff, "Tester channel already in use") == FALSE)
                  		return FALSE;
  			}
		    TPin = t_pin;
	    	}
		int VecNum = lid.Vector ();
		if (Algorithm == EVH_HWT_Toggle)
		    VecNum = -2;
		else if (Algorithm == EVH_HWT_Clear)
		    VecNum = -1;
		scope_trigger (Pat, TPin, VecNum, TPhase, GetVSegmentId());			// Etic call
		if (t_pin >= 0)
		    fprintf (stdout, "%s - %s set to tester channel %d\n", EV_NS(GetName ()), EV_NS(TriggerAlgName (Algorithm)), TPin);
		else {
		    fprintf (stdout, "%s - %s set to Global Scope Trigger\n", EV_NS(GetName ()), EV_NS(TriggerAlgName (Algorithm)));
		}
	    }
	}
    }
    else if (Count > 0) {
      int error = 0;
      unsigned32 cache_segen = tr_read_int (TPA_0, SEGEN, ~0, &error) & EVr_SEGEN_DATA_MASK;;
      tr_write_int (VSEGEN, ~0, GetVSegmentId (), TR_SECURITY_CODE);
      tr_write_int (CPAFTC, ~0, Count, TR_SECURITY_CODE);
      tr_write_int (CPATM1, ~0, EVr_AC_PMCNT_ON | EVr_AC_PMADD_OFF, TR_SECURITY_CODE);
      tr_write_int (SEGEN, ~0,  cache_segen | EVr_SEGEN_WRITE_BIT, TR_SECURITY_CODE);
      fprintf (stdout, "%s - Global Scope Trigger set to count %d\n", EV_NS(GetName ()), Count);
      
    }
    if (Algorithm == EVH_HWT_Clear) {  // clear trigger by count.
      Count = 0;
      int error = 0;
      unsigned32 cache_segen = tr_read_int (TPA_0, SEGEN, ~0, &error) & EVr_SEGEN_DATA_MASK;;
      tr_write_int (VSEGEN, ~0, GetVSegmentId (), TR_SECURITY_CODE);
      tr_write_int (CPAFTC, ~0, Count, TR_SECURITY_CODE);
      tr_write_int (CPATM1, ~0, EVr_AC_PMCNT_OFF, TR_SECURITY_CODE);
      tr_write_int (SEGEN, ~0,  cache_segen | EVr_SEGEN_WRITE_BIT, TR_SECURITY_CODE);
      fprintf (stdout, "%s - Global Scope Trigger clear\n", EV_NS(GetName ()));

    }
#endif
    return TRUE;
}
#endif

/* ***************************************************************************** */
/* Member functions for class EVH_ScopeTrigger */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_ScopeTrigger::
EVH_ScopeTrigger (BaseSymbol &parent)
  : EVH_Setup (parent, EVH_HWT_ScopeTrigger, 0), ActiveTrigger (0),
    TriggerList (BASE_SHARED_SHMINFO), TriggerToExec (-1)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::EVH_ScopeTrigger ()");
}

EVH_ScopeTrigger::
EVH_ScopeTrigger (BaseSymbol &parent, const EVH_ScopeTrigger &obj)
  : EVH_Setup (parent, obj), ActiveTrigger (obj.ActiveTrigger), 
    TriggerList (BASE_SHARED_SHMINFO), TriggerToExec (-1)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::EVH_ScopeTrigger (const EVH_ScopeTrigger &)");
    int NumTriggers = obj.NumRows ();
    for (int ii = 0; ii < NumTriggers; ii++) {
	const EVH_TriggerRow *other_row = obj.GetRow (ii);
	if (other_row != NULL) {
	    EVH_TriggerRow *tr = new(BASE_SHARED_SHMINFO) EVH_TriggerRow (*this, *other_row);
	    TriggerList[ii] = *tr;
	}
    }
}

EVH_ScopeTrigger::
~EVH_ScopeTrigger ()
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::~EVH_ScopeTrigger ()");
    int NumTriggers = NumRows ();
    for (int ii = 0; ii < NumTriggers; ii++) {
	EVH_TriggerRow *tr = TriggerList[ii].dref ();
	if (tr != NULL) {
	    delete tr;
	    TriggerList[ii].Zap ();
	}
    }
    
}

void EVH_ScopeTrigger::
SetActiveTrigger (int which)
{
    ActiveTrigger = which;
    Notify ();
}

int EVH_ScopeTrigger::
GetActiveTrigger () const
{
    return ActiveTrigger;
}

boolean EVH_ScopeTrigger::
ExecuteAll ()
{
    TriggerToExec = -1;
    return Execute ();
}

int EVH_ScopeTrigger::
NumRows () const
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::NumRows ()");
    return TriggerList.LargestDefined () + 1;
}

const EVH_TriggerRow *EVH_ScopeTrigger::
GetRow (int row) const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::GetRow (%d)", row);
    if ((row >= 0) && (row < TriggerList.GetSize ()))
	return TriggerList[row].dref ();
    return NULL;
}
             // LTXtr07658 - New EVH_ScopeTrigger::GetRow() method to return non-constant
             // value so non-constant methods may be invoked 
             //                                                      TSM (11/19/99)    
EVH_TriggerRow *EVH_ScopeTrigger::GetRow(int row)
{
  TR_DEBUG1(HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::GetRow (%d)", row);

  if((row >= 0) && (row < TriggerList.GetSize()))
    return TriggerList[row].dref();

  return(NULL);

}    // End method EVH_ScopeTrigger::GetRow().

EVH_TriggerRow *EVH_ScopeTrigger::
ObtainRow (int which)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::ObtainRow (%d)", which);
    if (which == EVH_ST_GET_NEXT)
	which = TriggerList.FindEmpty ();
    if (which >= 0) {
    	EVH_TriggerRow *ret = TriggerList[which].dref ();
	if (ret == NULL) {
	    ret = new(BASE_SHARED_SHMINFO) EVH_TriggerRow (*this);
	    TriggerList[which] = *ret;
    	    Notify ();
	}
	return ret;
    }
    return NULL;
}


void EVH_ScopeTrigger::
DeleteRow (int which)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::DeleteRow (%d)", which);
    if ((which >= 0) && (which < TriggerList.GetSize ())) {
	EVH_TriggerRow *row = TriggerList[which].dref ();
	if (row != NULL) {
	    delete row;
	    TriggerList[which].Zap ();
	    Notify ();
	}
	TriggerList.Squeeze (which);
    }
}


int EVH_ScopeTrigger::
FindRow (const EVH_TriggerRow &row) const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::FindRow (0x%X)", &row);
    int ret = TriggerList.FindPtr (EVH_TriggerRowPtr(row));
    return ret;
}

int EVH_ScopeTrigger::
FindRow (const char *name) const
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVH_ScopeTrigger::FindRow (%s)", (name != NULL) ? name : EVh_NULL_STR);
    if (name != NULL) {
    	int NumTriggers = NumRows ();
    	for (int ii = 0; ii < NumTriggers; ii++) {
	    const EVH_TriggerRow *row = GetRow (ii);
	    if (row != NULL) {
		const char *RowName = row -> GetName ();
		if ((RowName != NULL) && (strcmp (RowName, name) == 0))
		    return ii;
	    }
	}
    }
    return -1;
}

void EVH_ScopeTrigger::
DebugDump__vtl (FILE * file, unsigned int indent, const char *) const 
{
    int NumTriggers = NumRows ();
    fprintf (file, "%sEVH_ScopeTrigger - NumRows = %d, Active Trigger = %d\n", EV_NS(Indent (indent)), NumTriggers, ActiveTrigger);
    for (int ii = 0; ii < NumTriggers; ii++) {
	const EVH_TriggerRow *tr = GetRow (ii);
	if (tr != NULL)
	    tr -> DebugDump (file, indent + 1);
    }
} 
#endif		// if !defined(PHASE_XS_EXEC)

#if defined(PHASE_XS_EXEC) 
boolean EVH_ScopeTrigger::
Execute__vtl ()
{
    evH_file = get_execfp( IO_HWT, stdout );
    if (TriggerToExec >= 0) {
	if (TriggerToExec < TriggerList.GetSize ()) {
	    EVH_TriggerRow *Row = TriggerList[TriggerToExec].dref ();
	    if (Row != NULL)
		Row -> Execute ();
	}
    }
    else {
	int NumTrigs = TriggerList.LargestDefined () + 1;
	for (int ii = 0; ii < NumTrigs; ii++) {
	    EVH_TriggerRow *Row = TriggerList[ii].dref ();
	    if (Row != NULL)
		Row -> Execute ();
	}
    }
    return TRUE;
}
#endif

/* ***************************************************************************** */
/* Member functions for class EVH_ObjectUpdate */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_ObjectUpdate::
EVH_ObjectUpdate (BaseSymbol &parent)
  : EVH_Setup (parent, EVH_HWT_ObjUpdate, 0), FN (),
    Obj (BASE_SHARED_SHMINFO), ExecObj (EVH_UDAll),
    ThreadIndex (0)
{
    for (int ii = 0; ii < EVH_NumUpdates; ii++)
	NeedUpdate[ii] = FALSE;
}

EVH_ObjectUpdate::
EVH_ObjectUpdate (BaseSymbol &parent, const EVH_ObjectUpdate &other)
  : EVH_Setup (parent, other), 
    FN (), Obj (BASE_SHARED_SHMINFO), ExecObj (EVH_UDAll),
    ThreadIndex (0)
{
    for (int ii = 0; ii < EVH_NumUpdates; ii++)
	NeedUpdate[ii] = FALSE;
}

EVH_ObjectUpdate::
~EVH_ObjectUpdate ()
{
    FN.SetNull(); 
}

void EVH_ObjectUpdate::
Resync () const
{
    EVH_ObjectUpdate *ptr = (EVH_ObjectUpdate *) this;
    EVO_FlowNode *FNode = EV_CURTP -> GetActiveEVOFlowNode ();
    EVO_FlowNode *LastFN = (EVO_FlowNode *)FN.dref ();
    if (FNode != LastFN) {
	ptr -> Obj.Zap ();
	ptr -> Obj.PreSize (4);
	ptr -> ThreadIndex = 0;
    	for (int jj = 0; jj < EVH_NumUpdates; jj++)
	    ptr -> NeedUpdate[jj] = FALSE;
	if (FNode != NULL) {
	    EVO_Test *Test = (EVO_Test *) FNode -> GetExecuteObj ();
	    if ((Test != NULL) && EVT_OBJ_IS_TEST(Test)) {
	    	int NumEntries = Test -> GetNumOfSetupObjects (EVT_ON_ENTRY);
	    	for (int ii = 0; ii < NumEntries; ii++) {
		    BaseSymbol *object = Test -> GetSetupObject (EVT_ON_ENTRY, ii);
		    if (object != NULL) {
		    	switch (object -> GetType ()) {
		    	case EV_LEVELS:
			  {
			    Levels *lev = (Levels*)object;
			    ptr -> Obj[Obj.LargestDefined () + 1] = lev;
			    break;
			  }

		    	case EV_PAT_SETUP:
// 			    ptr -> Seq = (EVO_PatSetup *)object; // fix later
// 			    ptr -> ThreadIndex = ((EVO_PatSetup *) object) -> GetActiveThreadIndex ();
			    break;
		    	default:
			    break;
			}
		    }
		}
	    }
	}
	ptr -> FN = *FNode;
    }
    ptr -> NeedUpdate[EVH_UDPatSeq] = FALSE;
    ptr -> NeedUpdate[EVH_UDThread] = FALSE;

    ptr -> NeedUpdate[EVH_UDLevels] = FALSE;
    int NumLevels = Obj.LargestDefined () + 1;
    int ii = 0;
    for (ii = 0; ii < NumLevels; ii++) {
	Levels *Lev = static_cast<Levels *>(Obj[ii].dref ());
	if ((Lev != NULL) && (Lev -> GetLStatus ().IsHWOutOfDate ()))
	    ptr -> NeedUpdate[EVH_UDLevels] = TRUE;
    }
    ptr -> NeedUpdate[EVH_UDAll] = FALSE;
    for (ii = 0; ii < EVH_UDAll; ii++)
	if (NeedUpdate[ii])
	    ptr -> NeedUpdate[EVH_UDAll] = TRUE;
}

boolean EVH_ObjectUpdate::
NeedsUpdate (evh_obj_update_sel sel) const
{
    Resync ();
    return NeedUpdate[sel];
}

boolean EVH_ObjectUpdate::
DoUpdate (evh_obj_update_sel sel)
{
#if defined(PHASE_EV_LIB)
    ExecObj = sel;
    return Execute ();
#else
    sel = sel;
    return FALSE;
#endif
}

void EVH_ObjectUpdate::
DebugDump__vtl (FILE *file, unsigned int indent, const char *) const
{
    EVO_FlowNode *flow_node = (EVO_FlowNode *) FN.dref ();
    fprintf (file, "%sEVH_ObjectUpdate - FlowNode = %s\n", EV_NS(Indent (indent)), EV_NS((flow_node != NULL) ? flow_node -> GetFullName () : EVh_NULL_STR));
    for (int ii = 0; ii < EVH_NumUpdates; ii++)
	fprintf (file, "%s%20s - NeedsUpdate = %s\n", EV_NS(Indent (indent+1)), EV_NS(UpdateSelectName (evh_obj_update_sel (ii))),
		EV_NS(BooleanName (NeedsUpdate (evh_obj_update_sel (ii)))));
}
#endif		// if !defined(PHASE_XS_EXEC)

#if defined(PHASE_XS_EXEC)
void EVH_ObjectUpdate::
UpdateLevels ()
{
    if (NeedUpdate[EVH_UDLevels]) {
    	int NumLevels = Obj.LargestDefined () + 1;
    	for (int ii = 0; ii < NumLevels; ii++) {
	    Levels *Lev = static_cast<Levels*>(Obj[ii].dref ());
	    if ((Lev != NULL) && (Lev -> GetLStatus ().IsHWOutOfDate ()))
		Lev -> Execute ();
	}
    }
}

boolean EVH_ObjectUpdate::
Execute__vtl()
{
    switch (ExecObj) {
    case EVH_UDLevels:
	UpdateLevels ();
	break;
    case EVH_UDPatSeq:
	break;
    case EVH_UDThread:
	break;
    case EVH_UDAll:
	UpdateLevels ();
	break;
    default:
	break;
    }
    return TRUE;
}
#endif

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */

#if !defined(PHASE_XS_EXEC)
EVH_Setup *EVO_Hardware::
GetSetup (HWT_subunit setup_num)
{
    if (setup_num < HWT_unit.GetSize ())
    	return HWT_unit[setup_num].dref ();
    return NULL;
}

const EVH_Setup *EVO_Hardware::
GetSetup (HWT_subunit setup_num) const
{
    if (setup_num < HWT_unit.GetSize ())
    	return HWT_unit[setup_num].dref ();
    return NULL;
}

EVH_Setup *EVO_Hardware::
ObtainSetup (HWT_subunit setup_num, const EVH_Setup *other)
{
    EVH_Setup *obj = HWT_unit[setup_num].dref ();

    if (obj == NULL) {
    	switch (setup_num) {
    	case EVH_HWT_CommandLine:
	    if (other != NULL)
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_CommandLine (*this, *((EVH_CommandLine *)other));
	    else
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_CommandLine (*this);
	    break;
    	case EVH_HWT_Display:
	    if (other != NULL)
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_Display (*this, *((EVH_Display *)other));
	    else
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_Display (*this);
	    break;
    	case EVH_HWT_Execute:
	    if (other != NULL)
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_Execute (*this, *((EVH_Execute *)other));
	    else
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_Execute (*this);
	    break;
    	case EVH_HWT_ScopeTrigger:
	    if (other != NULL)
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_ScopeTrigger (*this, *((EVH_ScopeTrigger *)other));
	    else
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_ScopeTrigger (*this);
	    break;
    	case EVH_HWT_ObjUpdate:
	    if (other != NULL)
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_ObjectUpdate (*this, *((EVH_ObjectUpdate *)other));
	    else
	    	obj = new(BASE_SYMBOL_SHMINFO) EVH_ObjectUpdate (*this);
	    break;
	case EVH_HWT_MAX:
    	default:
	    break;
	}
	if (obj != NULL)
	    HWT_unit[setup_num] = *obj;
    }
    return obj;
}

EVO_Hardware::
EVO_Hardware (const char *name)
  : BaseSymbol (name, EV_HARDWARE),
    HWT_unit (BASE_SYMBOL_SHMINFO), which_unit (0)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVO_Hardware::EVO_Hardware");

    for (int ii = 0; ii < EVH_HWT_MAX; ii++) {
	(void) ObtainSetup (HWT_subunit (ii));
    }
    EVO_HardwareArray &Rec = EV_CURTP -> Stage2 () -> GetHWObjs ();		/* Report to global HW array */
    int Pos = Rec.FindEmpty ();
    if (Pos >= 0) 
	Rec[Pos] = *this;
    HardwareID = Pos;
}

EVO_Hardware::
EVO_Hardware ()
  : BaseSymbol (EV_HARDWARE), HWT_unit (BASE_SYMBOL_SHMINFO), which_unit (0)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_0, FALSE, "ENTER EVO_Hardware::EVO_Hardware");

    for (int ii = 0; ii < EVH_HWT_MAX; ii++) {
	(void) ObtainSetup (HWT_subunit (ii));
    }
    EVO_HardwareArray &Rec = EV_CURTP -> Stage2 () -> GetHWObjs ();		/* Report to global HW array */
    int Pos = Rec.FindEmpty ();
    if (Pos >= 0) 
	Rec[Pos] = *this;
    HardwareID = Pos;
}

EVO_Hardware::
EVO_Hardware (const EVO_Hardware &other)
  : BaseSymbol (other), HWT_unit (BASE_SYMBOL_SHMINFO), which_unit (other.which_unit)
{
    int NumSetups = other.HWT_unit.LargestDefined () + 1;
    for (int ii = 0; ii < NumSetups; ii++) {
	const EVH_Setup *HSetup = other.GetSetup (HWT_subunit (ii));
	ObtainSetup (HWT_subunit (ii), HSetup);
    }
    EVO_HardwareArray &Rec = EV_CURTP -> Stage2 () -> GetHWObjs ();		/* Report to global HW array */
    int Pos = Rec.FindEmpty ();
    if (Pos >= 0) 
	Rec[Pos] = *this;
    HardwareID = Pos;
}

EVO_Hardware::
~EVO_Hardware ()
{
    int NumSetups = HWT_unit.LargestDefined () + 1;
    int ii = 0;
    for ( ii = 0; ii < NumSetups; ii++) {
	EVH_Setup *HSetup = GetSetup (HWT_subunit (ii));
	if (HSetup != NULL) {
	    delete HSetup;
	    HWT_unit[ii].Zap ();
	}
    }
    EVO_HardwareArray &Rec = EV_CURTP -> Stage2 () -> GetHWObjs ();		/* Report to global HW array */
    int NumRecs = Rec.LargestDefined () + 1;
    for (ii = 0; ii < NumRecs; ii++) {
    	if (Rec[ii].dref () == this) {
	    Rec[ii].Zap ();
	    break;
	}
    }
}

void EVO_Hardware::
DebugDump__vtl (FILE * file, unsigned int indent, const char *selector) const 
{
    BaseSymbol::DebugDump__vtl (file, indent, selector);
    int NumSetups = HWT_unit.LargestDefined () + 1;
    for (int ii = 0; ii < NumSetups; ii++) {
	const EVH_Setup *HSetup = GetSetup (HWT_subunit (ii));
	HSetup -> DebugDump (file, indent + 1, selector);
    }
}

void EVO_Hardware::
NotifyAll (int16 message)
{
    EVO_HardwareArray &Arr = EV_CURTP -> Stage2 () -> GetHWObjs ();
    int NumHWs = Arr.LargestDefined () + 1;
    for (int ii = 0; ii < NumHWs; ii++) {
	EVO_Hardware *HW = Arr[ii].dref ();
	if (HW != NULL)
	    HW -> Notify (EV_CHANGE_USER_MODE, message);
    }
}
#endif		// if !defined(PHASE_XS_EXEC)

#if defined(PHASE_XS_EXEC)
boolean EVO_Hardware::
ExecCommands ()
{
    boolean ret = FALSE;
    EVH_Setup *HSetup = GetSetup (HWT_subunit (which_unit));
    if (HSetup != NULL)
    	ret =  HSetup -> ExecCommand ();
    Notify (EV_CHANGE_USER_MODE, EVH_HWT_MAX);
    return ret;
}

#elif defined(PHASE_EXEC_LIB)

extern void UTL_ExecuteHardwareTool(const char *name);

boolean EVO_Hardware::
Execute__vtl ()
{
    UTL_ExecuteHardwareTool(GetFullName());
    return TRUE;
}
#endif


