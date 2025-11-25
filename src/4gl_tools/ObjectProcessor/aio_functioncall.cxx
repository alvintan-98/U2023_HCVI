////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      aio_functioncall.cxx
// Created:     Monday March 10, 2008
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/10/08       Initial implementation, diana_UTL_119293
//
////////////////////////////////////////////////////////////////////////////////

// #include "aio.tab.h"
// #include "aio_functioncall.hxx"
// #include "CodedString.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/FunctionCall.h"
#include "program_data/TestGroup.h"
#include "include/UTL_FunctionCall.h"
#include "include/TestProg.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;
void LoadArgument(const ProgramData::TestGroup_ExecArgument& argument, UTL_TMBaseExec* execObj, EV_String& errorString); // In utest.cxx

// Register the GetFunctionCall function (which takes a FunctionCall BaseSymbol object as input and
// outputs a ProgramData::FunctionCall object) with the central dispatcher.
std::shared_ptr<ProgramData::FunctionCall> GetFunctionCall(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerFunctionCall(EV_FUNCTION_CALL, GetFunctionCall);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::FunctionCall& programDataObject)
{
    if (object->GetType() != EV_FUNCTION_CALL)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UTL_FunctionCall* functioncall = static_cast<UTL_FunctionCall*>(object);

    if (functioncall == nullptr)
        return;

    functioncall->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, functioncall);

    if (programDataObject.wrapCells)
        functioncall->TurnWrappingOn();

    if (programDataObject.function && !EV_CURTP->GetLoadWithNoBinaries())
    {
        EV_String errorString;
        errorString.sprintf("Failure loading function %s into FunctionCall %s:\n",
                            programDataObject.function->c_str(), functioncall->GetName());

        // the false says to not make the cell matrix
        // we don't need it unless this function call is opened in a tool
        bool success = functioncall->PutFuncDescriptor(programDataObject.function->c_str(), false);
        if (success)
        {
            for (auto argument : programDataObject.arguments)
            {
                if (argument)
                {
                    LoadArgument(*argument, functioncall->GetExecObject().dref(), errorString);
                }
                else
                {
                    // if we don't find the function, then treat the load as failed
                    // note that if we fail to find an arg, the func and the rest of the args are
                    // still ok and that's part of the error message, but not a failure to load
                    errorString.concatSprintf("function named %s not found\n", programDataObject.function->c_str());
                }
            }
        }
        if (!success)
            tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, errorString.getString());
    }
}

std::shared_ptr<ProgramData::FunctionCall> GetFunctionCall(const BaseSymbol* object)
{
    tr_check_shm_sem_c                         CheckShm(__FILE__, __LINE__);

    // if the LoadWithNoBinaries flag is set, just return the original object
    if (EV_CURTP->GetLoadWithNoBinaries())
        return static_pointer_cast<ProgramData::FunctionCall>(AsciiIOObjectRegistry::instance().getBaseObject(object));
        
    std::shared_ptr<ProgramData::FunctionCall> rval = std::shared_ptr<ProgramData::FunctionCall>(new ProgramData::FunctionCall());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_FUNCTION_CALL)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UTL_FunctionCall* functioncall = static_cast<const UTL_FunctionCall*>(object);

    // wrapping is off by default, so only need to save this if it is on
    if (functioncall->WrappingIsOn())
        rval->wrapCells = true;

    if (functioncall->GetFuncDescriptor())
    {
        rval->function = functioncall->GetFunctionName();
        int numArgs    = functioncall->GetNumParams();
        for (int pIndex = 0; pIndex < numArgs; pIndex++)
        {
            ProgramData::TestGroup_ExecArgument argument;
            if (functioncall->ParamIsExpr(pIndex))
            {
                argument.argumentName = functioncall->GetParamName(pIndex);
                Expr* argExpr         = functioncall->GetParam(pIndex);
                if (argExpr && !argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                    argument.argumentCell = GetExpression(argExpr);
            }
            else if (functioncall->ParamIsArray(pIndex))
            {
                ProgramData::TestGroup_ArrayOfGroup arrayOfGroup;

                // find the end of the group
                int groupEndIndex = pIndex;
                for (int inGroup = pIndex + 1; functioncall->ParamIsArray(inGroup) && inGroup < numArgs; inGroup++)
                    groupEndIndex = inGroup;

                // output the names of all of the arrays in this group
                for (int idxInGroup = pIndex; idxInGroup <= groupEndIndex; idxInGroup++)
                    arrayOfGroup.arrayOfs.push_back(functioncall->GetParamName(idxInGroup));

                // the arrays cannot be different lengths, so get the length from the first
                int numElems = functioncall->GetParamArrayLen(pIndex);

                for (int rowElem = 0; rowElem < numElems; rowElem++)
                {
                    ProgramData::TestGroup_ArrayOfGroupRow arrayOfGroupRow;

                    // Add tagname here...
                    const char* tagname     = functioncall->GetArrayOfGroupTagName(pIndex, rowElem);
                    arrayOfGroupRow.tagName = tagname;

                    for (int indInGroup = pIndex; indInGroup <= groupEndIndex; indInGroup++)
                    {
                        ProgramData::TestGroup_ArrayOfGroupRowElement arrayOfGroupRowElement;
                        Expr*                                         argExpr = functioncall->GetParam(indInGroup, rowElem);
                        // if this elements is system defaulted, don't do anything
                        if (!argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                        {
                            arrayOfGroupRowElement.name       = functioncall->GetParamName(indInGroup);
                            arrayOfGroupRowElement.expression = GetExpression(argExpr);
                        }
                        arrayOfGroupRow.elements.push_back(arrayOfGroupRowElement);
                    }
                    arrayOfGroup.rows.push_back(arrayOfGroupRow);
                }

                // skip our loop iterator over the params saved in the group
                pIndex                = groupEndIndex;
                argument.arrayOfGroup = arrayOfGroup;
            }
            rval->arguments.push_back(argument);
        }
    }
    return rval;
}
//------------------------------------------------------------------------------
#ifdef LEGACY_ASCII
boolean UNA_FunctionCall::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

  UTL_FunctionCall* functioncall_ptr = NULL;
    if (GetName())
    {
    UTL_FunctionCall* obj = (UTL_FunctionCall*)TR_FindSymbol(GetName(), GetObjType());
        if (obj == NULL)
            return FALSE;

    boolean request = FALSE;
    boolean overlay = FALSE;
    InternalObjectValue* iov = ObjectProcess::RequestOverlay(obj, request, overlay);
        if (request && overlay)
        {
      obj->Destruct(TRUE);
            obj = new (BASE_SHMINFO) UTL_FunctionCall(GetName());
            if (iov)
                iov->set_internal_value(obj);
    } // if request overlay and do overlay

        if (iov)
            delete iov;
    obj->ResetOverlay();
        if (obj->IsLoaded())
            return TRUE;
    obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
    functioncall_ptr = obj;
  } // if the object has name
  else
        functioncall_ptr = new (BASE_SHMINFO) UTL_FunctionCall();

  SetShmAddr(functioncall_ptr);

    if (GetAioPath())
        functioncall_ptr->PutAioPathName(GetAioPath());
    if (GetAioFile())
        functioncall_ptr->PutAioFileName(GetAioFile());

  CodedString buf;
  if (GetComment())
    functioncall_ptr->PutComment(buf.GetDecodeString((char*)GetComment()));


  if (GetFlavorFilter())
    functioncall_ptr->PutFlavorFilter((const char*)GetFlavorFilter());

  functioncall_ptr->SetUserPrivacy(GetPrivacy());

  boolean load_status = TRUE;

  if (wrapCells)
    functioncall_ptr->TurnWrappingOn();

    if (funcName && funcName[0] && !EV_CURTP->GetLoadWithNoBinaries())
    {
        EV_String errorString;
        errorString.sprintf("Failure loading function %s into FunctionCall %s:\n", funcName, GetName());
    
    // the false says to not make the cell matrix
    // we don't need it unless this function call is opened in a tool
    bool success = functioncall_ptr->PutFuncDescriptor(funcName, false);
        if (success)
        {
            for (int ii = 0; ii <= args.get_last(); ii++)
            {
        bool argLoaded = args[ii]->Load(functioncall_ptr->execObject.dref(), 
                                        errorString);

        // if an arg does not load, go ahead and try to load the rest, 
        // but mark overall success as failed
        if (!argLoaded)
          success = false;
      }
    }
        else
        {
      // if we don't find the function, then treat the load as failed
      // note that if we fail to find an arg, the func and the rest of the args are
      // still ok and that's part of the error message, but not a failure to load
      load_status = FALSE;
      errorString.concatSprintf("function named %s not found\n", funcName);
    }

    if (!success)
            tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR",
			0, __FILE__, __LINE__, errorString.getString());
  }
  
  return load_status;

  return true;
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void UTL_FunctionCall::Save__vtl(FILE* file, int indent)
{

  if ((file == NULL) && (Status_NeedSave() == FALSE))
    return;

  EVResource KeyWord(EV_KEYWORD);

  fprintf(file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())),
          EV_NS(GetName()));

  const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
    CodedString buf;
    fprintf(file, "%s%s = \"%s\";\n",
            EV_NS(Indent(indent)),
            EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
            EV_NS(buf.GetEncodeString((char*)comment)));
  }

  if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (file, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

  // wrapping is off by default, so only need to save this if it is on
  if (wrapArgs)
        fprintf(file, "%s%s = %s;\n", Indent(indent + 1), MAKE_KEYWORD(EVA_WRAP_CELLS),
            MAKE_BOOL_STR((true)));

    if (GetFuncDescriptor())
    {
        fprintf(file, "%s%s = %s;\n", Indent(indent + 1), MAKE_KEYWORD(EVA_FUNCTION),
            GetFunctionName());
    int numArgs = GetNumParams();
        for (int pIndex = 0; pIndex < numArgs; pIndex++)
        {
            if (ParamIsExpr(pIndex))
            {
                Expr* argExpr = GetParam(pIndex);
                if (argExpr && !argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                {
                    fprintf(file, "%s%s = ", Indent(indent + 1), GetParamName(pIndex));
                    argExpr->Save(file, 0);
                }
            }
            else if (ParamIsArray(pIndex))
            {
                // find the end of the group
                int groupEndIndex = pIndex;
                for (int inGroup = pIndex + 1; ParamIsArray(inGroup) && inGroup < numArgs; inGroup++)
                    groupEndIndex = inGroup;

                fprintf(file, "%s%s {\n", Indent(indent + 1), MAKE_KEYWORD(EVA_ARRAY_OF_GROUP));

                // output the names of all of the arrays in this group
                for (int idxInGroup = pIndex; idxInGroup <= groupEndIndex; idxInGroup++)
                {
                    fprintf(file, "%s%s = %s;\n", Indent(indent + 2), MAKE_KEYWORD(EVA_ARRAY_OF),
                  GetParamName(idxInGroup));
        }

        // the arrays cannot be different lengths, so get the length from the first
        int numElems = GetParamArrayLen(pIndex);
                for (int rowElem = 0; rowElem < numElems; rowElem++)
                {
                    // Add tagname here...
                    const char* tagname = GetArrayOfGroupTagName(pIndex, rowElem);
                    fprintf(file, "%s%s %s {\n", Indent(indent + 2), MAKE_KEYWORD(EVA_ROW),
                     tagname ? tagname : "");
                    for (int indInGroup = pIndex; indInGroup <= groupEndIndex; indInGroup++)
                    {
                        Expr* argExpr = GetParam(indInGroup, rowElem);
                        // if this elements is system defaulted, don't do anything
                        if (!argExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                        {
                            fprintf(file, "%s%s = ", Indent(indent + 3), GetParamName(indInGroup));
                            argExpr->Save(file, 0);
                        }
                    }
                    fprintf(file, "%s}\n", Indent(indent + 2));
                }

                fprintf(file, "%s}\n", Indent(indent + 1));

                // skip our loop iterator over the params saved in the group
                pIndex = groupEndIndex;
            }
        }
    }
    // TODO: Figure out how to save function call when loaded with no binaries
    // This will affect PETool
    //   else if (EV_CURTP->GetLoadWithNoBinaries()) // copy from ascii string if loaded without .un.so
    //       copyFromAscii(this, file, Indent(indent+1));

  fprintf(file, "}\n");
}
#endif