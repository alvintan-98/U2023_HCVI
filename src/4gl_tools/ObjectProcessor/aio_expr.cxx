// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
#include <memory.h>
// #include <aio.hxx>
// #include <aio.tab.h>
#include <stdexcept>

// #include "CodedString.hxx"
// #include "include/ErrorMgmt.hxx"
// #include "SourceInfo.hxx"
#include <StrForFormat.hxx>
#include "program_data/Expression.h"
#include "ObjectProcessorUtils.h"
#include "include/ShmemMutex.h"
#include "include/expr.hxx"

using namespace stgcore;
using namespace stgcore::ObjectProcessor;

ProgramData::Expression stgcore::ObjectProcessor::GetExpression(const Expr* ee)
{
    ProgramData::Expression rval;
    if (ee)
    {
        rval.inputString = ee->GetString();

        if (ee->IsStatusFlagSet(FIXED_TYPE) && !ee->IsStatusFlagSet(SYSTEM_DEFINED_TYPE))
        {
            const ExprType& result_type = ee->GetExprType();
            const char*     typeStr     = result_type.PrintType();
            if (result_type.GetType() == EXPR_ANY_REAL || result_type.GetType() == EXPR_ANY_OBJECT_REF)
                // the true says get the common name, e.g. "ANY_REAL" instead of "EXPR_ANT_REAL"
                typeStr = FundementalTypeName(result_type.GetType(), true);
            rval.type = typeStr;
        }
        // technicalls the expression could be both jam only and output, but
        // I can't find any examples of jam only in use.
        if (ee->IsStatusFlagSet(JAM_ONLY))
            rval.mode = ProgramData::ExpressionMode::JamOnly;
        if (ee->IsStatusFlagSet(OUTPUT_EXPR))
            rval.mode = ProgramData::ExpressionMode::Output;
    }
    return rval;
}

void stgcore::ObjectProcessor::LoadExpression(Expr* expr, const ProgramData::Field<ProgramData::Expression>& programDataExpressionField)
{
    if (programDataExpressionField)
        LoadExpression(expr, *programDataExpressionField);
}

void stgcore::ObjectProcessor::LoadExpression(Expr* expr, const ProgramData::Expression& programDataExpression)
{
    if (!expr)
        return;

    //     void Load(const char *string, const char *type, const char *value, ExprStatusType status);
    std::string    inputString = programDataExpression.inputString.value_or("");
    const char*    type        = programDataExpression.type ? programDataExpression.type->c_str() : nullptr;
    const char*    value       = nullptr;
    ExprStatusType stat        = static_cast<ExprStatusType>(0);
    if (programDataExpression.mode)
    {
        switch (programDataExpression.mode.value())
        {
        case ProgramData::ExpressionMode::JamOnly: stat = JAM_ONLY; break;
        case ProgramData::ExpressionMode::Output: stat = OUTPUT_EXPR; break;
        }
    }
    expr->Load(inputString.c_str(), type, value, stat);
}


const EV_RefString AssignStr(" = ");
const EV_RefString SEMI_STR(";");

//////////////////////////////////////////////////////////
// Legacy code
#ifdef LEGACY_ASCII

double expr_load_time = 0.0;
void   EVA_Expr::
    Load(Expr* expr)
{

    TR_DEBUG2(EV_OBJLOAD, BIT_2, FALSE, "ENTER EVA_Expr::Load(expr = %08x), this = %08x", expr, this);
    TR_DEBUG4(EV_OBJLOAD, BIT_2, FALSE, "\tCalling Expr::Load(String = %s,Type = %s,Value = %s,Stat = %08x)",
              String, Type, Value, Stat);
    tr_assert(expr != NULL);
    double      start = ev_GetTime();
    CurExprName curExprName(expr->GetName());

    CodedString buf;
    expr->Load(buf.GetDecodeString(String), Type, Value, ExprStatusType(Stat));
    double end     = ev_GetTime();
    expr_load_time = expr_load_time + (end - start);
    TR_DEBUG2(EV_OBJLOAD, BIT_2, FALSE, "EXIT  EVA_Expr::Load(expr = %08x), this = %08x", expr, this);
}


void* new_expr() { return (void*)new EVA_Expr(); }
void  expr_put_string(EVA_Expr* this_ptr, char* string)
{
    if (this_ptr)
        this_ptr->PutStr(string);
}
void expr_put_value(EVA_Expr* this_ptr, char* value)
{
    if (this_ptr)
        this_ptr->PutValue(value);
}
void expr_put_type(EVA_Expr* this_ptr, char* type)
{
    if (this_ptr)
        this_ptr->PutType(type);
}
void expr_put_mode(EVA_Expr* this_ptr, char* mode)
{
    if (this_ptr)
        this_ptr->PutStatus(mode);
}


#endif
// This is for those Expr that dont need to RetryExprLoad during syntax check
// due to cadence test program is not load.  These expression is part of
// MicroFlow.
static int pos_of_parse_error = 0;

void Expr::
    Load(const char* str, const char* type_str, const char* FOR_DEBUG(val), ExprStatusType stat)
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    //boolean successful_parse = FALSE;

    TR_DEBUG6(EV_OBJLOAD, BIT_2, FALSE, "ENTER Expr::Load(str = %s, type_str = %s, val = %s, status = %08x), this = %08x,%s",
              str, type_str, val, stat, this, to_cmd_line());
    if (type_str != NULL)
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_2, FALSE, "\tFixing type to c%s", type_str);
        if (IsStatusFlagSet(FIXED_TYPE))
        {
            if (IsStatusFlagSet(SYSTEM_DEFINED_TYPE))
            {
                ExprType etype(type_str);
                if (result_type != etype)
                    ObjectProcessorError("Type does not match already fixed type");
            }
        }
        FixType(type_str);
    }

    TR_DEBUG2(EV_OBJLOAD, BIT_2, FALSE, "\tSetting status bits %08x on status %08x", stat, status);
    SetStatusFlag(stat);
    TR_DEBUG1(EV_OBJLOAD, BIT_2, FALSE, "\tSetting string to: %s", str);
    if ((str != NULL) && (*str != '\0'))
    {
        if (!IsStatusFlagSet(JAM_ONLY))
        {
            ResetStatusFlag(ExprStatusType(BAD_STRING | JAMMED | VOLATILE_EXPR | SYSTEM_DEFAULTED_VALUE));
            if (!input_str.IsNull())
                input_str.free();
            /*successful_parse =*/Parse(str, PARSE_LOAD);
        }
        else
            ObjectProcessorError("Can't have a string on a jam only expression!");
    }
    TR_DEBUG1(EV_OBJLOAD, BIT_2, FALSE, "\tSetting value to: %s", val);

    TR_DEBUG2(EV_OBJLOAD, BIT_2, FALSE, "EXIT  Expr::Load(), this = %08x,%s", this, to_cmd_line());
}

static Expr** parse_error_list        = NULL;
static int    parse_error_list_length = 0;
static int    last_parse_error        = 0;

void Expr::
    RetryExprLoad(int lastPass)
{
    if (parse_error_list != NULL)
    {
        for (int ii = 0; ii < last_parse_error; ii++)
        {
            if (parse_error_list[ii])
            {

                // If we're in the last pass, just try to evaluate it and let the errors fall
                // where they may
                if (lastPass)
                {
                    Expr::FinalPhase = 1;
                    parse_error_list[ii]->UpdateDependents();
                }
                else
                {

                    // Try re-parsing the expression...
                    if (parse_error_list[ii]->Reparse(PARSE_LOAD))
                    {

                        // If it succeeds, evaluate it, notify the dependents and pull it off the list
                        parse_error_list[ii]->UpdateDependents();
                        parse_error_list[ii] = NULL;
                    }
                }
            }
        }

        if (lastPass)
        {
            free((char*)parse_error_list);
            parse_error_list        = NULL;
            last_parse_error        = 0;
            parse_error_list_length = 0;
        }
    }
}
void Expr::
    AddToList(const Expr* this_ptr)
{
    if (parse_error_list != NULL)
        for (int jj = 0; jj < last_parse_error; jj++)
            if (parse_error_list[jj] && parse_error_list[jj] == this_ptr)
                return; //if already in list go back
    if (parse_error_list == NULL)
    {
        parse_error_list_length += 100; // size is arbitrary
        parse_error_list = (Expr**)malloc(parse_error_list_length
                                          * sizeof(Expr*));
    }

    if (last_parse_error == parse_error_list_length)
    {
        parse_error_list_length += 100; // size is arbitrary
        parse_error_list = (Expr**)realloc((char*)parse_error_list,
                                           parse_error_list_length * sizeof(Expr*));
    }
    parse_error_list[last_parse_error++] = (Expr*)this_ptr;
}

void Expr::
    RemoveFromList(const Expr* this_ptr)
{
    if (parse_error_list != NULL)
        for (int jj = 0; jj < last_parse_error; jj++)
            if (parse_error_list[jj] && parse_error_list[jj] == this_ptr)
            {
                parse_error_list[jj] = NULL;
            }
}
#if LEGACY_ASCII
EV_RefString Expr::GetSaveString(bool the_newline) const
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource   KeyWord(EV_KEYWORD);
    EV_RefString miscStr;
    EV_RefString exprHead(MAKE_KEYWORD(EVA_EXPR) + SPACE + "{" + SPACE);
    EV_RefString exprTail("}" + (the_newline ? EOLINE : EMPTY));

    if (IsStatusFlagSet(FIXED_TYPE) && !IsStatusFlagSet(SYSTEM_DEFINED_TYPE))
    {
        const char* typeStr = result_type.PrintType();
        if (result_type.GetType() == EXPR_ANY_REAL || result_type.GetType() == EXPR_ANY_OBJECT_REF)
            // the true says get the common name, e.g. "ANY_REAL" instead of "EXPR_ANT_REAL"
            typeStr = FundementalTypeName(result_type.GetType(), true);

        miscStr += (MAKE_KEYWORD(EVA_TYPE) + AssignStr + typeStr + SEMI_STR + SPACE);
    }

    EV_RefString saved;
    EV_RefString str(input_str);

    if (str.hasString())
    {
        if (str.found('"'))
        {
            int prv = 0;
            int pos = 0;
            while ((pos = str.locate('"', prv)) >= 0)
            {
                str.insert(pos, "\\");
                prv = pos + 2;
            }
        }
        saved += (MAKE_KEYWORD(EVA_KW_STRING) + AssignStr + "\"" + str + "\"" + SEMI_STR + SPACE);
    }

    if (IsStatusFlagSet(ExprStatusType(JAM_ONLY | OUTPUT_EXPR)))
    {
        saved += MAKE_KEYWORD(EVA_MODE) + AssignStr;
        if (IsStatusFlagSet(JAM_ONLY))
        {
            saved += "JamOnly";
            if (IsStatusFlagSet(OUTPUT_EXPR))
                saved += " & Output";
            saved += "; ";
        }
        else
            saved += "Output; ";
    }

    if (miscStr.hasString() || saved.hasString())
        return (exprHead + saved + miscStr + exprTail);

    return EMPTY;
}

void Expr::
    Save(FILE* file, int, bool writeNewline) const
{
    EV_RefString str(GetSaveString(writeNewline));

    // To be compatible with the old version when nothing is written, there is
    // still just empty Expr{} syntax
    EVResource KeyWord(EV_KEYWORD);
    if (str.isEmpty())
        str = (MAKE_KEYWORD(EVA_EXPR) + SPACE + "{ }" + (writeNewline ? EOLINE : EMPTY));
    fprintf(file, "%s", str.getSafeString());
}
#endif