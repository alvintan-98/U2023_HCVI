////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.tab.h"
// #include "aio_syncreference.hxx"
// #include "include/object_load.hxx"
// #include "CodedString.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/SyncTable.h"
#include "include/EVO_SyncReference.hxx"
using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetSyncTable function (which takes a SyncTable BaseSymbol object as input and
// outputs a ProgramData::SyncTable object) with the central dispatcher.
std::shared_ptr<ProgramData::SyncTable> GetSyncTable(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerSyncTable(EV_SYNC_REFERENCE, GetSyncTable);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::SyncTable& programDataSyncTable)
{
    if (object->GetType() != EV_SYNC_REFERENCE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_SyncReference* syncTable = static_cast<EVO_SyncReference*>(object);

    if (syncTable == nullptr || syncTable->IsLoaded())
        return;

    syncTable->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataSyncTable, syncTable);

    int index = 0;
    for (auto&& row : programDataSyncTable.rows)
    {
        EV_SyncRefRow* ev_SyncRefRowPtr = syncTable->InsertSyncRefRowNonConst(index);

        if (row->name)
            ev_SyncRefRowPtr->SetName(row->name->c_str());

        if (row->type && row->type->inputString)
            ev_SyncRefRowPtr->SetType(row->type->inputString->c_str());

        if (row->sourcePin && row->sourcePin->inputString)
            ev_SyncRefRowPtr->SetSourcePin(row->sourcePin->inputString->c_str());

        if (row->destinationPin && row->destinationPin->inputString)
            ev_SyncRefRowPtr->SetDestinationPin(row->destinationPin->inputString->c_str());

        if (row->globalFlag)
            ev_SyncRefRowPtr->SetGlobalFlag(*row->globalFlag);

        if (row->groupId)
            ev_SyncRefRowPtr->SetGroupId(row->groupId->c_str());

        ++index;
    }
}

std::shared_ptr<ProgramData::SyncTable> GetSyncTable(const BaseSymbol* object)
{
    tr_check_shm_sem_c                      CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::SyncTable> rval = std::shared_ptr<ProgramData::SyncTable>(new ProgramData::SyncTable());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_SYNC_REFERENCE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVO_SyncReference* syncReference = static_cast<const EVO_SyncReference*>(object);

    int numRefRows = const_cast<EVO_SyncReference*>(syncReference)->NumSyncRefRows();
    for (int ii = 0; ii < numRefRows; ++ii)
    {
        ProgramData::SyncTable_Row dataRow;
        const EV_SyncRefRow*       refRow = const_cast<EVO_SyncReference*>(syncReference)->GetSyncRefRow(ii);

        const char* name = const_cast<EV_SyncRefRow*>(refRow)->GetName();
        if (name)
            dataRow.name = name;

        const Expr* exprType = const_cast<EV_SyncRefRow*>(refRow)->GetTypeExpr();
        if (exprType)
            dataRow.type = GetExpression(exprType);

        const Expr* exprSourcePin = const_cast<EV_SyncRefRow*>(refRow)->GetSourcePinExpr();
        if (exprSourcePin)
            dataRow.sourcePin = GetExpression(exprSourcePin);

        const Expr* exprDestinationPin = const_cast<EV_SyncRefRow*>(refRow)->GetDestinationPinExpr();
        if (exprDestinationPin)
            dataRow.destinationPin = GetExpression(exprDestinationPin);

        auto gflag = const_cast<EV_SyncRefRow*>(refRow)->GetGlobalFlag();
        if (gflag)
            dataRow.globalFlag = gflag;

        const string groupId = const_cast<EV_SyncRefRow*>(refRow)->GetGroupId();
        if (!groupId.empty() && groupId != " ")
            dataRow.groupId = groupId;

        rval->rows.push_back(dataRow);
    }

    return rval;
}

#ifdef LEGACY_ASCII

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ===========================================================================
// Definition for class : EVA_SyncRefRow
// ===========================================================================

boolean EVA_SyncReference::
    Load(void)
{

    if (GetShmAddr())
        return TRUE; // Already loaded

    EVO_SyncReference* syncreference_ptr = NULL;
    if (GetName())
    {
        EVO_SyncReference* an_obj = (EVO_SyncReference*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) EVO_SyncReference(GetName());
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
        syncreference_ptr = an_obj;
    } // if the object has name
    else
        syncreference_ptr = new (BASE_SHMINFO) EVO_SyncReference();

    EV_ASSERT2(syncreference_ptr, "Unable to create %s, %s", EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
    SetShmAddr(syncreference_ptr);

    // Implement on the loading of the rest of member data.
    // Please revise the above on the creation
    syncreference_ptr -> SetUserPrivacy(GetPrivacy());

    // Load the Sync Reference Rows - SyncRefRowArray
    int sync_row_index = 0;
    for (auto itr = SyncRefRowArray.begin(); itr != SyncRefRowArray.end(); ++itr, ++sync_row_index)
    {
        EVA_SyncRefRow* eva_SyncRefRowPtr = *itr;
        if (eva_SyncRefRowPtr != NULL)
        {
            EV_SyncRefRow* ev_SyncRefRowPtr = syncreference_ptr->ObtainSyncRefRow(sync_row_index);
            if (ev_SyncRefRowPtr != NULL)
            {
                // Load the SyncRef Name
                ev_SyncRefRowPtr->SetName(eva_SyncRefRowPtr->GetName());
                // Load the TypeExpr
                EVA_Expr* eva_TypeExprPtr = eva_SyncRefRowPtr->GetTypeExpr();
                if (eva_TypeExprPtr != NULL)
                {
                    Expr* evo_TypeExprPtr = ev_SyncRefRowPtr->ObtainTypeExpr();
                    if (evo_TypeExprPtr != NULL)
                    {
                        eva_TypeExprPtr->Load(evo_TypeExprPtr);
                    } // if (evo_TypeExprPtr != NULL)
                    else
                    {
                        EV_AIO_ERR_2("Failed to load SyncRef Type for SyncRefObject '%s', SyncRef Name '%s'.", EV_NS(GetName()), EV_NS(eva_SyncRefRowPtr->GetName()));
                    } // else part of if (evo_TypeExprPtr != NULL)
                }     // if (eva_TypeExprPtr != NULL)
                // Load the SourcePin
                EVA_Expr* eva_SourcePinExprPtr = eva_SyncRefRowPtr->GetSourcePinExpr();
                if (eva_SourcePinExprPtr != NULL)
                {
                    Expr* evo_SourcePinExprPtr = ev_SyncRefRowPtr->ObtainSourcePinExpr();
                    if (evo_SourcePinExprPtr != NULL)
                    {
                        eva_SourcePinExprPtr->Load(evo_SourcePinExprPtr);
                    } // if (evo_SourcePinExprPtr != NULL)
                    else
                    {
                        EV_AIO_ERR_2("Failed to load SyncRef SourcePin for SyncRefObject '%s', SyncRef Name '%s'.", EV_NS(GetName()), EV_NS(eva_SyncRefRowPtr->GetName()));
                    } // else part of if (evo_SourcePinExprPtr != NULL)
                }     // if (eva_SourcePinExprPtr != NULL)
                // Load the DestinationPin
                EVA_Expr* eva_DestinationPinExprPtr = eva_SyncRefRowPtr->GetDestinationPinExpr();
                if (eva_DestinationPinExprPtr != NULL)
                {
                    Expr* evo_DestinationPinExprPtr = ev_SyncRefRowPtr->ObtainDestinationPinExpr();
                    if (evo_DestinationPinExprPtr != NULL)
                    {
                        eva_DestinationPinExprPtr->Load(evo_DestinationPinExprPtr);
                    } // if (evo_DestinationPinExprPtr != NULL)
                    else
                    {
                        EV_AIO_ERR_2("Failed to load SyncRef DestinationPin for SyncRefObject '%s', SyncRef Name '%s'.", EV_NS(GetName()), EV_NS(eva_SyncRefRowPtr->GetName()));
                    } // else part of if (evo_DestinationPinExprPtr != NULL)
                }     // if (eva_DestinationPinExprPtr != NULL)
                // Load the GlobalFlag
                ev_SyncRefRowPtr->SetGlobalFlag(eva_SyncRefRowPtr->GetGlobalFlag());
                // Load the GroupId
                const char* eva_group_id = eva_SyncRefRowPtr->GetGroupId();
                if (eva_group_id != NULL)
                {
                    ev_SyncRefRowPtr->SetGroupId(eva_group_id);
                } // if (eva_group_id != NULL)
            }     // if (ev_SyncRefRowPtr != NULL)
            else
            {
                EV_AIO_ERR_2("Failed to create SyncRefRow %d for SyncRefObject '%s'.", sync_row_index, EV_NS(GetName()));
            } // else part of if (ev_SyncRefRowPtr != NULL)
        }     // if (eva_SyncRefRowPtr != NULL)
    }         // for (int sync_row_index = 0; ...)


    return TRUE;
} // EVA_SyncReference::Load */

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


// ===========================================================================
// Definition for class : EVO_SyncReference
// ===========================================================================

void EVO_SyncReference::
    Save__vtl(FILE* the_file, int the_indent)
{

    if ((the_file == NULL) && (Status_NeedSave() == FALSE))
        return;

    EVResource KeyWord(EV_KEYWORD);
    fprintf(the_file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS(GetName()));

    const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
        CodedString buf;
        fprintf(the_file, "%s%s = \"%s\";\n", EV_NS(Indent(the_indent)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
	fprintf (the_file, "%s%s = \"%s\";\n", EV_NS(Indent (the_indent + 1)), EV_NS(MAKE_KEYWORD (EVA_COMMENT)), EV_NS(buf.GetEncodeString (comment)));
    } // if
    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (the_file, "%s%s = %s;\n", Indent( the_indent + 1 ), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    // Implement what to be saved with this object
    int num_sync_rows = NumSyncRefRows();
    for (int sync_row_index = 0; sync_row_index < num_sync_rows; sync_row_index++)
    {
        const EV_SyncRefRow* ev_SyncRefRowPtr = GetSyncRefRow(sync_row_index);
        if (ev_SyncRefRowPtr != NULL)
        {
            const char* sync_ref_name = ev_SyncRefRowPtr->GetName();
            if ((sync_ref_name != NULL) && (sync_ref_name[0] != '\0'))
            {
                // Save the Name
                fprintf(the_file, "%s%s %s {\n", EV_NS(Indent(the_indent + 1)), EV_NS(MAKE_KEYWORD(EVA_EV_SYNC_ROW)), EV_NS(sync_ref_name));
                // Save the TypeExpr
                const Expr* evo_TypeExprPtr = ev_SyncRefRowPtr->GetTypeExpr();
                if (evo_TypeExprPtr != NULL)
                {
                    fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent + 2)), EV_NS(MAKE_KEYWORD(EVA_EV_SYNC_TYPE)));
                    evo_TypeExprPtr->Save(the_file, (the_indent + 2));
                } // if (evo_TypeExprPtr != NULL)
                // Save the SourcePinExpr
                const Expr* evo_SourcePinExprPtr = ev_SyncRefRowPtr->GetSourcePinExpr();
                if (evo_SourcePinExprPtr != NULL)
                {
                    fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent + 2)), EV_NS(MAKE_KEYWORD(EVA_EV_SOURCE_PIN)));
                    evo_SourcePinExprPtr->Save(the_file, (the_indent + 2));
                } // if (evo_SourcePinExprPtr != NULL)
                // Save the DestinationPinExpr
                const Expr* evo_DestinationPinExprPtr = ev_SyncRefRowPtr->GetDestinationPinExpr();
                if (evo_DestinationPinExprPtr != NULL)
                {
                    fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent + 2)), EV_NS(MAKE_KEYWORD(EVA_EV_DESTINATION_PINS)));
                    evo_DestinationPinExprPtr->Save(the_file, (the_indent + 2));
                } // if (evo_DestinationPinExprPtr != NULL)
                // Save the GlobalFlag (only if set to true, as false is the default value)
                bool evo_GlobalFlag = ev_SyncRefRowPtr->GetGlobalFlag();
                if (evo_GlobalFlag == true)
                {
                    fprintf(the_file, "%s%s = %s;\n", EV_NS(Indent(the_indent + 2)), EV_NS(MAKE_KEYWORD(EVA_EV_GLOBAL_FLAG)), MAKE_BOOL_STR(true));
                } // if (evo_GlobalFlag == true)
                // Save the GroupId (only if different than the default value of EVs_SYNC_REF_DEFAULT_GROUP_ID)
                unsigned char evo_GroupId = ev_SyncRefRowPtr->GetGroupIdValue();
                if (evo_GroupId != EVs_SYNC_REF_DEFAULT_GROUP_ID)
                {
                    fprintf(the_file, "%s%s = \"%c\";\n", EV_NS(Indent(the_indent + 2)), EV_NS(MAKE_KEYWORD(EVA_EV_GROUP_ID)), evo_GroupId);
                } // if (evo_GroupId != EVs_SYNC_REF_DEFAULT_GROUP_ID)
                fprintf(the_file, "%s}\n", EV_NS(Indent(the_indent + 1)));
            } // if ((sync_ref_name != NULL) && ...)
        }     // if (ev_SyncRefRowPtr != NULL)
    }         // for (int sync_row_index = 0; ...)

    fprintf(the_file, "}\n");
} // EVO_SyncReference::Save__vtl */


#endif
