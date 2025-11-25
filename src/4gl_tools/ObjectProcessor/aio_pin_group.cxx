// HISTORY:
//   07-16-97  RST  Adding Region Timer.


#include <stdio.h>

// #include "CodedString.hxx"

// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/PinGroup.h"
#include "include/Device.hxx"
#include "include/expr.hxx"
#include "include/PinGroupExpr.hxx"
using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetPinGroup function (which takes a PinGroup BaseSymbol object as input and
// outputs a ProgramData::PinGroup object) with the central dispatcher.
std::shared_ptr<ProgramData::PinGroup> GetPinGroup(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerPinGroup(EV_PIN_GROUP, GetPinGroup);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::PinGroup& programDataPinGroup)
{
    if (object->GetType() != EV_PIN_GROUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_PinGroup* pinGroup = static_cast<EVO_PinGroup*>(object);

    if (pinGroup == nullptr || pinGroup->IsLoaded())
        return;

    pinGroup->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataPinGroup, object);

    Expr* expr = pinGroup->GetExpr();
    tr_assert(expr != NULL);
    if (programDataPinGroup.group)
        LoadExpression(expr, *programDataPinGroup.group);
}

std::shared_ptr<ProgramData::PinGroup> GetPinGroup(const BaseSymbol* object)
{
    tr_check_shm_sem_c                     CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::PinGroup> rval = std::shared_ptr<ProgramData::PinGroup>(new ProgramData::PinGroup());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_PIN_GROUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_PinGroup* pinGroup = static_cast<EVO_PinGroup*>(const_cast<BaseSymbol*>(object));

    Expr* expr = pinGroup->GetExpr();
    if (expr != nullptr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        ProgramData::Expression progExpr = GetExpression(expr);
        // PinGroup wont print empty expression
        if (progExpr.inputString && !progExpr.inputString->empty())
            rval->group = progExpr;
    }
    return rval;
}
#ifdef LEGACY_ASCII

boolean EVA_PinGroup::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_PinGroup* group = NULL;

    if (GetName() != NULL)
    {
	  // object should already exist for new ObjectProcessor
        EVO_PinGroup* an_obj = (EVO_PinGroup*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

           boolean request = FALSE;
           boolean overlay = FALSE;
           InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
           {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_PinGroup(GetName());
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
           group = an_obj;
	}
    else
    {
        group = new (BASE_SHMINFO) EVO_PinGroup();
    }
    tr_assert(group != NULL);
	SetShmAddr(group);

	if (GetAioPath() != NULL)
        group->PutAioPathName(GetAioPath());
	if (GetAioFile() != NULL)
        group->PutAioFileName(GetAioFile());

	CodedString	buf;
    if (GetComment() != NULL)
        group->PutComment(buf.GetDecodeString(GetComment()));
    if (GetFlavorFilter() != NULL)
        group->PutFlavorFilter(GetFlavorFilter());
    Expr* expr = group->GetExpr();
    tr_assert(expr != NULL);
	if (Group != NULL)
        Group->Load(expr);

	return TRUE;
}


/* PinGroup object Save stuff */

void EVO_PinGroup::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource  KeyWord(EV_KEYWORD);
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
        /* first, save the fields associated with base symbol */
        SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

        if (obj_file_ptr == NULL)
          return;

        /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));

	CodedString	buf;
    const char* comment = BaseSymbol::GetComment();
	if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
			EV_NS(buf.GetEncodeString(comment)));
	if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
    Expr* expr = GetExpr();
    if (expr != NULL)
    {
        if (!expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
            fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_GROUP)));
            expr->Save(obj_file_ptr);
        }
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif