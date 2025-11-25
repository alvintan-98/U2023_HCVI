/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: TMMid.cxx - Test Method Method Interface Desriptor
		code that implements the shared memory class (classes that
		are hidden from Test Method programmers).

 ***************************************************************************/


#include <Test.hxx>


/*****************************************************************************************************
					evm_BaseTestMethod
 *****************************************************************************************************/
/* The following line has been rewritten to go with C++3.0   Neela 10/1/93 */

evm_BaseTestMethod::TMfunction_names_struct TMfunc_names[] = { 
    {
	evm_BaseTestMethod::EXECUTE, "EXECUTE", "Execute",
	"virtual evm_ReturnValue ExecuteWrapper( void ) { return %s(Execute()); } \n"
	"%s%-23s Execute( void );",                                     /* first %s for value converter, second %s for indent, third %s for result type name */
	"%s %s::Execute( void )",					/* first %s for result type, second %s for class name */
    },
    {
	evm_BaseTestMethod::EXECUTE_PHASE, "EXECUTE_PHASE", "ExecutePhase",
	"virtual evm_ReturnValue ExecutePhaseWrapper( int phase ) { return %s(ExecutePhase(phase)); } \n"
	"%s%-23s ExecutePhase( int phase);",                             /* first %s for value converter, second %s for indent, third %s for result type name */
	"%s %s::ExecutePhase( int phase)",				 /* first %s for result type, second %s for class name */
    },
    {
	evm_BaseTestMethod::MAKE_READY, "MAKE_READY", "MakeReady",
	"virtual void            MakeReady( EVt_MethodStages stage );",
	"void %s::MakeReady( EVt_MethodStages  )"
    },
    {
	evm_BaseTestMethod::STARTUP, "STARTUP", "StartUp",
	"virtual void            StartUp( void );",
	"void %s::StartUp( void )"
    },
    {
	evm_BaseTestMethod::PARAMCHECK, "PARAMCHECK", "ParamCheck",
	"virtual boolean         ParamCheck( void );",
	"boolean %s::ParamCheck( void )"
    },
    {
	evm_BaseTestMethod::RT_PARAMCHECK, "RT_PARAMCHECK", "RTParamCheck",
	"virtual evm_ReturnValue RTParamCheck( boolean &result );",
	"evm_ReturnValue %s::RTParamCheck( boolean &result )"
    },
    {
	evm_BaseTestMethod::RESET, "RESET", "Reset",
	"virtual void            Reset( void );",
	"void %s::Reset( void )"
    },
    {
	evm_BaseTestMethod::RELEASE, "RELEASE", "Release",
	"virtual void            Release( void );",
	"void %s::Release( void )"
    },
    {
	evm_BaseTestMethod::HELP, "HELP", "Help",
	"virtual void            Help( void );",
	"void %s::Help( void )"
    },
    {
	evm_BaseTestMethod::PROGRAM_LOAD, "PROGRAM_LOAD", "ProgramLoad",
	"static  void            ProgramLoad ( void );",
	"void %s::ProgramLoad( void )"
    },
    {
	evm_BaseTestMethod::PROGRAM_UNLOAD, "PROGRAM_UNLOAD", "ProgramUnLoad",
	"static  void            ProgramUnLoad ( void );",
	"void %s::ProgramUnLoad( void )"
    },
    {
	evm_BaseTestMethod::PROCESS_START, "PROCESS_START", "ProcessStart",
	"static  void            ProcessStart ( void );",
	"void %s::ProcessStart( void )"
    },
    {
	evm_BaseTestMethod::PROCESS_END, "PROCESS_END", "ProcessEnd",
	"static  void            ProcessEnd ( void );",
	"void %s::ProcessEnd( void )"
    },
    {
	evm_BaseTestMethod::RESET_RECOVER, "RESET_RECOVER", "ResetRecover",
	"static  void            ResetRecover( void );",
	"void %s::ResetRecover( void )"
    },
    {
	evm_BaseTestMethod::END_FUNCTIONS, "END_FUNCTIONS", "", "", ""
    },
    {
	evm_BaseTestMethod::TMFunction (0), "", ""
    }
};

// this call is moved to $ms/rtm/globals.cxx, so it can get initialized from a dynamic library 10-27-94 VG
// evm_BaseTestMethod::TMfunction_names_struct *evm_BaseTestMethod::function_names	= &TMfunc_names[0];

const char *evm_BaseTestMethod::
Name (TMFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].name;
    return "";
};				       /* Name() */

const char *evm_BaseTestMethod::
FunctionName (TMFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].function_name;
    return "";
};				       /* FunctionName() */

const char *evm_BaseTestMethod::
PrototypeName (TMFunction func, const char* indent, const char* result_type,
               const char* conv_func)
{

	if (indent == NULL) indent = "";
	if (result_type == NULL) result_type = "";

	for (int ii = 0; function_names[ii].function; ii++)
		if (function_names[ii].function == func)
			{
			char buffer[200];
                        const char *cfunc = "";
                        if ((function_names[ii].function == evm_BaseTestMethod::EXECUTE ||
                             function_names[ii].function == evm_BaseTestMethod::EXECUTE_PHASE)
                            && strcmp(conv_func, "NULL") != 0)
                          cfunc = conv_func;
                          sprintf (buffer, function_names[ii].prototype_name, cfunc,
                                   indent, result_type); /* create the wrapper for execute */
	    	return EV_Buffer::Submit(buffer);
			}
    return "";
};				       /* PrototypeName() */

const char *evm_BaseTestMethod::
FunctionDefinition (TMFunction func, const char* class_name, const char* result_type)
{
	if (result_type == NULL) result_type = "";
	if (class_name == NULL) class_name = "";

	for (int ii = 0; function_names[ii].function; ii++)
		if (function_names[ii].function == func)
			{
			char buffer[200];
			if (function_names[ii].function == evm_BaseTestMethod::EXECUTE ||
                            function_names[ii].function == evm_BaseTestMethod::EXECUTE_PHASE)
				sprintf (buffer, function_names[ii].func_definition, result_type, class_name); /* create the definition for execute */
			else
				sprintf (buffer, function_names[ii].func_definition, class_name); /* create the definition for other func */
	    	return EV_Buffer::Submit(buffer);
			}
    return "";
}


int evm_BaseTestMethod::
NumOfFlags ()
{
    int ii = 0;
    for (ii = 0; strcmp(function_names[ii].function_name,""); ii++);
    return ii;
};				       /* NumOfFlags() */

int evm_BaseTestMethod::
NumOfFlagsSet (TMFunction func)
{
    int count = 0;
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function & func)
	    count++;
    return count;
};				       /* NumOfFlagsSet() */


int evm_BaseTestMethod::
Which (TMFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return ii;
    return -1;
};				       /* Which() */

boolean evm_BaseTestMethod::
IsFlagSet (TMFunction func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	return boolean (function_names[which].function & func);
    return FALSE;
};				       /* IsFlagSet() */

void evm_BaseTestMethod::
SetFlag (TMFunction & func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	func = (TMFunction)(func | function_names[which].function);
};				       /* SetFlag() */

/* ********************************************************************** */

MethodStatusType::
MethodStatusType () :
    MethodStatus (0),
    PerColumnMethodStatus (0, 16)
{
    // Intentionaly kelp blank
}

MethodStatusType::
~MethodStatusType ()
{
    // Intentionaly kelp blank
}

boolean MethodStatusType::
VarianceChecked () const
{
    return ((GetMethodStatus () & EVM_VARIANCE_CHECKED) != 0);
}

boolean MethodStatusType::
Invariant () const
{
    return (VarianceChecked () && ((GetMethodStatus () & EVM_INVARIANT) != 0));
}

void MethodStatusType::
SetInvariant (boolean invariant)
{
    if (invariant) {
	SetMethodStatus (EVM_INVARIANT);
    }
    else {
	ResetMethodStatus (EVM_INVARIANT);
    }
    SetMethodStatus (EVM_VARIANCE_CHECKED);
}

void MethodStatusType::
ClearInvariant ()
{
    if (IsCalMethod () == FALSE) {
	ResetMethodStatus (EVM_VARIANCE_CHECKED);
    }
}
void MethodStatusType::
SetMethodStatus (unsigned32 status)
{
    MethodStatus |= status;
}


void MethodStatusType::
ResetMethodStatus (unsigned32 status)
{
    MethodStatus &= ~status;

    // Need special handling for EVM_VARIANCE_CHECKED, EVM_INVARIANT and EVM_PCHECK_PASSING
    // Anyone reset those bits, corresponding bits in PerColumnMethodStatus should also get reset.
    if ((status & EVM_VARIANCE_CHECKED) != 0) {
	// Resetting of EVM_VARIANCE_CHECKED in MethodStatus should also
	// reset corresponding EVM_VARIANCE_CHECKED bits in PerColumnMethodStatus.
	int max_column = PerColumnMethodStatus.GetSize ();
	for (int col = 0; col < max_column; col++) {
	    ResetColumnMethodStatus (col, EVM_VARIANCE_CHECKED);
	}
    }
    if ((status & EVM_INVARIANT) != 0) {
	// Resetting of EVM_INVARIANT in MethodStatus should also
	// reset corresponding EVM_INVARIANT bits in PerColumnMethodStatus.
	int max_column = PerColumnMethodStatus.GetSize ();
	for (int col = 0; col < max_column; col++) {
	    ResetColumnMethodStatus (col, EVM_INVARIANT);
	}
    }
    if ((status & EVM_PCHECK_PASSING) != 0) {
	// Resetting of EVM_PCHECK_PASSING in MethodStatus should also
	// reset corresponding EVM_PCHECK_PASSING bits in PerColumnMethodStatus.
	int max_column = PerColumnMethodStatus.GetSize ();
	for (int col = 0; col < max_column; col++) {
	    ResetColumnMethodStatus (col, EVM_PCHECK_PASSING);
	}
    }
}

void MethodStatusType::
ResetColumnMethodStatus (int col, unsigned32 status)
{
    if ((col >= 0) && (col < PerColumnMethodStatus.GetSize ())) {
	PerColumnMethodStatus[col] &= ~status;
	// Need special handling for EVM_DURING_PCHECK
	// Anyone resetting those bits, corresponding bits in MethodStatus should also get reset.
	if ((status & EVM_DURING_PCHECK) != 0) {
	    ResetMethodStatus (EVM_DURING_PCHECK);
	}
    }
}

unsigned32 MethodStatusType::
GetMethodStatus () const
{
    if (IsCalMethod ()) {
	// For calibration mid's MethodStatus implies VARIANCE_CHECKED, INVARIANT and PCHECK_PASSING
	return (MethodStatus | EVM_VARIANCE_CHECKED | EVM_INVARIANT | EVM_PCHECK_PASSING);
    }
    else {
	return (MethodStatus);
    }
}



boolean MethodStatusType::
IsCalMethod () const
{
    return ((MethodStatus & EVM_CALIBRATION_MID) != 0);
}

void MethodStatusType::
SetCalMethod ()
{
    SetInvariant (TRUE);	// No needed any more, as setting EVM_CALIBRATION_MID would imply invariant by default.
    SetMethodStatus (EVM_CALIBRATION_MID);
}

/* ********************************************************************** */

#if defined(PHASE_EXEC_LIB) 
evm_BaseTestMethod::
evm_BaseTestMethod ()
  : evm_BaseTMMethod (EV_TEST_METHOD, 1),
    MethodStatusObj (),
    LoadedSites(),
    InitSites()
{
};				       /* evm_BaseTestMethod */

evm_BaseTestMethod::~evm_BaseTestMethod( void )
{}

/* The following virtual functions are defaults. Each is used 
   only if the TestMethod programmer doesn't supply it. */

evm_ReturnValue
evm_BaseTestMethod::
ExecuteWrapper ()
{
    TR_DEBUG1 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::ExecuteWrapper() this=%08x", this);
    return 0;
};				       /* ExecuteWrapper() */

evm_ReturnValue
evm_BaseTestMethod::
ExecutePhaseWrapper (int phase)
{
    TR_DEBUG1 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::ExecutePhaseWrapper() this=%08x", this);

    // diana, 10/2006 - update this so that it calls the ExecuteWrapper if the phase
    // number is 0. This is so that tests utilizing methods with no phases can be
    // used in a concurrent test -- we don't want to have to put that logic in the
    // concurrent test execute model -- that way it can call the ExecutePhaseWrapper all
    // the time.
    if (phase == 0)
      return ExecuteWrapper();
    
    return 0;
};				       /* ExecuteWrapper() */

void
evm_BaseTestMethod::
StartUp ()
{
    TR_DEBUG1 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::StartUp() this=%08x", this);
};				       /* StartUp() */

boolean
evm_BaseTestMethod::
ParamCheck ()
{
    TR_DEBUG1 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::ParamCheck() this=%08x", this);
    return TRUE;
};				       /* ParamCheck() */

void evm_BaseTestMethod::
SetInvariant (boolean invariant)
{
    MethodStatusObj.SetInvariant (invariant);
}

void evm_BaseTestMethod::
ClearInvariant()
{
    MethodStatusObj.ClearInvariant ();
}

void evm_BaseTestMethod::
SetCalMethod()
{
    MethodStatusObj.SetCalMethod ();
}

evm_ReturnValue
evm_BaseTestMethod::
RTParamCheck(boolean &res)
{
//    res = ParamCheck();
    res = TRUE;
    return 0;
}

void
evm_BaseTestMethod::
Reset ()
{
    TR_DEBUG1 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::Reset() this=%08x", this);
};				       /* Reset() */

void
evm_BaseTestMethod::
Release ()
{
    TR_DEBUG1 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::Release() this=%08x", this);
};				       /* Release() */

void
evm_BaseTestMethod::
Help ()
{
    TR_DEBUG1 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::Help() this=%08x", this);
};				       /* Help() */

void
evm_BaseTestMethod::
MakeReady (EVt_MethodStages FOR_DEBUG( stage ) )
{
    TR_DEBUG2 (MID_TM, BIT_0, 0, "Executing evm_BaseTestMethod::MakeReady(%d) this=%08x", stage, this);
};				       /* MakeReady() */

void evm_BaseTestMethod::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_BaseTestMethod::DebugDump. this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
	evm_BaseTMMethod::DebugDump (fout, indent + 1);
    fprintf (fout, "%sExit evm_BaseTestMethod::DebugDump\n", EV_NS(BaseSymbol::Indent (indent)));
};				       /* DebugDump() */


// These new functions process args for a single column to facilitate the 
// new action arg introduced by LTXun09062.
// These base class default versions are so test methods with no action
// args don't have to define them. If we are here, then there are no action
// args because test methods with action args will override this function.
// And if there are no action args then we don't want to do anything.
void evm_BaseTestMethod::LoadColumn(Shmptr1dArray &/*args*/, int /*column*/)
{
}
void evm_BaseTestMethod::UnLoadColumn(Shmptr1dArray &/*args*/, int /*column*/)
{
}

boolean evm_BaseTestMethod::LoadByColumn()
{
  // return false by default - if method is loading args by column,
  // e.g. if it has action args, then method tool code gen will override this
  return FALSE;
}

#endif
/**************************************************************************************
					evm_TMMidData
 **************************************************************************************/

#if defined(PHASE_EXEC_LIB) 
evm_TMMidData::
evm_TMMidData (const char *name,
	       int rev,
	       const char *file,
	       const char *date,
	       const char *descr,
	       const ExprFundementalType fund_type,
	       const char *type,
	       EV_Enum * elist,
	       int elist_size,
	       EV_MidParam * plist,
	       int plist_size,
	       const char *icon_file,
	       const EVM_FocusCal cal,
	       const char **column_titles,
	       int num_columns,
	       evm_BaseTestMethod::TMFunction function,
	       const char *filter,
	       method_siteType ms_type,	       
	       const char *build_info,
               TM_Condition the_tm_condition,
               bool hasColumnSupport,
               int numPhases) :

  evm_TMBaseMidData (EV_TEST_METHOD, rev, name, file, date, descr, fund_type,
  type, elist, elist_size, plist, plist_size, icon_file, cal, filter, ms_type,
                     build_info, the_tm_condition, numPhases ),
ColTitle (column_titles), 
NumColumns (num_columns),
FunctionFlags (function),
ColumnSupport (hasColumnSupport)
{
};				       /* evm_TMMidData() */


boolean evm_TMMidData::
InstallIntoSharedMemory ()
{
    TR_DEBUG2 (MID_TM, BIT_6, 0, "Executing evm_TMMidData::InstallIntoSharedMemory() this=%08x (%s)", this, GetName ());
    BaseSymbol *symbol_ptr = TR_FindSymbol (GetName ());
    TR_DEBUG2 (MID_TM, BIT_7, 0, "In evm_TMMidData::InstallIntoSharedMemory(%s) : TR_FindSymbol=%08x", GetName (), symbol_ptr);

    if (symbol_ptr == NULL) {
	EVO_TMMid *evo_mid_ptr = new(BASE_SHMINFO) EVO_TMMid (*this);
	symbol_ptr = TR_FindSymbol (GetName ());
	if (symbol_ptr == NULL) {
	    EV_WARNING1 (0, "Installation of EVO_TMMid into symbol table failed. Mid's name=%s", GetName ());
	    return FALSE;
	}
    }

    if( symbol_ptr->GetType() != EV_MID_TEST_METHOD )
    {
       EV_WARNING3( 0, "%s is in symbol table, but its type is wrong for "
                    "EVO_TMMid! (type=%d; %s)", GetName(),
                    symbol_ptr->GetType(),
                    EV_NS( ev_GetTypeStr( symbol_ptr->GetType())));
       return FALSE;
    }
    EVO_TMMid *mid_ptr = (EVO_TMMid *) symbol_ptr;

    mid_ptr -> SetMidPtr (this);
    mid_ptr -> SetUserRevision (GetUserRevision());
    mid_ptr->Set_TM_Condition( get_tm_condition() );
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

    if (TR_DEBUG1 (MID_TM, BIT_8, 0, "In evm_TMMidData::InstallIntoSharedMemory(%s) - DebugDumps:", GetName ())) {
	DebugDump (stderr, 2);
	mid_ptr -> DebugDump (stderr, 2, NULL);
    }
    boolean same_date = boolean( strcmp( CompileDate (),
                                         mid_ptr->GetMethodDate()) == 0 );
    if( !same_date ) {			/* This means that the interface to the mid has probably changed */
					/* Now walk all of the ancestors that are tests, and update their
					argument lists so that they match the current mid */
	int num = mid_ptr->NumAncestors();
	BaseStatusObj **ancestor = new BaseStatusObj *[num];
	same_date = TRUE;
	int ii = 0;
	for (ii = 0; ii < num; ii++) {		/* This needs to be in reverse order because the operation 'ResyncToMid'
							on the test object changes the backarc list by deleting it, and then
							reinstalling it */
		ancestor[ii] = mid_ptr->GetAncestor(ii);
		BaseStatusObj *status_ptr = ancestor[ii];
		if (status_ptr && EVT_OBJ_IS_ETEST(status_ptr))
			((EVO_ETest *)status_ptr)->NeedsResync(mid_ptr);
	}

	mid_ptr->Rename(mid_ptr->MakeNewName("EVMIDNAME"));  /* change the name of the old mid to a temp name  */
	EVO_TMMid *new_mid_ptr;
	new_mid_ptr = new(BASE_SHMINFO) EVO_TMMid (*this);		/* Now make a new one that matches this one */
	EV_ASSERT0(new_mid_ptr != NULL, "Couldn't recreate mid in shared memory for resync");
	boolean report_errors = TRUE;
	for (ii = 0; ii < num; ii++) {
		BaseStatusObj *status_ptr = ancestor[ii];
		if ((status_ptr != NULL) && (EVT_OBJ_IS_TEST(status_ptr))) {
			EVO_Test *test_ptr = (EVO_Test *)status_ptr;
							/* First save away all of the arguments with their name, and value, and the
							result. Then call PutMid() on the test, then find all of the (old) arguments
							by name on the test and re-install the values */
			(void)test_ptr->ResyncToMid(new_mid_ptr, report_errors);
		}
	}
	mid_ptr -> Destruct();					/* delete the old mid from shared memory */

	delete [] ancestor;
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
           for( int jj = 0; jj < num_modules_1; jj++ )
           {
              const char* module_name = ModuleName( jj );
              if( module_name ) new_mid_ptr->add_module_name( module_name );
           }
           new_mid_ptr->set_checksum( CheckSum() );
        }
#endif // UNUSED_CADENCE
    }
    return same_date;
};				       /* InstallIntoSharedMemory() */


boolean evm_TMMidData::
VerifySharedMemory ()
{
    EVO_TMMid *mid_ptr = (EVO_TMMid *) TR_FindSymbol (GetName (), EV_MID_TEST_METHOD);
    EV_ASSERT2 (mid_ptr != NULL, "evm_TMMidData::VerifySharedMemory(): TR_FindSymbol(%s,%s) failed!", GetName (), ev_GetTypeStr (EV_MID_TEST_METHOD));

    return TRUE;		       /* HELP */

};				       /* VerifySharedMemory() */

void evm_TMMidData::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_TMMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
	evm_TMBaseMidData::DebugDump (fout, indent + 1);

	fprintf (fout, "%sThere are %d titles:\n", EV_NS(BaseSymbol::Indent (indent + 1)), NumColumns);
	int ii = 0;
	for (ii = 0; ii < NumColumns; ii++)
	    fprintf (fout, "%sColumnTitle[%3d]=%s\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, EV_NS(ColTitle[ii]));

	int num_flags = NumOfFlagsSet ();
	fprintf (fout, "%sFunctionFlags=%08x,\tNumOfFlagsSet=%d:\n", 
		 EV_NS(BaseSymbol::Indent (indent + 1)), GetFunctionFlags (), NumOfFlagsSet ());

	for (ii = 0; ii < num_flags; ii++)
	    fprintf (fout, "%sFunctionFlag #%d=%08x (%s)\n", 
		     EV_NS(BaseSymbol::Indent (indent + 2)), ii, GetFunctionFlag (ii),
		     EV_NS(evm_BaseTestMethod::Name (GetFunctionFlag (ii))));

    fprintf (fout, "%sExit evm_TMMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
};				       /* DebugDump() */

#endif
