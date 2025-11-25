/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: TMBaseMid_internal.cxx - Test Method Method Interface Desriptor
		code that implements the shared memory class (classes that
		are hidden from Test Method programmers).

 ***************************************************************************/


#include <TMBaseMid_internal.hxx>



/***************************************************************************************
					evm_BaseTMMethod
 ***************************************************************************************/


#if PHASE_EXEC_LIB 
evm_BaseTMMethod::~evm_BaseTMMethod( void )
{}

evm_BaseTMMethod::
evm_BaseTMMethod(ev_MethodType type, int version) 
       : evm_BaseMethod (type, version), ReturnValue ()
{
}

void evm_BaseTMMethod::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_BaseTMMethod::DebugDump. this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
	evm_BaseMethod::DebugDump (fout, indent + 1);
	fprintf (fout, "%sReturnValue=%s \n", EV_NS(BaseSymbol::Indent (indent + 1)), EV_NS(ReturnValue.GetResult ()));
    fprintf (fout, "%sExit evm_BaseTMMethod::DebugDump\n", EV_NS(BaseSymbol::Indent (indent)));
};				       /* DebugDump() */

#endif

/*****************************************************************************************************
					Miscellaneous
 *****************************************************************************************************/

static struct {
    EVM_FocusCal cal;
    const char *name;
} focus_cal_names[] = {
    {EVM_FOCUS_CAL, "EVM_FOCUS_CAL"},
    {EVM_FOCUS_CAL_AS_DEFAULT, "EVM_FOCUS_CAL_AS_DEFAULT"},
    {EVM_STANDARD_CAL, "EVM_STANDARD_CAL"},
    {EVM_USE_FOCUS_CAL_TABLE, "EVM_USE_FOCUS_CAL_TABLE"},
    {EVM_USE_DEFAULT_FOCUS_CAL, "EVM_USE_DEFAULT_FOCUS_CAL"}
};				       /* focus_cal_names */

const char *
Name (EVM_FocusCal focus_cal)
{
    if ((focus_cal < EVM_FOCUS_CAL) || (focus_cal > EVM_USE_DEFAULT_FOCUS_CAL))
        return "IllegalMethodType";
    tr_assert (focus_cal_names[focus_cal - EVM_FOCUS_CAL].cal == focus_cal);
    return focus_cal_names[focus_cal - EVM_FOCUS_CAL].name;
};


/*****************************************************************************************************
					evm_TMBaseMidData
 *****************************************************************************************************/

#if PHASE_EXEC_LIB 
evm_TMBaseMidData::
evm_TMBaseMidData (ev_MethodType method_type,
		   int rev,
		   const char *name,
		   const char *file,
		   const char *date,
		   const char *descr,
		   ExprFundementalType fund_type,
		   const char *type,
		   EV_Enum * elist,
		   int elist_size,
		   EV_MidParam * plist,
		   int plist_size,
		   const char *icon_file,
		   EVM_FocusCal cal,
		   const char *filter,
		   method_siteType ms_type,
		   const char * build_info,
                   TM_Condition the_tm_condition,
                   int numPhases ):

evm_BaseMidData ( method_type, 1, name, rev, file, date, descr, fund_type, type,
		  elist, elist_size, plist, plist_size, filter, ms_type,
                  build_info, the_tm_condition, numPhases ),
IconFile (icon_file), 
FocusCal (cal)
{
};				       /* evm_TMBaseMidData() */



void evm_TMBaseMidData::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sevm_TMBaseMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
	evm_BaseMidData::DebugDump (fout, indent + 1);
	fprintf (fout, "%sIconFile=%s\n", EV_NS(BaseSymbol::Indent (indent + 1)), EV_NS(IconFile));
	fprintf (fout, "%sFocusCal=%s\n", EV_NS(BaseSymbol::Indent (indent + 1)),EV_NS(::Name (FocusCal)));
    fprintf (fout, "%sExit evm_TMBaseMidData::DebugDump() this=%0*tx\n", EV_NS(BaseSymbol::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
};				       /* DebugDump() */

#endif
