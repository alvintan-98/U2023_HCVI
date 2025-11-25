/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        File: DLMid_internal.cxx - Method Interface Desriptor code that
                implements the classes not seen by Method programmers.

 ***************************************************************************/

#include <cinttypes> //32_to_64_porting
#include <DLMid_internal.hxx>




/*****************************************************************************************************
					EVO_DLMid
 *****************************************************************************************************/

#if PHASE_EXEC_LIB 
EVO_DLMid::
EVO_DLMid (evm_DLMidData & mid):
EVO_BaseMid (mid, EV_MID_DLOG_FORMAT), FunctionFlags (mid.GetFunctionFlags ())
{
    TR_DEBUG2 (MID_DL, BIT_10, 0, "In EVO_DLMid::EVO_DLMid() this=%08x (%s)", this, GetFullName ());

    if (TR_DEBUG1 (MID_DL, BIT_11, 0, "In EVO_DLMid::EVO_DLMid(%s) - DebugDump:", GetFullName ())) {
	DebugDump__vtl (stderr, 2);
    }

}

#endif


void EVO_DLMid::
DebugDump__vtl (FILE * fout, unsigned int indent, const char*)
const
{
    EVO_DLMid * const Tmp = (EVO_DLMid * const)this;
    fprintf (fout, "%sDebugDump of EVO_DLMid this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    EVO_BaseMid::DebugDump__vtl (fout, indent + 1);
    fprintf (fout, "%sFunctionFlags=%08lx,\tNumOfFlagsSet=%d:\n", EV_NS(BaseSymbol::Indent (indent + 1)), Tmp->GetFunctionFlags (), Tmp->NumOfFlagsSet ()); //SPR 161389
    int num_flags = evm_BaseDlogMethod::NumOfFlags ();
    for (int ii = 0; ii < num_flags; ii++)
    fprintf (fout, "%sFunctionFlag #%d=%08lx (%s)\n", EV_NS(BaseSymbol::Indent (indent + 2)), ii, Tmp->GetFunctionFlag (ii),  //SPR 161389
            EV_NS(evm_BaseDlogMethod::Name (Tmp->GetFunctionFlag (ii))));
    fprintf (fout, "%sEnd of DebugDump of EVO_DLMid\n", EV_NS(Indent (indent)));
}
