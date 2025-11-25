////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val  Greene (val)
// Module:      aio_gdt.cxx
// Created:     Thursday March 30, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/30/06       Initial implementation, val_PMOS_107227
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
// #include "aio_gdt.hxx"
// #include "CodedString.hxx"

#include <EVO_GDT.hxx>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/GraphicalDebug.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetGraphicalDebug function (which takes a GraphicalDebug BaseSymbol object as input and
// outputs a ProgramData::GraphicalDebug object) with the central dispatcher.
std::shared_ptr<ProgramData::GraphicalDebug> GetGraphicalDebug(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerGraphicalDebug(EV_GDT, GetGraphicalDebug);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::GraphicalDebug& programDataObject)
{
    if (object->GetType() != EV_GDT)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_GDT* graphicalDebug = static_cast<EVO_GDT*>(object);

    if (graphicalDebug == nullptr)
        return;

    object->SetLoaded();
    LoadBaseSymbol(programDataObject, object); // transfer base object fields from BaseSymbol to ProgramData object

    for (auto rowField : programDataObject.rows)
    {
        if (!rowField)
            continue;

        const ProgramData::GraphicalDebug_Row& row(*rowField);
        for (auto stringField : row.strings)
        {
            if (row.name && stringField)
                graphicalDebug->LoadGdtRow(row.name->c_str(), stringField->c_str());
        }
    }
}

std::shared_ptr<ProgramData::GraphicalDebug> GetGraphicalDebug(const BaseSymbol* object)
{
    tr_check_shm_sem_c                           CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::GraphicalDebug> rval = std::shared_ptr<ProgramData::GraphicalDebug>(new ProgramData::GraphicalDebug());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_GDT)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVO_GDT* graphicalDebug = static_cast<const EVO_GDT*>(object);

    int numRows = graphicalDebug->NumGdt();
    rval->rows.resize(numRows);
    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        const EV_GDTCore* core = graphicalDebug->GetGDT(rowIndex); // rows ...
        if (core)
        {
            ProgramData::GraphicalDebug_Row row;
            row.name       = core->GetTypeName();
            int numSubRows = core->NumRows();
            for (int subrow = 0; subrow < numSubRows; subrow++)
            {
                const GDTPinId* pinid = core->GetRow(subrow);
                if (pinid)
                    row.strings.push_back(pinid->get_name());
            }
            rval->rows[rowIndex] = row;
        }
    }
    return rval;
}

//------------------------------------------------------------------------------
#ifdef LEGACY_ASCII
boolean EVA_GDT::Load(void)
{

    if (GetShmAddr())
        return TRUE; // Already loaded

    EVO_GDT* gdt_ptr = NULL;
    if (GetName())
    {
        EVO_GDT* an_obj = (EVO_GDT*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) EVO_GDT(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
        gdt_ptr = an_obj;
    } // if the object has name
    else
        gdt_ptr = new (BASE_SHMINFO) EVO_GDT();

    EV_ASSERT2(gdt_ptr, "Unable to create %s, %s",
               EV_NS(ev_GetAsciiTypeStr(GetObjType())),
               EV_NS(GetName()));
    SetShmAddr(gdt_ptr);

    // Implement on the loading of the rest of member data.
    // Please revise the above on the creation

    CodedString buf;
    if (GetComment())
        gdt_ptr->PutComment(buf.GetDecodeString(GetComment()));

    // phase 2 load 114358
    for (int row = 0; row < NumRows(); row++)
    {
        EVA_Core* row_data = EVA_GDT::GetRow(row); // get row
        if (row_data)
        {
            for (int subrow = 0; subrow < row_data->NumRows(); subrow++)
            {
                gdt_ptr->LoadGdtRow(row_data->GetName(), row_data->GetRowString(subrow));
            }
        }
    }


    return TRUE;
    gdt_ptr -> SetUserPrivacy(GetPrivacy());

} // EVA_GDT::Load */


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void EVO_GDT::Save__vtl(FILE* the_file, int the_indent)
{

    if ((the_file == NULL) && (Status_NeedSave() == FALSE))
        return;

    EVResource KeyWord(EV_KEYWORD);

    fprintf(the_file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS(GetName()));

    const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
        CodedString buf;
        fprintf(the_file, "%s%s = \"%s\";\n",
                EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString(comment)));
    } // if

    // Implement what to be saved with this object

    /* phase 1 save - obselete with 114358
  if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
    fprintf (the_file, "%s%s = %s;\n", Indent( the_indent ), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

   if ( GetPinGroupStr() )
     fprintf( the_file, "%s%s = \"%s\";\n",
	      EV_NS( Indent( the_indent )),
	      EV_NS( MAKE_KEYWORD(EVA_PINS_USED) ),
	      EV_NS( GetPinGroupStr() ) );

   if ( GetInstrumentNames() )
     fprintf( the_file, "%s%s = \"%s\";\n",
	      EV_NS( Indent( the_indent )),
	      EV_NS( MAKE_KEYWORD(EVA_SETUP ) ),
	      EV_NS( GetInstrumentNames() ) );

   */

    // phase 2 save ...

    int         row       = 0;
    int         subrow    = 0;
    EV_GDTCore* core      = NULL;
    GDTPinId*   pinid     = NULL;
    const char* rowname   = NULL;
    const char* rowstring = NULL;
    for (row = 0; row < NumGdt(); row++)
    {
        core = GetGDT(row); // rows ...
        if (core)
        {
            rowname = core->GetTypeName(); // row name ...
            fprintf(the_file, "%s%s \"%s\" { \n",
                    EV_NS(Indent(the_indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_ROW)),
                    EV_NS(rowname));
            for (subrow = 0; subrow < core->NumRows(); subrow++)
            {
                pinid = core->GetRow(subrow);
                if (pinid)
                {
                    rowstring = pinid->get_name(); // row strings ...
                    fprintf(the_file, "%s\"%s\"; \n",
                            EV_NS(Indent(the_indent + 2)),
                            EV_NS(rowstring));
                }
            }
            fprintf(the_file, "%s} \n",
                    EV_NS(Indent(the_indent + 1)));
        }
    }


    fprintf(the_file, "}\n");
} // EVO_GDT::Save__vtl */
#endif