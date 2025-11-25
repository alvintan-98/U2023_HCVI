/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: TMBaseMid_internal.cxx - Method Interface Desriptor code that
                implements the classes not seen by Method programmers.

 ***************************************************************************/

#include <TMBaseMid_internal.hxx>



/*******************************************************************************************
					EVO_TMBaseMid
 *******************************************************************************************/

#if PHASE_EXEC_LIB 

EVO_TMBaseMid::
EVO_TMBaseMid (evm_TMBaseMidData & mid, ev_type type)
  : EVO_BaseMid (mid, type), 
    AOACount (BASE_SYMBOL_SHMINFO, 0)
{
    TR_DEBUG2 (MID_BASETM, BIT_10, 0,
               "In EVO_TMBaseMid::EVO_TMBaseMid() this=%08x (%s)",
               this, GetFullName ());

    PutIconName ( mid.GetIconFile ());

    if (TR_DEBUG1 (MID_BASETM, BIT_11, 0,
                   "In EVO_TMBaseMid::EVO_TMBaseMid(%s) - DebugDump:",
                   GetFullName ()))
    {
	DebugDump__vtl (stderr, 2);
    }
}

EVO_TMBaseMid::
EVO_TMBaseMid(const char* name, ev_type type)
  : EVO_BaseMid(name, type),
    AOACount(BASE_SYMBOL_SHMINFO, 0)
{
}

#endif

void EVO_TMBaseMid::
DebugDump__vtl (FILE * fout, unsigned int indent, const char*)
    const
{
    fprintf (fout, "%sDebugDump of EVO_TMBaseMid this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
	EVO_BaseMid::DebugDump__vtl (fout, indent + 1);
    //	fprintf (fout, "%sFocusCal = %d\n", EV_NS(Indent (indent + 1)), FocusCal);
    fprintf (fout, "%sEnd of DebugDump of EVO_TMBaseMid\n", EV_NS(Indent (indent)));
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
