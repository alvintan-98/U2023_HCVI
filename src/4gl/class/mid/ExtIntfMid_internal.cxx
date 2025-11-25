/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: ExtIntfMid_internal.cxx - Method Interface Desriptor code that
                implements the classes not seen by Method programmers.
              This file contains EVO_ExtIntfMid code

 ***************************************************************************/

#include <ExtIntfMid_internal.hxx>




/**************************************************************************
					EVO_ExtIntfMid
 *************************************************************************/

#if PHASE_EXEC_LIB 
EVO_ExtIntfMid::
EVO_ExtIntfMid (evm_ExtIntfMidData & mid):
EVO_BaseMid (mid, EV_MID_EXT_INTF), FunctionFlags (mid.GetFunctionFlags ())
{
    TR_DEBUG2 (MID_EI, BIT_10, 0, "In EVO_ExtIntfMid::EVO_ExtIntfMid() this=%08x (%s)", this, GetFullName ());

    if (TR_DEBUG1 (MID_EI, BIT_11, 0, "In EVO_ExtIntfMid::EVO_ExtIntfMid(%s) - DebugDump:", GetFullName ())) {
	DebugDump__vtl (stderr, 2);
    }

}

#endif


void EVO_ExtIntfMid::
DebugDump__vtl (FILE * fout, unsigned int indent, const char*)
const
{
    fprintf (fout, "%sDebugDump of EVO_ExtIntfMid this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
EVO_BaseMid::DebugDump__vtl (fout, indent + 1);
fprintf (fout, "%sFunctionFlags=%08x,\tNumOfFlagsSet=%d:\n", EV_NS(BaseSymbol::Indent (indent + 1)), GetFunctionFlags (), NumOfFlagsSet ());
	int num_flags = evm_BaseExtIntfMethod::NumOfFlags ();
	for (int ii = 0; ii < num_flags; ii++)
    fprintf (fout, "%sFunctionFlag #%d=%08x (%s)\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, GetFunctionFlag (ii),
    EV_NS(evm_BaseExtIntfMethod::Name (GetFunctionFlag (ii))));
    fprintf (fout, "%sEnd of DebugDump of EVO_ExtIntfMid\n", EV_NS(Indent (indent)));
}
