/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: TMMid_internal.cxx - Method Interface Desriptor code that
                implements the classes not seen by Method programmers.

// 12-18-98  RST  Adds ResyncToProcId

 ***************************************************************************/

#include <Test.hxx>

/****************************************************************************************
					EVO_TMMid
 ****************************************************************************************/

#if PHASE_EXEC_LIB 
EVO_TMMid::
EVO_TMMid (evm_TMMidData & mid)
  : EVO_TMBaseMid (mid, EV_MID_TEST_METHOD),
    ColTitle(BASE_SYMBOL_SHMINFO),
    FunctionFlags (mid.GetFunctionFlags ()),
    ColumnSupport(mid.HasColumnSupport())
{
    TR_DEBUG2 (MID_TM, BIT_10, 0,
               "In EVO_TMMid::EVO_TMMid() this=%08x (%s)",
               this, GetFullName ());

    if (TR_DEBUG1 (MID_TM, BIT_11, 0,
                   "In EVO_TMMid::EVO_TMMid(%s) - DebugDump:",
                   GetFullName ()))
    {
	DebugDump__vtl (stderr, 2);
    }
}

static const char*
add_tmmid_suffix(const char* name)
{
    static char buf[PATH_MAX]; // this can only be called once before the results
    // have to be copied somewhere else. A second call destroys the current
    // values.
    strcpy(buf, name);
    char* ptr = strrchr(buf, '.');
    if (ptr && strcmp(ptr, ".tm") != 0)  // no suffix yet
        strcat(buf, ".tm");
    return buf;
}

EVO_TMMid::
EVO_TMMid(const char* name)
  : EVO_TMBaseMid(add_tmmid_suffix(name), EV_MID_TEST_METHOD),
    ColTitle(BASE_SYMBOL_SHMINFO),
    FunctionFlags(evm_BaseTestMethod::EXECUTE),
    ColumnSupport(false)
{
}

#endif

void EVO_TMMid::
DebugDump__vtl (FILE * fout, unsigned int indent, const char*)
    const
{
    EVO_TMMid * const Tmp = (EVO_TMMid * const) this;
    fprintf (fout, "%sDebugDump of EVO_TMMid this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    EVO_TMBaseMid::DebugDump__vtl (fout, indent + 1);
    fprintf (fout, "%sFunctionFlags=%08x,\tNumOfFlagsSet=%d:\n", EV_NS(BaseSymbol::Indent (indent + 1)), Tmp->GetFunctionFlags (), Tmp->NumOfFlagsSet ());
    int num_flags = evm_BaseTestMethod::NumOfFlags ();
    for (int ii = 0; ii < num_flags; ii++)
        fprintf (fout, "%sFunctionFlag #%d=%08x (%s)\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, Tmp->GetFunctionFlag (ii), EV_NS(evm_BaseTestMethod::Name (Tmp->GetFunctionFlag (ii))));
    fprintf (fout, "%sEnd of DebugDump of EVO_TMMid\n", EV_NS(Indent (indent)));
}

//------------------------------------------------------------------------------
void EVO_TMMid::
#if defined(PHASE_EXEC_LIB) 
ResyncToProcId__vtl( int proc_id )
#else
ResyncToProcId__vtl(int)
#endif
{
#if defined(PHASE_EXEC_LIB) 

   int num = NumAncestors();
   BaseStatusObj **ancestor =  new BaseStatusObj*[ num ];

   int ii = 0;
   for( ii = 0; ii < num; ii++ )
   {  // This needs to be in reverse order because the operation
      // 'ResyncToMid' on the test object changes the backarc list by
      // deleting it, and then reinstalling it
      ancestor[ ii ] = GetAncestor( ii );
      BaseStatusObj *status_ptr = ancestor[ii];
      if (status_ptr && EVT_OBJ_IS_ETEST(status_ptr))
         ((EVO_ETest *)status_ptr)->NeedsResync(this);
   }

   boolean report_errors = TRUE;
   for( ii = 0; ii < num; ii++ )
   {
      BaseStatusObj *symbol_ptr = ancestor[ ii ];
      if(( symbol_ptr != NULL ) && EVT_OBJ_IS_TEST(symbol_ptr) )
      {
         EVO_Test *test_ptr = ( EVO_Test* )symbol_ptr;
         ( void )test_ptr->ResyncToMid( this, report_errors );
      }
   }

   delete ancestor;
#endif
} // EVO_TMMId_ResyncToProcId__vtl */


  
//
// Local Variables:
// c-file-style: "envision"
// End:
//
