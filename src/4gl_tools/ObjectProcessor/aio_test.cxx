// HISTORY:
//   07-16-97  RST  Adding Region Timer.
//   08-19-99   JT  Add checking before accessing the Arg array
//   08-03-00   VG  LTXun12469 If loop expression is true, eva load loops for ever and ever.


#ifdef LEGACY_ASCII


#include <stdio.h>
#include "aio.hxx"
#include "aio.tab.h"

// #include "CodedString.hxx"

void EVO_Test::
    Save__vtl(FILE* obj_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource KeyWord(EV_KEYWORD);

    CodedString buf;
    const char* comment = BaseSymbol::GetComment();
    if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString(comment)));
    if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    // diana, 12/2011: the result expr have not been editable for many years, only
    // the global result expr can be edited. I had updated this in 2006 so that it
    // never saved CTest Results, but left the others since the legacy syntax was
    // letting them load in.  In Unison, UTests and the Unison CTest these have never
    // been allowed to read in so take out the saving of the Result expr entirely.


    if (IsLocal(EVT_MASK))
    {
        int size = Mask.LargestDefined() + 1;
        for (int ii = 0; ii < size; ++ii)
        {
            BaseSymbol* mask = Mask[ii].dref();
            if (mask != NULL)
            {
                fprintf(obj_file_ptr, "%s%s[%d] = ", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_MASK)), ii);
                if (mask->GetName() != NULL)
                    fprintf(obj_file_ptr, "%s;\n", EV_NS(mask->GetName()));
                else
                    mask->Save(obj_file_ptr, indent + 1);
            }
        }
    }

    if (IsLocal(EVT_ON_ENTRY))
    {
        int size = Entry.LargestDefined() + 1;
        for (int ii = 0; ii < size; ++ii)
        {
            BaseSymbol* symbol = Entry[ii].dref();
            if (symbol != NULL)
            {
                fprintf(obj_file_ptr, "%s%s[%d] = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_ENTRY)), ii);
                if (symbol->GetName() != NULL)
                    fprintf(obj_file_ptr, "%s;\n", EV_NS(symbol->GetName()));
                else
                    symbol->Save(obj_file_ptr, indent + 1);
            }
        }
    }

    if (IsLocal(EVT_ON_EXIT))
    {
        int size = Exit.LargestDefined() + 1;
        for (int ii = 0; ii < size; ++ii)
        {
            BaseSymbol* symbol = Exit[ii].dref();

            if (symbol != NULL)
            {
                fprintf(obj_file_ptr, "%s%s[%d] = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_EXIT)), ii);
                if (symbol->GetName() != NULL)
                    fprintf(obj_file_ptr, "%s;\n", EV_NS(symbol->GetName()));
                else
                    symbol->Save(obj_file_ptr, indent + 1);
            }
        }
    }

    int start = PortExpr.GetMin();
    int size  = PortExpr.GetLen();
    for (int ii = start; ii < start + size; ++ii)
    {
        Expr* cell_inner = PortExpr.GetElement(ii);
        if (cell_inner != NULL)
        {
            if (!cell_inner->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && cell_inner->IsValueLocal())
            {
                fprintf(obj_file_ptr, "%s%s[%d] = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PORT_EXPR)), ii);
                cell_inner->Save(obj_file_ptr, indent);
            }
        }
    }
    start = PortAction.GetMin();
    size  = PortAction.GetLen();
    for (int ii = start; ii < start + size; ++ii)
    {
        Expr* cell_inner = PortAction.GetElement(ii);
        if (cell_inner != NULL)
        {
            if (!cell_inner->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) && cell_inner->IsValueLocal())
            {
                fprintf(obj_file_ptr, "%s%s[%d] = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PORT_ACTION)), ii);
                cell_inner->Save(obj_file_ptr, indent);
            }
        }
    }

    if (UsesGlobalResult())
    {
        Expr* globResult = GetGlobalResultExpr();
        if (globResult != NULL && globResult->IsValueLocal())
        {
            fprintf(obj_file_ptr, "%s%s = ", Indent(indent),
                    MAKE_KEYWORD(EVA_GLOBAL_RESULT));
            globResult->Save(obj_file_ptr, 0);
        }
    }
}


#endif