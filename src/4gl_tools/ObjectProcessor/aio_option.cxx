#include <stdio.h>
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/OperatorVariable.h"
#include "include/EVO_Option.hxx"
#include "include/TestProg.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetOperatorVariable function (which takes a OperatorVariable BaseSymbol object as input and
// outputs a ProgramData::OperatorVariable object) with the central dispatcher.
std::shared_ptr<ProgramData::OperatorVariable> GetOperatorVariable(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerOperatorVariable(EV_TEST_OPTIONS, GetOperatorVariable);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::OperatorVariable& programDataOperatorVariable)
{
    if (object->GetType() != EV_TEST_OPTIONS)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_Option* operatorVariable = static_cast<EVO_Option*>(object);
    if (operatorVariable == nullptr || operatorVariable->IsLoaded())
        return;

    operatorVariable->SetLoaded();

    LoadBaseSymbol(programDataOperatorVariable, operatorVariable);

    if (programDataOperatorVariable.expression)
    {
        Expr* content = operatorVariable->GetContent();
        EV_ASSERT0(content != NULL, "option content is NULL, can't load");
        LoadExpression(content, *programDataOperatorVariable.expression);
        if (programDataOperatorVariable.direction && *programDataOperatorVariable.direction == ProgramData::OperatorVariable_Direct::Output)
        {
            operatorVariable->SetDirection(1);
            if (programDataOperatorVariable.value)
                operatorVariable->SetContent(programDataOperatorVariable.value->c_str());
        }
        else
            operatorVariable->SetDirection(0);
    }
    //Default?
    operatorVariable->SetMode((programDataOperatorVariable.userMode && (*programDataOperatorVariable.userMode == ProgramData::OperatorVariable_Mode::Engineering)) ? 1 : 0);

    // Register Operator Variable
    if (operatorVariable->GetName())
    {
        EVO_OptionArray* array = EV_CURTP->GetOptionArray();
        int              len   = array->LargestDefined() + 1;
        (*array)[len]          = operatorVariable;
    }
}

std::shared_ptr<ProgramData::OperatorVariable> GetOperatorVariable(const BaseSymbol* object)
{
    tr_check_shm_sem_c                             CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::OperatorVariable> rval = std::shared_ptr<ProgramData::OperatorVariable>(new ProgramData::OperatorVariable());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_TEST_OPTIONS)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_Option* option = static_cast<EVO_Option*>(const_cast<BaseSymbol*>(object));

    Expr* content = option->GetContent();
    if (content != nullptr)
        rval->expression = GetExpression(content);
    if (option->GetDirection() > 0) // Save direction and value only if it is output
    {
        rval->direction = ProgramData::to_string(static_cast<ProgramData::OperatorVariable_Direct>(option->GetDirection()));
        if (content != nullptr && content->IsStatusFlagSet(JAMMED))
        {
            std::string value = content->GetValue(NATURAL_FORMAT) ?: "";
            // literal string type needs to be bracketed by '
            if (content->GetFundementalType() == EXPR_STRING)
                value = "'" + value + "'";
            rval->value = value;
        }
    }
    rval->userMode = ProgramData::to_string(static_cast<ProgramData::OperatorVariable_Mode>(option->GetMode()));

    return rval;
}
#ifdef LEGACY_ASCII

boolean EVA_Option::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    TR_DEBUG0(EV_OBJLOAD, BIT_12, FALSE, "ENTER EVA_Option::Load()");
    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_Option* option = NULL;
    if (GetName() != NULL)
    {
        EVO_Option* an_obj = (EVO_Option*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;
        if (an_obj->GetDirection() != Direction)
            an_obj->SetDirection(Direction);

           boolean request = FALSE;
           boolean overlay = FALSE;
           InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);

        EVO_OptionArray* array = EV_CURTP->GetOptionArray();
        int              len   = array->LargestDefined() + 1;

        if (request && overlay)
           {
                int index = 0;
                // option exists and we're going to replace it
                // update the list of options in the test prog
                // find it and leave index at the right spot
            for (; index < len; index++)
                {
                EVO_Option* op = (*array)[index].dref();
                if (op != NULL)
                   {
                    if (!strcmp(op->GetName(), an_obj->GetName()))
                      {
                            break;
                      }
                   }
                }
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_Option(GetName(), Direction);
            if (iov)
                iov->set_internal_value(an_obj);

                (*array)[index] = an_obj;
           } // if request overlay and do overlay
           else
           {
                   // just add it to the end
                   (*array)[len] = an_obj;
           }

        if (iov)
            delete iov;
           an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
           an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
           option = an_obj;
        }
    else
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_13, FALSE, "\tMaking new Option");
        option = new (BASE_SHMINFO) EVO_Option();
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tNew name is %s", GetName());
    }
    tr_assert(option != NULL);
        SetShmAddr(option);

        if (GetAioPath() != NULL)
        option->PutAioPathName(GetAioPath());
        if (GetAioFile() != NULL)
        option->PutAioFileName(GetAioFile());

    if (GetComment() != NULL)
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tPuting in comment %s", GetComment());
        option->PutComment(GetComment());
    }

    if (GetFlavorFilter() != NULL)
        option->PutFlavorFilter((const char*)GetFlavorFilter());
    if (Content != NULL)
    {
        Expr* content = option->GetContent();
                EV_ASSERT0(content != NULL, "option content is NULL, can't load");
                Content->Load(content);
        if (Direction != 0)
        {              // output expression
            if (Value) // Value defined so new style OpVar.
                    option->SetContent(Value);
            else
            { // old style OpVar (no Value)
                char* checkForPound = (char*)strchr(content->GetString(), '#');
                if (checkForPound == NULL)
                { // check if option already has pound in it
                      // option doesn't have pound in it so change the expression
                    const char* oldValue  = content->GetString();
                      int oldValLen = strlen(oldValue);
                    char*       newValue  = new char[oldValLen + 1];
                      strcpy(newValue, oldValue); // need to save value becasue we're changeing the string to #
                      content->Change("#"); //change the string to "#"
                      option->SetContent(newValue);
                    delete[] newValue;
                    }
                  }
                }
        }
    option->SetMode(Mode);


    return TRUE;
}


void EVO_Option::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource KeyWord(EV_KEYWORD);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
        /* first, save the fields associated with base symbol */
        SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

        if (obj_file_ptr == NULL)
            return;

        /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_TEST_OPTIONS)), EV_NS((name_str != NULL ? name_str : "")));
        //	fprintf(obj_file_ptr,"%s%s %s {\n", EV_NS(Indent(indent)),EV_NS(MAKE_KEYWORD(EVA_OPERATOR_VARIABLE)), EV_NS((name_str != NULL ? name_str : "")));
    const char* comment = BaseSymbol::GetComment();
        if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(comment));
        if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
    Expr* expr = Content.dref();
    if (expr != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_EXPR)));
        expr->Save(obj_file_ptr, indent);
    }

    EVResource opvar_dir(EV_OPVAR_DIRECT);
    EVResource opvar_mode(EV_OPVAR_MODE);

    if (Direction > 0)
    { // Save direction only if it is output
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_DIRECTION)), EV_NS(opvar_dir.GetResourceLabel(Direction)));
        if ((expr) && (expr->IsStatusFlagSet(JAMMED)))
        {
            if (expr->GetFundementalType() == EXPR_STRING)
                fprintf(obj_file_ptr, "%s%s = \"'%s'\";\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_VALUE)), expr->GetValue(NATURAL_FORMAT));
            else
                fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_VALUE)), expr->GetValue(NATURAL_FORMAT));
        }
    }


    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_USERMODE)), EV_NS(opvar_mode.GetResourceLabel(Mode)));

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif