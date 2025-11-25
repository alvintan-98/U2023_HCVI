/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	File: Mid_internal.cxx - Method Interface Desriptor code that
		implements the shared memory class (classes that are
		hidden from Test Method programmers).

 ***************************************************************************/
// History:
//    06-22-98  RST  Modify the EVO_SharedMidParam::DebugDump to print the
//                   FundementalTypeString instead of the number, as well as
//                   change %d to %s for the objectType.
//    07-06-98  JT   Add pin and pin list to SyncToProcId()
//    07-15-98  JT   Change enVision type of float and integer array of Cadence
//                   Routine from V[s] to ANY_REAL[INTEGER] and INTEGER[INTEGER]
//                   respectively.
//    07-23-98  JT   Change enVision type of Cadence float array from
//                   ANY_REAL[INTEGER] to ANY_REAL[ANY_REAL]
//    12-08-98  JT   Make sure that when status of Cadence argument changed, we
//                   create new mid param and also for all excess param that
//                   used to be in midparam pointer has the name of "" so noname
//                   will be shown in test tool or microflow
//    12-10-98  JT   Delete all excess param from FormalArgs (i.e.found why it
//                   crashes Ev_exec earlier)
//    12-18-98  RT   Modify SyncToProcId not to do the Resync stuff.
//    12/21/00  JT   Add support to double array -- LTXun12559
//    07/23/02  JT   Add "array of" -- CTM project
//    08/02/02  JT   Add support for EXPR_RATIO, EXPR_EXP_RATIO, EXPR_FS_RATIO,
//                   EXPR_DB, and EXPR_DB_UNKNOWN_REFERENCE for Limit Test.
//                   Also convert "percentage" in Cadence to "%" in enVision.
//    01/27/03  JT   Change "percentage" to "pct" which is "%" in enVision.

#include <TestProg.hxx>
#include <mtplib/mtp_proc_info.hxx>

const char* EVO_BaseMid::LTX_DIAGS = "LTXdiags";
/*****************************************************************************************************
				EVO_SharedMidParam
 *****************************************************************************************************/


EVO_SharedMidParam::
EVO_SharedMidParam (unsigned32 status)
  : BaseSharedObject (),
    Name (),
    Descript (),
    Type(),
    Default (),
    StatusFlags(status),
    ObjType(EV_NOTHING),
    MinIndex(0),
    Length(0),
    my_basic_type(),
    my_test_type()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
}

EVO_SharedMidParam::
~EVO_SharedMidParam ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    if (!Name.IsNull())
	Name.free ();
    if (!Descript.IsNull())
	Descript.free ();
    if (!Default.IsNull())
	Default.free ();
    if (!Condition.IsNull())
	Condition.free ();
    if( !my_basic_type.IsNull())
       my_basic_type.free();
}

const char *EVO_SharedMidParam::
PrintStatus ()
{
    char buf[1000];
    buf[0] = '\0';

    strcat (buf, "[");
    if (IsStatusSet (EVM_IS_REQUIRED))
	strcat (buf, " Required");
    if (IsStatusSet (EVM_IS_EXPR))
	strcat (buf, " Expr");
    if (IsStatusSet (EVM_IS_INPUT))
	strcat (buf, " Input");
    if (IsStatusSet (EVM_IS_ACTION))
	strcat (buf, " Action");
    if (IsStatusSet (EVM_IS_ARRAY))
	strcat (buf, " Array");
    if (IsStatusSet (EVM_NORM_SWITCH))
	strcat (buf, " NormSwitch");
    if (IsStatusSet (EVM_NORM))
	strcat (buf, " Norm");
    if (IsStatusSet (EVM_DEBUG_SWITCH))
	strcat (buf, " DebugSwitch");
    if (IsStatusSet (EVM_DEBUG))
	strcat (buf, " Debug");
    if (IsStatusSet (EVM_CHAR_SWITCH))
	strcat (buf, " CharSwitch");
    if (IsStatusSet (EVM_CHAR))
	strcat (buf, " Char");
    if( IsStatusSet( EVM_HIDDEN ))
       strcat( buf, " Hidden" );
    if (IsStatusSet (EVM_USR_DEF0_SWITCH))
	strcat (buf, " Def0Switch");
    if (IsStatusSet (EVM_USR_DEF0))
	strcat (buf, " Def0");
    if (IsStatusSet (EVM_USR_DEF1_SWITCH))
	strcat (buf, " Def1Switch");
    if (IsStatusSet (EVM_USR_DEF1))
	strcat (buf, " Def1");
    if (IsStatusSet (EVM_USR_DEF2_SWITCH))
	strcat (buf, " Def2Switch");
    if (IsStatusSet (EVM_USR_DEF2))
	strcat (buf, " Def2");
    if (IsStatusSet (EVM_USR_DEF3_SWITCH))
	strcat (buf, " Def3Switch");
    if (IsStatusSet (EVM_USR_DEF3))
	strcat (buf, " Def3");
    if (IsStatusSet (EVM_USR_DEF4_SWITCH))
	strcat (buf, " Def4Switch");
    if (IsStatusSet (EVM_USR_DEF4))
	strcat (buf, " Def4");
    if (IsStatusSet (EVM_USR_DEF5_SWITCH))
	strcat (buf, " Def5Switch");
    if (IsStatusSet (EVM_USR_DEF5))
	strcat (buf, " Def5");
    if (IsStatusSet (EVM_USR_DEF6_SWITCH))
	strcat (buf, " Def6Switch");
    if (IsStatusSet (EVM_USR_DEF6))
	strcat (buf, " Def6");
    if (IsStatusSet (EVM_USR_DEF7_SWITCH))
	strcat (buf, " Def7Switch");
    if (IsStatusSet (EVM_USR_DEF7))
	strcat (buf, " Def7");
    if( IsStatusSet( EVM_IS_STRUCT ))
       strcat( buf, " Struct" );
    strcat (buf, " ]");

return EV_Buffer::Submit (buf);
}

void EVO_SharedMidParam::
PutName (const char *name)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    Name.SetString (name, BASE_SHARED_SHMINFO);
}

const char *EVO_SharedMidParam::
GetName ()
{
    return Name.GetString();
}

void EVO_SharedMidParam::
PutDescript (const char *descript)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    Descript.strcpy (descript, BASE_SHARED_SHMINFO);
}

void EVO_SharedMidParam::
PutExprType (const ExprType& type)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    EV_ASSERT3(( IsStatusSet( EVM_IS_EXPR ) || IsStatusSet( EVM_HIDDEN ) ||
                 IsStatusSet( EVM_IS_STRUCT )),
               "\nEVO_SharedMidParam::PutExprType( %s )\n\n   The status of "
               "the MidParam, %s, is %s.  Need to be 'Expr', 'Hidden' or "
               "'Struct'. )", EV_NS( FundementalTypeName( type.GetType() )),
               EV_NS( Name.Id() ), EV_NS( PrintStatus() ));
    Type = type;
}

void EVO_SharedMidParam::PutExprTestType( const ExprType& type )
{
   tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

   EV_ASSERT3( IsStatusSet( EVM_IS_STRUCT ),
               "\nEVO_SharedMidParam::PutExprTestType( %s )\n\n   The status of "
              "the MidParam, %s, is %s.  Need to be 'Struct'. )",
              EV_NS( FundementalTypeName( type.GetType() )), EV_NS( Name.Id() ),
              EV_NS( PrintStatus() ));
   my_test_type = type;
} // void EVO_SharedMidParam::PutExprTestType( const ExprType& type ) */

const ExprType& EVO_SharedMidParam::
GetExprType ()
{
   EV_ASSERT2(( IsStatusSet( EVM_IS_EXPR ) || IsStatusSet( EVM_HIDDEN ) ||
                IsStatusSet( EVM_IS_STRUCT )),
              "\nEVO_SharedMidParam::GetExprType( void )\n\n   The status of "
              "the MidParam, %s, is %s.  Need to be 'Expr', 'Hidden' or "
              "'Struct'.", EV_NS( Name.Id() ), EV_NS( PrintStatus() ));
    return Type;
}

const ExprType& EVO_SharedMidParam::
GetExprTestType ()
{
   EV_ASSERT2( IsStatusSet( EVM_IS_STRUCT ),
               "\nEVO_SharedMidParam::GetExprTestType( void )\n\n   The status "
               "of the MidParam, %s, is %s.  Need to be 'Struct'.",
               EV_NS( Name.Id() ), EV_NS( PrintStatus() ));
   return my_test_type;
}

void EVO_SharedMidParam::
PutUnit (const char *unit)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    EV_ASSERT3(( IsStatusSet( EVM_IS_EXPR ) || IsStatusSet( EVM_HIDDEN ) ||
                 IsStatusSet( EVM_IS_STRUCT )),
               "\nEVO_SharedMidParam::PutUnit( %s )\n\n   The status of the "
               "MidParam, %s, is %s.  Need to be 'Expr', 'Hidden' or 'Struct'.",
               EV_NS( unit ), EV_NS( Name.Id() ), EV_NS( PrintStatus() ));

    if ((unit == NULL) || (*unit == '\0'))
        return;
    ExprFundementalType type = Type.GetType();

    if( type == EXPR_PARAMETRIC_TEST )
    {
       ExprFundementalType test_type = my_test_type.GetType();
       if( FundementalTypeHasUnits( test_type ))
          my_test_type.SetType( unit );
    }
    else if (FundementalTypeHasUnits(type))
       Type.SetType(unit);
    else if( type == EXPR_BASIC_CPLUSPLUS )
       my_basic_type.strcpy( unit, BASE_SHARED_SHMINFO );
}

const char *EVO_SharedMidParam::
GetUnit ()
{
   EV_ASSERT2(( IsStatusSet( EVM_IS_EXPR ) || IsStatusSet( EVM_HIDDEN ) ||
                IsStatusSet( EVM_IS_STRUCT )),
              "\nEVO_SharedMidParam::GetUnit( void )\n\n   The status of the "
              "MidParam, %s, is %s.  Need to be 'Expr', 'Hidden' or 'Struct'.",
              EV_NS( Name.Id() ), EV_NS( PrintStatus() ));
    ExprFundementalType type = Type.GetType(); 
    if( type == EXPR_PARAMETRIC_TEST )
    {
       ExprFundementalType test_type = my_test_type.GetType();
       if( FundementalTypeHasUnits( test_type ))
          return my_test_type.PrintAnyUnit();
       else return NULL;
    }
    else if (FundementalTypeHasUnits(type))
       return Type.PrintAnyUnit();
    else if( type == EXPR_BASIC_CPLUSPLUS )
        return ( my_basic_type.GetString() );
    else
        return NULL;
}

void EVO_SharedMidParam::
PutObjType (ev_type type)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    EV_ASSERT3(( !IsStatusSet( EVM_IS_EXPR ) && !IsStatusSet( EVM_IS_STRUCT )),
                "\nEVO_SharedMidParam::PutObjType( %s )\n\n   The status of the "
               "MidParam, %s, is %s.  Should not be 'Expr' or 'Struct'. )",
               EV_NS( ev_GetTypeStr( type )), EV_NS( Name.Id() ),
               EV_NS( PrintStatus() ));
    EV_ASSERT3(( Type == EXPR_NONE ), "\nEVO_SharedMidParam::PutObjType( %s )\n"
               "\n   The status of the MidParam, %s, is %s.  Has to be "
               "'EXPR_NONE'.", EV_NS( ev_GetTypeStr( type )), EV_NS( Name.Id() ),
               EV_NS( FundementalTypeName( Type.GetType() )));
    ObjType = type;
}

ev_type EVO_SharedMidParam::
GetObjType ()
{
   EV_ASSERT2(( !IsStatusSet( EVM_IS_EXPR ) && !IsStatusSet( EVM_IS_STRUCT )),
               "\nEVO_SharedMidParam::GetObjType( void )\n\n   The status of "
               "the MidParam, %s, is %s.  Should not be 'Expr' or 'Struct'. )",
               EV_NS( Name.Id() ), EV_NS( PrintStatus() ));
    EV_ASSERT2(( Type == EXPR_NONE ), "\nEVO_SharedMidParam::GetObjType( void )"
               "\n\n   The status of the MidParam, %s, is %s.  Has to be "
               "'EXPR_NONE'.", EV_NS( Name.Id() ),
               EV_NS( FundementalTypeName( Type.GetType() )));
    return ObjType;
}

void EVO_SharedMidParam::
PutDefault (const char *deflt)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    Default.strcpy (deflt, BASE_SHARED_SHMINFO);
}

const char *EVO_SharedMidParam::
GetDefault ()
{
    return Default.GetString();
}

void EVO_SharedMidParam::PutCondition( const char* condition )
{
   tr_check_shm_sem_c CheckShm( __FILE__, __LINE__ );
   Condition.strcpy( condition, BASE_SHARED_SHMINFO );
}
void EVO_SharedMidParam::
PutMin (int min)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    MinIndex = min;
}

void EVO_SharedMidParam::
PutLen (int length)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    tr_assert (length >= 0);
    Length = length;
}

int EVO_SharedMidParam::
GetLen ()
{
    return Length;
}

void EVO_SharedMidParam::
DebugDump (FILE * file, int indent)const
{
    EVO_SharedMidParam *non_const_this = (EVO_SharedMidParam*) this;

	fprintf (file, "%s%s:\n", EV_NS(non_const_this->Indent (indent)), EV_NS(Name.Id()));
	fprintf (file, "%sDescript = %s\n", EV_NS(non_const_this->Indent (indent + 1)), Descript.GetStringSafe());
	fprintf (file, "%sDefault = %s\n", EV_NS(non_const_this->Indent (indent + 1)), Default.GetStringSafe());
	fprintf (file, "%sType = %s\n", EV_NS(non_const_this->Indent (indent + 1)), EV_NS( Type.PrintType() ));
        if(non_const_this-> IsStatusSet( EVM_HIDDEN ))
        if( IsStatusSet( EVM_IS_STRUCT ))
           fprintf( file, "%sType of Test Value = %s\n",
                    EV_NS( Indent( indent + 1 )),
                    EV_NS( my_test_type.PrintType() ));
           fprintf( file, "%sHidden Data Type = %s\n",
                    EV_NS( non_const_this->Indent( indent + 1 )), my_basic_type.GetStringSafe());
	fprintf (file, "%sStatus = %s\n", EV_NS(non_const_this->Indent (indent + 1)), EV_NS(non_const_this->PrintStatus ()));
	fprintf (file, "%sObjectType = %s\n", EV_NS(non_const_this->Indent (indent + 1)),
                 EV_NS( ev_GetTypeStr( ObjType )));
}

/*****************************************************************************************************
				EVO_BaseMid
 *****************************************************************************************************/

#if defined(PHASE_EXEC_LIB) 

#include <mtplib/mtp_client.hxx>

EVO_BaseMid::
EVO_BaseMid (evm_BaseMidData & mid, ev_type type)
  : ShmBaseMid( mid.GetName (), type),
    FormalArgs (BASE_SYMBOL_SHMINFO),
    ResultType (),
    MethodSiteType (mid.GetMethodSiteType()),
    SourceFile (mid.GetFile (), BASE_SYMBOL_SHMINFO),
    MidDate (mid.GetDate (), BASE_SYMBOL_SHMINFO),
    MethodDate (mid.CompileDate (), BASE_SYMBOL_SHMINFO),
    my_tm_condition( mid.get_tm_condition() ),
    UserRevision (0 /* Set this only in the
	          InstallIntoSharedMemory() call */ ),
//     my_dll_path(),
//     my_link_status( 0 ),
    my_modules(BASE_SYMBOL_SHMINFO),
    my_checksum( 0 ),
    my_arg_status( 0 ),
    my_mid_status( 0 ),
    Phases(mid.NumPhases())
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG3 (MID_BASE, BIT_2, 0, "In EVO_BaseMid::EVO_BaseMid(%s) this=%08x %s", GetFullName (), this, to_cmd_line ());

    MidPtr = &mid;

    tr_assert (MidPtr != NULL);

    PutComment ( mid.GetDescript ());

    if ( mid.GetFlavorFilter() )
	PutFlavorFilter( mid.GetFlavorFilter() );

    int ii = 0;
    for (ii = 0; ii < mid.GetNumOfEnums (); ii++) {
	EV_Enum *enum_list = mid.GetEnumList ();
	int index = ev_EnumTypeLookup (enum_list[ii].Name);
	if (index < 0) {
	    index = ev_EnumCreateType (enum_list[ii].Name, enum_list[ii].num_of_pairs, (ev_ExprEnumType)UserDefined);
	    for (int jj = 0; jj < enum_list[ii].num_of_pairs; jj++) {
		ev_EnumAddElement (index, enum_list[ii].Pair[jj].Name, enum_list[ii].Pair[jj].Value);
	    }
	}
    }

    EV_MidParam *param = mid.GetParamList ();
    for (ii = 0; ii < mid.GetNumOfParams (); ii++) {
        my_arg_status |= param[ii].StatusFlags;
	EVO_SharedMidParam *pp = new(BASE_SYMBOL_SHMINFO) EVO_SharedMidParam (param[ii].StatusFlags);
	pp -> PutName (param[ii].Name);
	pp -> PutDescript (param[ii].Descript);
	pp -> PutDefault (param[ii].Default);
	pp -> PutCondition (param[ii].Condition);
	if (pp -> IsStatusSet (EVM_IS_EXPR)) {
	    pp -> PutExprType (param[ii].Type);
	    pp -> PutUnit (param[ii].Unit);
	}
        else if( pp->IsStatusSet( EVM_IS_STRUCT ))
        {
           pp->PutExprType( param[ii].Type );
           pp->PutExprTestType( param[ii].TestType );
           pp->PutUnit( param[ii].Unit );
        }
        else if( pp->IsStatusSet( EVM_HIDDEN ))
        {
           pp->PutExprType( param[ii].Type );
           pp->PutUnit( param[ii].Unit );
        }
	else {
	    pp -> PutObjType (param[ii].ObjType);
	}

	if (pp -> IsStatusSet (EVM_IS_ARRAY)) {
	    pp -> PutMin (param[ii].MinIndex);
	    pp -> PutLen (param[ii].Length > 0 ? param[ii].Length : 1);
	}

	tr_assert (FormalArgs[ii].IsNull());
	FormalArgs[ii] = *pp;
    }

    ExprFundementalType mid_type = mid.GetResultType();
    if (FundementalTypeHasUnits(mid_type, ExcludeExprAnyReal))
    {
        ResultType.SetType(mid.GetResultUnit());
    }
    else
    {
        ResultType.SetType(mid_type);
    }

    if (TR_DEBUG1 (MID_BASE, BIT_2, 0,
                   "End of EVO_BaseMid::EVO_BaseMid(%s):",
                   GetFullName ()))
    {
	DebugDump__vtl (stderr, 2);
    }
}

EVO_BaseMid::
EVO_BaseMid (const char* mid_name, ev_type type)
  : ShmBaseMid (mid_name, type, "./"),
    // allow colons to be used in MTP procedure names.
    FormalArgs (BASE_SYMBOL_SHMINFO),
    ResultType (),
    MethodSiteType (MULTI_SITE_METHOD),
    SourceFile(0, BASE_SYMBOL_SHMINFO),
    MidDate (0, BASE_SYMBOL_SHMINFO),
    MethodDate (0, BASE_SYMBOL_SHMINFO),
    UserRevision (0),  // Set this only in the InstallIntoSharedMemory() call
    my_tm_condition( ARG_SWITCH ),
    MidPtr(NULL),
    my_modules(BASE_SYMBOL_SHMINFO),
    my_checksum( 0 ),
    my_arg_status( 0 ),
    my_mid_status( 0 ),
    Phases(0)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG3 (MID_BASE, BIT_2, 0,
               "In EVO_BaseMid::EVO_BaseMid(%s) this=%08x %s",
               GetFullName (),
               this,
               to_cmd_line ());


    STS sts;
    LTXService service = eEvTC_main;
    SOCK_IPC *server = mtp_get_socket(service, sts);
    if (!server || !sts.ok())
    {
        fprintf(stderr, "Error: can not connect to evtc main service - %s\n",
                sts.msg());
    }
    
    MTP_PROC_INFO* proc_info = NULL;
    
    if ((proc_info != NULL) && (sts.ok() == TRUE))
    {
        char *ptr, tmp_str[PATH_MAX];

        // do this only once when the method is created
        if (proc_info->getModuleId() <= 0)
        {
            sprintf (tmp_str, "Cadence routine '%s'", proc_info->getProcName());
            PutComment (tmp_str);

            PutIconName (CADENCE_PROC_ICON);
        }
        else
        {
            sprintf (tmp_str, "Cadence method '%s'", proc_info->getModuleName());
            PutComment (tmp_str);

            strcpy (tmp_str, proc_info->getModuleName());
            ptr = strrchr (tmp_str, '.');
            if (ptr) *ptr = '\0';
            strcat (tmp_str, ".pm");
            PutIconName (tmp_str);
        }
        set_dll_path (proc_info->getMethodPath());

    }
    if (TR_DEBUG1 (MID_BASE, BIT_2, 0,
                   "End of EVO_BaseMid::EVO_BaseMid(%s):",
                   GetFullName ()))
    {
	DebugDump__vtl (stderr, 2);
    }
}


evm_BaseMethod* EVO_BaseMid::
CreateMethodObject() const
{
    evm_BaseMethod* rval = NULL;
            tr_assert(MidPtr != NULL);
            rval = MidPtr->CreateMethodObject();
            if( rval )
            {
               MidPtr->add_method_address( rval );
               rval->SetEVMMidDataPtr( GetMidPtr() );
            }
    if (rval) rval->SetUserRevision (UserRevision);
    return rval;
}

#endif

EVO_BaseMid::
~EVO_BaseMid ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG3 (MID_BASE, BIT_4, 0, "In EVO_BaseMid::~EVO_BaseMid(%s) this=%08x %s", GetFullName (), this, to_cmd_line ());

    int size = FormalArgs.GetSize ();
    for (int ii = 0; ii < size; ii++) {
	EVO_SharedMidParam *mp = FormalArgs[ii].dref ();
	if (mp)
	    delete mp;
	FormalArgs[ii].SetNull(); 
    }
    SourceFile.free();
    MidDate.free();
    MethodDate.free();
//     my_dll_path.free();
}

int EVO_BaseMid::
GetNumOfArgs () const
{
    return FormalArgs.LargestDefined () + 1;
}

const char *EVO_BaseMid::
GetResultUnit () const
{
    return ResultType.PrintType ();
}

const char *EVO_BaseMid::
GetArgName (int ii) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> GetName ();
    else
	return NULL;
}

const char *EVO_BaseMid::
GetArgUnit (int ii) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> GetUnit ();
    else
	return NULL;
}

const char *EVO_BaseMid::
GetArgDefault (int ii) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> GetDefault ();
    else
	return NULL;
}

ExprFundementalType EVO_BaseMid::
GetResultType () const
{
    return ResultType.GetType ();
}

unsigned32 EVO_BaseMid::
GetStatus (int ii) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> GetStatus ();
    else
	return EVM_IS_NOTHING;
}

boolean EVO_BaseMid::
IsStatusSet (int ii, unsigned32 status) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> IsStatusSet (status);
    else
	return FALSE;
}

ExprType EVO_BaseMid::
GetArgType (int ii) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> GetExprType ();
    else
	return EXPR_NONE;
}

ExprType EVO_BaseMid::
GetArgTestType (int ii) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> GetExprTestType ();
    else
	return EXPR_NONE;
}

ev_type EVO_BaseMid::
GetObjType (int ii) const
{
    tr_assert (ii >= 0);
    EVO_SharedMidParam *smp = FormalArgs[ii].dref ();
    if (smp != NULL)
	return smp -> GetObjType ();
    else
	return EV_NOTHING;
}

int EVO_BaseMid::
GetArgLength (int which) const
{
    tr_assert (IsStatusSet (which, EVM_IS_ARRAY));

    EVO_SharedMidParam *smp = FormalArgs[which].dref ();
    if (smp != NULL)
	return smp -> GetLen ();
    else
	return -1;
}

const char *EVO_BaseMid::
GetSourceFile ()
const
{
    return SourceFile.dref ();
};				       /* GetSourceFile() */

const char *EVO_BaseMid::
GetMidDate ()
const
{
    return MidDate.dref ();
};				       /* GetMidDate() */

const char *EVO_BaseMid::
GetMethodDate ()
const
{
    return MethodDate.dref ();
};				       /* GetMethodDate() */

int EVO_BaseMid::
GetUserRevision ()
const
{
    return UserRevision;
};				       /* GetUserRevision() */

void EVO_BaseMid::
SetUserRevision (int new_value)
{
    UserRevision = new_value;
};				       /* SetUserRevision() */

void EVO_BaseMid::
DebugDump__vtl (FILE * file, unsigned int indent, const char*)
const
{
    fprintf (file, "%sMid %s:\n",  EV_NS(Indent (indent)), EV_NS(GetName ()));
    fprintf (file, "%sMidPtr = %0*tx\n", EV_NS(Indent (indent + 1)),  int(sizeof(uintptr_t)<<1), (uintptr_t)MidPtr);//32_to_64 portintg
    fprintf (file, "%sSourceFile=%s\n",  EV_NS(Indent (indent + 1)), EV_NS(GetSourceFile ()));
    fprintf (file, "%sMidDate=%s\n",  EV_NS(Indent (indent + 1)), EV_NS(GetMidDate ()));
    fprintf (file, "%sMethodDate=%s\n",  EV_NS(Indent (indent + 1)), EV_NS(GetMethodDate ()));
    fprintf (file, "%sUserRevision=%d\n", EV_NS(Indent (indent + 1)), GetUserRevision ());
    fprintf( file, "%sTM Condition=%s\n", EV_NS( Indent( indent + 1 )),
             ( Get_TM_Condition() == ARG_SWITCH ? "ARG_SWITCH" : "VISIBILITY" ));

    fprintf (file, "%sDLL path = %s\n", EV_NS(Indent (indent + 1)), get_dll_path());
    fprintf( file, "%sLink Status = %d;\n%s   NOTE: -1 if unlink, 1 if just "
             "link, and 0 implies that the method\n%s         in the virtual "
             "memory has already been created\n", EV_NS( Indent( indent + 1 )),
             linking_status(), EV_NS( Indent( indent + 1 )),
             EV_NS( Indent( indent + 1 )));
    fprintf( file, "%sExternal file ref. = %s\n", EV_NS( Indent( indent + 1 )),
             BooleanName( GetExtFileRef() ));

    fprintf (file, "%sResultType:\n", EV_NS(Indent (indent + 1)));
    ResultType.DebugDump (file, indent + 1);
    fprintf (file, "%sArguments:\n", EV_NS(Indent (indent + 1)));
    int size = FormalArgs.GetSize ();
    int ii = 0;
    for (ii = 0; ii < size; ii++)
       FormalArgs[ii] -> DebugDump (file, indent + 2);

    fprintf( file, "%sPhases = %d\n", EV_NS( Indent( indent + 1 )),
             Phases );
    fprintf( file, "%sCadence Modules Selected = ", EV_NS( Indent( indent + 1 )));
    size = get_total_modules();

    if( size <= 0 )
    {
       fprintf( file, "NONE\n" );
       return;
    }
    fprintf( file, "%s,\n", get_module_name( 0 ));
    for( ii = 1; ii < size; ii++ )
       fprintf( file, "%s                           %s,\n",
                EV_NS( Indent( indent + 1 )), get_module_name( ii ));
    fprintf( file, "%sChecksum = %d\n", EV_NS( Indent( indent + 1 )),
             my_checksum );
}
//------------------------------------------------------------------------------
/*const char* EVO_BaseMid::get_dll_path( void ) const
{
   const char* dll_path = my_dll_path.dref();
   return( dll_path ? dll_path : "" );
} // EVO_BaseMid::get_dll_path */

//------------------------------------------------------------------------------
/*void EVO_BaseMid::set_dll_path( const char* the_path )
{
   if( the_path == 0 )
      my_dll_path.SetNull();
   else
      my_dll_path.strcpy(the_path, BASE_SYMBOL_SHMINFO);
} // EVO_BaseMid::set_dll_path */

//------------------------------------------------------------------------------
const char* EVO_BaseMid::get_module_name( int the_index ) const
{
   if( the_index < 0 ) return "";
   if( the_index > my_modules.LargestDefined() ) return "";
   return( my_modules[ the_index ].dref() );
} // EVO_BaseMid::get_module_name */
//------------------------------------------------------------------------------
void EVO_BaseMid::delete_all_module_name( void )
{
   my_modules.Zap();
} // EVO_BaseMid::delete_all_module_name */

//------------------------------------------------------------------------------
int EVO_BaseMid::get_total_modules( void ) const
{
   return( my_modules.LargestDefined() + 1 );
} // EVO_BaseMid::get_total_modules */



//
// Local Variables:
// c-file-style: "envision"
// End:
//
