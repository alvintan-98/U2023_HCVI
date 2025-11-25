/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: UFMid.cxx - Method Interface Desriptor code that
                implements the classes seen by Method programmers.

 ***************************************************************************/


#include <UFMid_internal.hxx>
#include <TestProg.hxx>

/*****************************************************************************************************
					evm_BaseUFMethod
 *****************************************************************************************************/


evm_BaseUFMethod::UFfunction_names_struct UFfunc_names[] = {

    {
	evm_BaseUFMethod::EXECUTE, "EXECUTE", "Execute",
	"virtual evm_ReturnValue ExecuteWrapper( void ) { return %s(Execute()); } \n"
	"%s%-23s Execute( void );",						/* first %s for value converter, second %s for indent, third %s for result type name */
	"%s %s::Execute( void )"						/* first %s for result type, second %s for class name */
    },
    {
	evm_BaseUFMethod::PROGRAM_LOAD, "PROGRAM_LOAD", "ProgramLoad",
	"static  void            ProgramLoad ( void );",
	"void %s::ProgramLoad( void )"
    },
    {
	evm_BaseUFMethod::PROGRAM_UNLOAD, "PROGRAM_UNLOAD", "ProgramUnLoad",
	"static  void            ProgramUnLoad ( void );",
	"void %s::ProgramUnLoad( void )"
    },
    {
	evm_BaseUFMethod::PROCESS_START, "PROCESS_START", "ProcessStart",
	"static  void            ProcessStart ( void );",
	"void %s::ProcessStart( void )"
    },
    {
	evm_BaseUFMethod::PROCESS_END, "PROCESS_END", "ProcessEnd",
	"static  void            ProcessEnd ( void );",
	"void %s::ProcessEnd( void )"
    },
    {
	evm_BaseUFMethod::RESET_RECOVER, "RESET_RECOVER", "ResetRecover",
	"static  void            ResetRecover( void );",
	"void %s::ResetRecover( void )"
    },
    {
	evm_BaseUFMethod::UFFunction (0), "", ""
    }
};

// this call is moved to $ms/rtm/globals.cxx, so it can get initialized from a dynamic library 10-27-94 VG
// evm_BaseUFMethod::UFfunction_names_struct *evm_BaseUFMethod::function_names = &UFfunc_names[0];
    
const char *evm_BaseUFMethod::
Name (UFFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].name;
    return "";
};				       /* Name() */

const char *evm_BaseUFMethod::
FunctionName (UFFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return function_names[ii].function_name;
    return "";
};				       /* FunctionName() */

const char *evm_BaseUFMethod::
PrototypeName (UFFunction func, const char* indent, const char* result_type,
               const char* conv_func)
{
	if (indent == NULL) indent = "";
	if (result_type == NULL) result_type = "";

	for (int ii = 0; function_names[ii].function; ii++)
		if (function_names[ii].function == func)
			{
			char buffer[200];
                        const char *cfunc = "";
                        if (function_names[ii].function == evm_BaseUFMethod::EXECUTE
                            && strcmp(conv_func, "NULL") != 0)
                          cfunc = conv_func;
			sprintf (buffer, function_names[ii].prototype_name, cfunc,
                                 indent, result_type); /* create the wrapper for execute */
			return EV_Buffer::Submit(buffer);
			}
    return "";
};				       /* PrototypeName() */

const char *evm_BaseUFMethod::
FunctionDefinition (UFFunction func, const char* class_name, const char* result_type)
{
	for (int ii = 0; function_names[ii].function; ii++)
		if (function_names[ii].function == func)
			{
			char buffer[200];
			if (function_names[ii].function == evm_BaseUFMethod::EXECUTE)
				sprintf (buffer, function_names[ii].func_definition, result_type, class_name);/* create the definition for execute */ 
			else
				sprintf (buffer, function_names[ii].func_definition, class_name);/* create the definition for other funcs */ 
			return EV_Buffer::Submit(buffer);
			}
    return "";
}


int evm_BaseUFMethod::
NumOfFlags ()
{
    int ii = 0;
    for (ii = 0; strcmp(function_names[ii].function_name,""); ii++);
    return ii;
};				       /* NumOfFlags() */

int evm_BaseUFMethod::
NumOfFlagsSet (UFFunction func)
{
    int count = 0;
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function & func)
	    count++;
    return count;
};				       /* NumOfFlagsSet() */


int evm_BaseUFMethod::
Which (UFFunction func)
{
    for (int ii = 0; function_names[ii].function; ii++)
	if (function_names[ii].function == func)
	    return ii;
    return -1;
};				       /* Which() */


boolean evm_BaseUFMethod::
IsFlagSet (UFFunction func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	return boolean (function_names[which].function & func);
    return FALSE;
};				       /* IsFlagSet() */

void evm_BaseUFMethod::
SetFlag (UFFunction & func, int which)
{
    if ((which >= 0) && (which < NumOfFlags ()))
	func = (UFFunction)(func | function_names[which].function);
};				       /* SetFlag() */






#if PHASE_EXEC_LIB 
evm_BaseUFMethod::
evm_BaseUFMethod ():
  evm_BaseMethod (EV_USER_FUNCTION, 1), ReturnValue ()
{
};				       /* evm_BaseUFMethod() */

evm_BaseUFMethod::~evm_BaseUFMethod( void )
{}

evm_ReturnValue evm_BaseUFMethod::
ExecuteWrapper (void)
{
    TR_DEBUG1 (MID_UF, BIT_0, 0, "Executing evm_BaseUFMethod::ExecuteWrapper() this=%08x", this);
    return 0;
};

void evm_BaseUFMethod::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_BaseUFMethod::DebugDump. this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    evm_BaseMethod::DebugDump (fout, indent + 1);
    fprintf (fout, "%sReturnValue=%s \n", EV_NS(BaseSymbol::Indent (indent + 1)), EV_NS(ReturnValue.GetResult ()));
    fprintf (fout, "%sExit evm_BaseUFMethod::DebugDump\n", EV_NS(BaseSymbol::Indent (indent)));
};				       /* DebugDump() */

#endif

/*****************************************************************************************************
					evm_UFMidData
 *****************************************************************************************************/

#if PHASE_EXEC_LIB 
evm_UFMidData::
evm_UFMidData (const char *name,
	       int rev,
	       const char *file,
	       const char *date,
	       const char *descr,
	       ExprFundementalType fund_type,
	       const char *type_unit,
	       EV_Enum * elist,
	       int elist_size,
	       EV_MidParam * plist,
	       int plist_size,
	       evm_BaseUFMethod::UFFunction function,
	       const char *filter,
	       method_siteType ms_type,	       
	       const char *build_info):

evm_BaseMidData (EV_USER_FUNCTION, 1, name, rev, file, date, descr, fund_type,
		 type_unit, elist, elist_size, plist, plist_size, filter,
		 ms_type, build_info),
FunctionFlags (function)
{
};				       /* evm_UFMidData() */



boolean evm_UFMidData::
InstallIntoSharedMemory ()
{
    TR_DEBUG2 (MID_UF, BIT_6, 0, "Executing evm_UFMidData::InstallIntoSharedMemory() this=%08x (%s)", this, GetName ());

    BaseSymbol *symbol_ptr = TR_FindSymbol (GetName ());
    TR_DEBUG2 (MID_UF, BIT_7, 0, "In evm_UFMidData::InstallIntoSharedMemory(%s) : TR_FindSymbol=%08x", GetName (), symbol_ptr);

    if (symbol_ptr == NULL) {
	EVO_UFMid *evo_mid_ptr = new(BASE_SHMINFO) EVO_UFMid (*this);
	symbol_ptr = TR_FindSymbol (GetName ());
	if (symbol_ptr == NULL) {
	    EV_WARNING1 (0, "Installation of EVO_UFMid into symbol table failed. Mid's name=%s", GetName ());
	    return FALSE;
	}
    }

    if (symbol_ptr -> GetType () != EV_MID_USER_FUNC) {
       EV_WARNING3( 0, "%s is in symbol table, but its type is wrong for "
                    "EVO_TMMid! (type=%d; %s)", GetName(),
                    symbol_ptr->GetType(),
                    EV_NS( ev_GetTypeStr( symbol_ptr->GetType())));
       return FALSE;
    }			       /* if GetType() */

    EVO_UFMid *mid_ptr = (EVO_UFMid *) symbol_ptr;

    boolean same_date = boolean (strcmp (CompileDate (), mid_ptr -> GetMethodDate ()) == 0);
    const char* dll_path = mid_ptr->get_dll_path();
    if( !same_date || ( dll_path && ( dll_path[0] != 0 )))
    {
       EVO_UFMid* old_evo_mid = mid_ptr;
       old_evo_mid->Rename(old_evo_mid->MakeNewName("EVMIDNAME" ));

       EVO_UFMid* evo_mid_ptr = new(BASE_SHMINFO) EVO_UFMid( *this );
       symbol_ptr = TR_FindSymbol( GetName () );
       if( symbol_ptr == NULL )
       {
          EV_WARNING1 (0, "Installation of EVO_UFMid into symbol table failed. Mid's name=%s", GetName ());
          return FALSE;
       }

       if( symbol_ptr->GetType() != EV_MID_USER_FUNC )
       {
          EV_WARNING3( 0, "%s is in symbol table, but its type is wrong for "
                       "EVO_TMMid! (type=%d; %s)", GetName(),
                       symbol_ptr->GetType(),
                       EV_NS( ev_GetTypeStr( symbol_ptr->GetType())));
          return FALSE;
       }			       /* if GetType() */

       mid_ptr = ( EVO_UFMid* )symbol_ptr;
       old_evo_mid->unlinked_client_expression( mid_ptr );
       old_evo_mid->Destruct();
       old_evo_mid = NULL;
    }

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
    
    if (TR_DEBUG1 (MID_UF, BIT_8, 0, "In evm_UFMidData::InstallIntoSharedMemory(%s) - DebugDumps:", GetName ())) {
	DebugDump (stderr, 2);
	mid_ptr -> DebugDump (stderr, 2, NULL);
    }

    return TRUE;
};				       /* InstallIntoSharedMemory() */



boolean evm_UFMidData::
VerifySharedMemory ()
{
    EVO_UFMid *mid_ptr = (EVO_UFMid *) TR_FindSymbol (GetName (), EV_MID_USER_FUNC);
    EV_ASSERT2 (mid_ptr != NULL, "evm_UFMidData::VerifySharedMemory(): TR_FindSymbol(%s,%s) failed!", GetName (), ev_GetTypeStr (EV_MID_USER_FUNC));
    return TRUE;		       /* HELP */

};				       /* VerifySharedMemory() */

void evm_UFMidData::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_UFMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    evm_BaseMidData::DebugDump (fout, indent + 1);
    fprintf (fout, "%sFunctionFlags=%08x,\tNumOfFlagsSet=%d:\n", EV_NS(BaseSymbol::Indent (indent + 1)), GetFunctionFlags (), NumOfFlagsSet ());
    int num_flags = evm_BaseUFMethod::NumOfFlags ();
    for (int ii = 0; ii < num_flags; ii++)
        fprintf (fout, "%sFunctionFlag #%d=%08x (%s)\n",  EV_NS(BaseSymbol::Indent (indent + 2)), ii, GetFunctionFlag (ii),
    EV_NS(evm_BaseUFMethod::Name (GetFunctionFlag (ii))));
    fprintf (fout, "%sExit evm_UFMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
};				       /* DebugDump() */

#endif
