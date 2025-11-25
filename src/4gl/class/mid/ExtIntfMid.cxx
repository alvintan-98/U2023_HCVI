/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: ExtIntfMid.cxx
 
              Ivy Chow Sept. 26, 1993

	History:

 ***************************************************************************/

#include <ExtIntfMid_internal.hxx>
#include <TestProg.hxx>
#include <mtplib/mtp_client.hxx>



/****************************************************************************
    ExtIntfGpibDataStruct
 **************************************************************************/
ExtIntfGpibDataStruct::ExtIntfGpibDataStruct():fid(0)
{
  gpibString[0] = '\0';
}

ExtIntfGpibDataStruct::~ExtIntfGpibDataStruct()
{
  fid = 0;
  gpibString[0] = '\0';
}


/******************************************************************************
					evm_BaseExtIntfMethod
 *****************************************************************************/
  
evm_BaseExtIntfMethod::EIfunction_names_struct EIfunc_names[] = {
/*
static struct {
    evm_BaseExtIntfMethod::ExtIntfFunction function;
    const char *name;
    const char *function_name;
    const char *prototype_name;
    const char *func_definition;
} function_names[] = {
*/

    {
	evm_BaseExtIntfMethod::EXTINTF_INIT, "EXTINTF_INIT", "ExtIntfInit",
	"virtual void ExtIntfInit( ProgramControl *program, const int head );",
	"void %s::ExtIntfInit( ProgramControl *program, const int head )"
    },
    {
	evm_BaseExtIntfMethod::EXTINTF_INPUT, "EXTINTF_INPUT", "ExtIntfInput",
	"virtual void ExtIntfInput( ProgramControl *program, int head, int hwid, int event );",
	"void %s::ExtIntfInput( ProgramControl *program, int head, int hwid, int event )"
    },
    {
	evm_BaseExtIntfMethod::EXTINTF_EXIT, "EXTINTF_EXIT", "ExtIntfExit",
	"virtual void ExtIntfExit( ProgramControl *program, boolean last );",
	"void %s::ExtIntfExit( ProgramControl *program, boolean last )"
    },
    {
	evm_BaseExtIntfMethod::START_TEST, "START_TEST", "StartTest",
	"virtual void StartTest( ProgramControl *program, const char *text_msg );",
	"void %s::StartTest( ProgramControl *program, const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::END_OF_TEST, "END_OF_TEST", "EndOfTest",
	"virtual void EndOfTest( ProgramControl *program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[]);",
	"void %s::EndOfTest( ProgramControl *program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[])",
    },
    {
	evm_BaseExtIntfMethod::RESETTING, "RESETTING", "Resetting",
	"virtual void Resetting( ProgramControl *program,const char *text_msg );",
	"void %s::Resetting( ProgramControl *program,const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::END_OF_RESET, "END_OF_RESET", "EndOfReset",
	"virtual void EndOfReset( ProgramControl *program,const char *text_msg );",
	"void %s::EndOfReset( ProgramControl *program,const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::TEST_PROG_STATE_CHANGE, "TEST_PROG_STATE_CHANGE", "ChangeState",
	"virtual void ChangeState( ProgramControl *program,EVX_PROGRAM_STATE state,const char *text_msg );",
	"void %s::ChangeState( ProgramControl *program,EVX_PROGRAM_STATE state,const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::LOADING_TEST_PROG, "LOADING_TEST_PROG", "LoadTestProg",
	"virtual void LoadTestProg( ProgramControl *program, const char *text_msg );",
	"void %s::LoadTestProg( ProgramControl *program, const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::END_OF_LOAD_TEST_PROG, "END_OF_LOAD_TEST_PROG", "EndLoadTestProg",
	"virtual void EndLoadTestProg( ProgramControl *program,const char *text_msg );",
	"void %s::EndLoadTestProg( ProgramControl *program,const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::SAVING_TEST_PROG, "SAVING_TEST_PROG", "SaveTestProg",
	"virtual void SaveTestProg( ProgramControl *program,const char *text_msg );",
	"void %s::SaveTestProg( ProgramControl *program,const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::END_OF_SAVE_TEST_PROG, "END_OF_SAVE_TEST_PROG", "EndSaveTestProg",
	"virtual void EndSaveTestProg( ProgramControl *program,const char *text_msg );",
	"void %s::EndSaveTestProg( ProgramControl *program,const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::DELETING_TEST_PROG, "DELETING_TEST_PROG", "DeletingTestProg",
	"virtual void DeletingTestProg( ProgramControl *program, const char *text_msg );",
	"void %s::DeletingTestProg( ProgramControl *program, const char *text_msg )"
    },
    {
	evm_BaseExtIntfMethod::END_OF_DELETE_TEST_PROG, "END_OF_DELETE_TEST_PROG", "EndDeleteTestProg",
	"virtual void EndDeleteTestProg( ProgramControl *program, const char *text_msg );",
	"void %s::EndDeleteTestProg( ProgramControl *program, const char *text_msg )"
    },
    {
      evm_BaseExtIntfMethod::ERROR_REPORT, "ERROR_REPORT", "ErrorReport",
      "virtual void ErrorReport( ProgramControl *program, boolean response, const char *error_msg, int num_of_buttons, const char *button_labels, const char *severity, WORD destination );",
      "void %s::ErrorReport( ProgramControl *program, boolean response, const char *error_msg, int num_of_buttons, const char *button_labels, const char *severity,  WORD destination )"
    },
    {
      evm_BaseExtIntfMethod::EVXIO_MESSAGE, "EVXIO_MESSAGE", "EvxioMessage",
      "virtual void EvxioMessage( ProgramControl *program, boolean responseNeeded, boolean responseAquired, const char *evxio_msg, DSP_HDR *rpl, SOCK_IPC *sipc );",
      "void %s::EvxioMessage( ProgramControl *program, boolean responseNeeded, boolean responseAquired, const char *evxio_msg, DSP_HDR *rpl, SOCK_IPC *sipc )"
    },
    {
      evm_BaseExtIntfMethod::EXTINTF_CHANGE_DLOG, "EXTINTF_CHANGE_DLOG", "ExtIntfChangeDlog", 
      "virtual void ExtIntfChangeDlog( ProgramControl *program, const EVX_DLOG_STATE state, const char *text_msg );",
      "void %s::ExtIntfChangeDlog ( ProgramControl *program, const EVX_DLOG_STATE state, const char *text_msg )"
    },
    {
      evm_BaseExtIntfMethod::EXTINTF_SOCKET_CONNECT, "EXTINTF_SOCKET_CONNECT", "ExtIntfSocketConnection", 
      "virtual void ExtIntfSocketConnection( ProgramControl *program, int port_number, const char *hostName, int head, const char *eim_name );",
      "void %s::ExtIntfSocketConnection (ProgramControl *program, int port_number, const char *hostName, int head, const char *eim_name )"
    },
    {
      evm_BaseExtIntfMethod::EXTINTF_SEND_COMMAND, "EXTINTF_SEND_COMMAND", "ExtIntfSendCommand",
      "virtual void  ExtIntfSendCommand( ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid );",
      "void %s::ExtIntfSendCommand( ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid )" 
    }, 
    {
      evm_BaseExtIntfMethod::EXTINTF_GET_DATA, "EXTINTF_GET_DATA", "ExtIntfGetData",
      "virtual void  ExtIntfGetData( ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid );",
      "void %s::ExtIntfGetData( ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid )" 
    },  
    {
      evm_BaseExtIntfMethod::EXTINTF_TIMER_EXPIRE, "EXTINTF_TIMER_EXPIRE", "ExtIntfTimerExpire",
      "virtual void  ExtIntfTimerExpire( ProgramControl *program, const int timerId );",
      "void %s::ExtIntfTimerExpire( ProgramControl *program, const int timerId )" 
    }, 
    {
      evm_BaseExtIntfMethod::EXTINTF_BEFORE_CAL, "EXTINTF_BEFORE_CAL", "ExtIntfBeforeCalibration",
      "virtual void  ExtIntfBeforeCalibration( ProgramControl *program, const char *text_msg );",
      "void %s::ExtIntfBeforeCalibration( ProgramControl *program, const char *text_msg )" 
    }, 
    {
      evm_BaseExtIntfMethod::EXTINTF_AFTER_CAL, "EXTINTF_AFTER_CAL", "ExtIntfAfterCalibration",
      "virtual void  ExtIntfAfterCalibration( ProgramControl *program, const char *text_msg );",
      "void %s::ExtIntfAfterCalibration( ProgramControl *program, const char *text_msg )" 
    }, 
    {
	evm_BaseExtIntfMethod::ExtIntfFunction (0), "", ""
    }
};

// this call is moved to $ms/rtm/globals.cxx, so it can get initialized from a dynamic library 10-27-94 VG
// evm_BaseExtIntfMethod::EIfunction_names_struct *evm_BaseExtIntfMethod::function_names = &EIfunc_names[0];

const char *evm_BaseExtIntfMethod::
Name (ExtIntfFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].name;
    return "";
};				       /* Name() */

const char *evm_BaseExtIntfMethod::
FunctionName (ExtIntfFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].function_name;
    return "";
};				       /* FunctionName() */

const char *evm_BaseExtIntfMethod::
PrototypeName (ExtIntfFunction func, const char* indent, const char*, const char*)
{
	if (indent == NULL) indent = "";

	for (int ii = 0; function_names[ii].function; ii++)
		if (function_names[ii].function == func)
			{
			char buffer[200];
            /* create the wrapper for execute */
			sprintf (buffer, function_names[ii].prototype_name, indent);
			return EV_Buffer::Submit(buffer);
			}
    return "";
};				       /* PrototypeName() */

const char *evm_BaseExtIntfMethod::
FunctionDefinition (ExtIntfFunction func, const char* class_name, const char*)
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


int evm_BaseExtIntfMethod::
NumOfFlags () 
{
    int ii = 0;
    for (ii = 0; strcmp(function_names[ii].function_name,""); ii++);
    return ii;
};				       /* NumOfFlags() */

int evm_BaseExtIntfMethod::
NumOfFlagsSet (ExtIntfFunction func) 
{
    int count = 0;
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function & func)
	    count++;
    return count;
};				       /* NumOfFlagsSet() */


int evm_BaseExtIntfMethod::
Which (ExtIntfFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return ii;
    return -1;
};				       /* Which() */

boolean evm_BaseExtIntfMethod::
IsFlagSet (ExtIntfFunction func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	return boolean (function_names[which].function & func);
    return FALSE;
};				       /* IsFlagSet() */

void evm_BaseExtIntfMethod::
SetFlag (ExtIntfFunction & func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	func = (ExtIntfFunction)(func | function_names[which].function);
};				       /* SetFlag() */


#if defined(PHASE_EXEC_LIB) 
evm_BaseExtIntfMethod::
evm_BaseExtIntfMethod ():evm_BaseMethod (EV_EXT_INTERFACE, 1), 
 errorResponseDestination (0), 
 evxioResponseDestination(), 
 evxioSipc(0),
 gpibDataNextAvail (0)
{
};				       /* evm_BaseExtIntfMethod */

evm_BaseExtIntfMethod::~evm_BaseExtIntfMethod( void )
{
   errorResponseDestination = 0;
   evxioSipc                = NULL;
}

/* The following virtual functions are defaults. Each is used only if the ExtIntfMethod programmer
	doesn't supply it. */

void evm_BaseExtIntfMethod::
ExtIntfInit(ProgramControl *FOR_DEBUG( program ), const int FOR_DEBUG( head ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfInit(program=0x%08x head=%d) this=%08x",program, head, this);
};

void evm_BaseExtIntfMethod::
ExtIntfInput(ProgramControl *FOR_DEBUG( program ), int FOR_DEBUG( head ),
		int FOR_DEBUG( hwid ), int FOR_DEBUG( event ) )
{
    TR_DEBUG4 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfInput(program=0x%x,head=%d,hwid=0x%x,event=0x%x",program,head,hwid,event);
};

void evm_BaseExtIntfMethod::
ExtIntfExit(ProgramControl *FOR_DEBUG( program ), boolean FOR_DEBUG( last ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfExit(program=0x%x,last=%d) this=%08x",program,last,this);
};

void evm_BaseExtIntfMethod::
StartTest(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::StartTest(program=0x%x,text_msg=%s) this=%08x",program,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
EndOfTest(ProgramControl *FOR_DEBUG( program ), const int array_size,
		const int FOR_DEBUG( site )[], const int FOR_DEBUG( serial )[],
		const int FOR_DEBUG( hwbin )[], const int FOR_DEBUG( swbin )[],
		const int FOR_DEBUG( pass )[])
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::EndOfTest(program=0x%x, array_size=%d, this=%08x ", program,array_size,this);

    if (TR_DEBUG (MID_EI, BIT_0, 0))
      {
	for(int ii=1; ii<array_size; ii++) {
	  TR_DEBUG2 (MID_EI, BIT_0, 0, "site[%d]=%d", ii, site[ii]);
	  TR_DEBUG2 (MID_EI, BIT_0, 0, "serial[%d]=%d", ii, serial[ii]);
	  TR_DEBUG2 (MID_EI, BIT_0, 0, "hwbin[%d]=%d", ii, hwbin[ii]);
	  TR_DEBUG2 (MID_EI, BIT_0, 0, "swbin[%d]=%d", ii, swbin[ii]);
	  TR_DEBUG2 (MID_EI, BIT_0, 0, "pass[%d]=%d", ii, pass[ii]);
	}
      }
};

void evm_BaseExtIntfMethod::
Resetting(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::Resetting(program=0x%x text_msg=%s) this=%08x",program,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
EndOfReset(ProgramControl *FOR_DEBUG( program ),const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::EndOfReset(program=0x%x text_msg=%s) this=%08x",program,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
ChangeState(ProgramControl *FOR_DEBUG( program ), EVX_PROGRAM_STATE FOR_DEBUG( state ),
		const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG4 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ChangeState(program=0x%x state=0x%x text_msg=%s) this=%08x",program,state,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
LoadTestProg(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::LoadTestProg(program=0x%x,text_msg=%s) this=%08x",program,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
EndLoadTestProg(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::EndLoadTestProg(program=0x%x text_msg=%s) this=%08x", program, EV_NS(text_msg), this);
};

void evm_BaseExtIntfMethod::
SaveTestProg(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::SaveTestProg(program=0x%x text_msg=%s) this=%08x",program, EV_NS(text_msg), this);
};

void evm_BaseExtIntfMethod::
EndSaveTestProg(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::EndSaveTestProg(program=0x%x text_msg=%s) this=%08x", program, EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
DeletingTestProg(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::DeletingTestProg(program=0x%x,text_msg=%s) this=%08x",program,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
EndDeleteTestProg(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::EndDeletingTestProg(program=0x%x,text_msg=%s) this=%08x",program,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
ErrorReport(ProgramControl *FOR_DEBUG( program ), boolean FOR_DEBUG( response ),
		const char *FOR_DEBUG( error_msg ), int FOR_DEBUG( num_of_buttons ), const char *FOR_DEBUG( button_labels ), const char *FOR_DEBUG( severity ),  WORD /* destination */)
{
  TR_DEBUG7 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ErrorReport(program=0x%x,response=%d,error_msg=%s,num_of_buttons=%d,button_labels=%s,severity=%s ) this=%08x",program,response,EV_NS(error_msg),num_of_buttons, EV_NS(button_labels),EV_NS(severity),this);
};

void evm_BaseExtIntfMethod::
EvxioMessage(ProgramControl *FOR_DEBUG( program ), boolean FOR_DEBUG( responseNeeded ),
		boolean FOR_DEBUG( responseAquired ), const char *  /* evxio_msg  */, DSP_HDR *FOR_DEBUG( rpl ),
		SOCK_IPC *FOR_DEBUG( sipc ) )
{
  TR_DEBUG6 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::EvxioMessage(program=0x%x,responseNeeded=%d,responseAquried=%d,rpl=0x%x, sipc=0x%x) this-%08x",program,responseNeeded, responseAquired,rpl,sipc,this);
}

void evm_BaseExtIntfMethod::
ExtIntfChangeDlog(ProgramControl *FOR_DEBUG( program ), const EVX_DLOG_STATE /*  state  */,
		const char *FOR_DEBUG( text_msg ) )
{
    TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfChangeDlog(program=0x%x,text_msg=%s) this=%08x",program,EV_NS(text_msg),this);
};

void evm_BaseExtIntfMethod::
ExtIntfSocketConnection(ProgramControl *FOR_DEBUG( program ), int FOR_DEBUG( port_number ),
		const char *FOR_DEBUG( hostName ), int FOR_DEBUG( head ), const char *FOR_DEBUG( eim_name ) )
{
    TR_DEBUG6 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfSocketConnection(program=0x%x,port_number=%d,hostName=%s,head=%d,eim_name=%s) this=%08x",
	       program,port_number,EV_NS(hostName),head,EV_NS(eim_name),this);
};

void evm_BaseExtIntfMethod::
ExtIntfSendCommand(ProgramControl *FOR_DEBUG( program ), const ExtIntfPort /*  port_type */,
		const int FOR_DEBUG( address ), const char *FOR_DEBUG( commandData ),
		const int FOR_DEBUG( responseNeeded ), const int FOR_DEBUG( fid ) )
{
  TR_DEBUG6 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfSendGpibCommand(program=0x%x,address=%d,commandData=%s,responseNeeded=%d,fid=%d,) this=%08x", 
	     program, address, EV_NS(commandData), responseNeeded, fid, this);
}

void evm_BaseExtIntfMethod::
ExtIntfGetData(ProgramControl *FOR_DEBUG( program ), const ExtIntfPort /*  port_type  */,
		const int FOR_DEBUG( address ), char *FOR_DEBUG( commandData ), const int FOR_DEBUG( fid ) )
{
  TR_DEBUG5 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfSendGpibCommand(program=0x%x,address=%d,commandData=%s,,fid=%d,) this=%08x", 
	     program, address, EV_NS(commandData), fid, this);
}

void evm_BaseExtIntfMethod::
ExtIntfTimerExpire(ProgramControl *FOR_DEBUG( program ), const int FOR_DEBUG( timerId ) )
{
  TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfTimerExpire(program=0x%x timerId=%d) this=%08x",
	     program, timerId, this);
}

void evm_BaseExtIntfMethod::
ExtIntfBeforeCalibration(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
  TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfBeforeCalibration(program=0x%x text_msg=%s) this=%08x",
	     program, EV_NS(text_msg), this);
}

void evm_BaseExtIntfMethod::
ExtIntfAfterCalibration(ProgramControl *FOR_DEBUG( program ), const char *FOR_DEBUG( text_msg ) )
{
  TR_DEBUG3 (MID_EI, BIT_0, 0, "Executing evm_BaseExtIntfMethod::ExtIntfAfterCalibration(program=0x%x text_msg=%s) this=%08x",
	     program, EV_NS(text_msg), this);
}

void evm_BaseExtIntfMethod::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_BaseExtIntfMethod::DebugDump. this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    evm_BaseMethod::DebugDump (fout, indent + 1);
    fprintf (fout, "%sExit evm_BaseExtIntfMethod::DebugDump\n", EV_NS(BaseSymbol::Indent (indent)));
};				       /* DebugDump() */




#endif

/***************************************************************************
					evm_ExtIntfMidData
 **************************************************************************/

#if defined(PHASE_EXEC_LIB) 
evm_ExtIntfMidData::
evm_ExtIntfMidData (const char *name,
		    int rev,
		    const char *file,
		    const char *date,
		    const char *descr,
		    evm_BaseExtIntfMethod::ExtIntfFunction function,
		    const char *filter,
		    method_siteType ms_type,		    
		    const char *build_info):

evm_BaseMidData (EV_EXT_INTERFACE, 1, name, rev, file, date, descr, EXPR_NONE,
		 "", NULL, 0, NULL, 0, filter, ms_type, build_info),
FunctionFlags (function)
{
};				       /* evm_ExtIntfMidData() */

evm_ExtIntfMidData::evm_ExtIntfMidData(
   const char*	                           the_name,
   int		                           the_rev,
   const char*	                           the_file,
   const char*	                           the_date,
   const char*	                           the_descr,
   EV_Enum*	                           the_elist,
   int		                           the_elist_size,
   EV_MidParam*	                           the_plist,
   int		                           the_plist_size,
   evm_BaseExtIntfMethod::ExtIntfFunction  the_function,
   const char*	                           the_filter,
   method_siteType                         the_ms_type,
   const char*                             the_build_info )
   : evm_BaseMidData( EV_EXT_INTERFACE,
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
     FunctionFlags( the_function )
{} // evm_ExtIntfMidData::evm_ExtIntfMidData */

boolean evm_ExtIntfMidData::
InstallIntoSharedMemory ()
{
    TR_DEBUG2 (MID_EI, BIT_6, 0, "Executing evm_ExtIntfMidData::InstallIntoSharedMemory() this=%08x (%s)", this, GetName ());

    BaseSymbol *symbol_ptr = TR_FindSymbol (GetName ());
    TR_DEBUG2 (MID_EI, BIT_7, 0, "In evm_ExtIntfMidData::InstallIntoSharedMemory(%s) : TR_FindSymbol=%08x", GetName (), symbol_ptr);

    if (symbol_ptr == NULL) {
	EVO_ExtIntfMid *evo_mid_ptr = new(BASE_SHMINFO) EVO_ExtIntfMid (*this);
	symbol_ptr = TR_FindSymbol (GetName ());
	if (symbol_ptr == NULL) {
	    EV_WARNING1 (0, "Installation of EVO_ExtIntfMid into symbol table failed. Mid's name=%s", GetName ());
	    return FALSE;
	}
    }

    if (symbol_ptr -> GetType () != EV_MID_EXT_INTF) {
       EV_WARNING3( 0, "%s is in symbol table, but its type is wrong for "
                    "EVO_ExtIntfMid! (type=%d; %s)", GetName(),
                    symbol_ptr->GetType(),
                    EV_NS( ev_GetTypeStr( symbol_ptr->GetType())));
	return FALSE;
    }
    EVO_ExtIntfMid *mid_ptr = (EVO_ExtIntfMid *) symbol_ptr;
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

    if (TR_DEBUG1 (MID_EI, BIT_8, 0, "In evm_ExtIntfMidData::InstallIntoSharedMemory(%s) - DebugDumps:", GetName ())) {
	DebugDump (stderr, 2);
	mid_ptr -> DebugDump (stderr, 2, NULL);
    }

    boolean same_date = boolean( strcmp( CompileDate (),
                                         mid_ptr->GetMethodDate()) == 0 );
    if( !same_date ) // || need_update )
    {
       mid_ptr->Rename(mid_ptr->MakeNewName( "EVMIDNAME" ));
       EVO_ExtIntfMid* new_mid_ptr = new(BASE_SHMINFO) EVO_ExtIntfMid( *this );
       EV_ASSERT0( new_mid_ptr != 0, "Couldn't recreate mid in shared memory "
                   "for resync" );
       same_date
          = ( ( strcmp( CompileDate(), new_mid_ptr->GetMethodDate() ) == 0 )
              ? TRUE : FALSE );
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
    } // if not same date

    return same_date;
};				       /* InstallIntoSharedMemory() */


boolean evm_ExtIntfMidData::
VerifySharedMemory ()
{
    EVO_ExtIntfMid *mid_ptr = (EVO_ExtIntfMid *) TR_FindSymbol (GetName (), EV_MID_EXT_INTF);
    EV_ASSERT2 (mid_ptr != NULL, "evm_ExtIntfMidData::VerifySharedMemory(): TR_FindSymbol(%s,%s) failed!", GetName (), ev_GetTypeStr (EV_MID_EXT_INTF));
    return TRUE;		       /* HELP */

};				       /* VerifySharedMemory() */

void evm_ExtIntfMidData::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_ExtIntfMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    evm_BaseMidData::DebugDump (fout, indent + 1);
    int num_flags = NumOfFlagsSet ();
    fprintf (fout, "%sFunctionFlags=%08x,\tNumOfFlagsSet=%d:\n", EV_NS(BaseSymbol::Indent (indent + 1)), GetFunctionFlags (), NumOfFlagsSet ());
    for (int ii = 0; ii < num_flags; ii++)
        fprintf (fout, "%sFunctionFlag #%d=%08x (%s)\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, GetFunctionFlag (ii),
            EV_NS(evm_BaseExtIntfMethod::Name (GetFunctionFlag (ii))));
    fprintf (fout, "%sExit evm_ExtIntfMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 pointer
};				       /* DebugDump() */

#endif
