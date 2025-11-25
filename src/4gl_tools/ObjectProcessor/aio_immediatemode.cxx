////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
// #include "aio_immediatemode.hxx"

// #include "CodedString.hxx"

#include <UTL_ImmediateMode.h>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/ImmediateMode.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetImmediateMode function (which takes a ImmediateMode BaseSymbol object as input and
// outputs a ProgramData::ImmediateMode object) with the central dispatcher.
std::shared_ptr<ProgramData::ImmediateMode> GetImmediateMode(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerImmediateMode(EV_IMM_MODE, GetImmediateMode);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::ImmediateMode& programDataObject)
{
    if (object->GetType() != EV_IMM_MODE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UTL_ImmediateMode* immediateMode = static_cast<UTL_ImmediateMode*>(object);

    if (immediateMode == nullptr)
        return;

    object->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, object);

    if (programDataObject.buildPath)
        immediateMode->setBuildPath(programDataObject.buildPath->c_str());

    if (programDataObject.filePath)
        immediateMode->setImmediateFilePath(programDataObject.filePath->c_str());

    for (auto includePathField : programDataObject.includePaths)
        if (includePathField)
            immediateMode->addIncludePath(includePathField->c_str());

    for (auto libraryPathField : programDataObject.libraryPaths)
        if (libraryPathField)
            immediateMode->addLinkerPath(libraryPathField->c_str());

    for (auto linkerFlagField : programDataObject.linkerFlags)
        if (linkerFlagField)
            immediateMode->addLinkerFlag(linkerFlagField->c_str());

    for (auto compilerFlagField : programDataObject.compilerFlags)
        if (compilerFlagField && compilerFlagField->rfind("-m32", 0) != 0 && compilerFlagField->rfind("-m64", 0) != 0)
            immediateMode->addCompilerFlag(compilerFlagField->c_str());
}

std::shared_ptr<ProgramData::ImmediateMode> GetImmediateMode(const BaseSymbol* object)
{
    tr_check_shm_sem_c                          CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::ImmediateMode> rval = std::shared_ptr<ProgramData::ImmediateMode>(new ProgramData::ImmediateMode());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_IMM_MODE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UTL_ImmediateMode* immediateMode = static_cast<const UTL_ImmediateMode*>(object);

    int numPaths = immediateMode->getNumIncludePaths();
    for (unsigned idx = 0; idx < numPaths; idx++)
        rval->includePaths.push_back(immediateMode->getIncludePath(idx));

    numPaths = immediateMode->getNumLinkerPaths();
    for (unsigned idx = 0; idx < numPaths; idx++)
        rval->libraryPaths.push_back(immediateMode->getLinkerPath(idx));

    int numFlags = immediateMode->getNumCompilerFlags();
    for (unsigned idx = 0; idx < numFlags; idx++)
    {
        const char* compilerFlag = immediateMode->getCompilerFlag(idx);
        if ((strncmp(compilerFlag, "-m32", 4) == 0) || (strncmp(compilerFlag, "-m64", 4) == 0))
            continue;
        rval->compilerFlags.push_back(compilerFlag);
    }

    numFlags = immediateMode->getNumLinkerFlags();
    for (unsigned idx = 0; idx < numFlags; idx++)
        rval->linkerFlags.push_back(immediateMode->getLinkerFlag(idx));

    rval->buildPath = immediateMode->getBuildPath();
    rval->filePath  = immediateMode->getImmediateFilePath();

    return rval;
}

//------------------------------------------------------------------------------
#ifdef LEGACY_ASCII
boolean UNA_ImmediateMode::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

   UTL_ImmediateMode* immediatemode_ptr = NULL;
    if (GetName())
    {
        UTL_ImmediateMode* an_obj = (UTL_ImmediateMode*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

      boolean request = FALSE;
      boolean overlay = FALSE;
      InternalObjectValue* iov
         = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
         an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) UTL_ImmediateMode(GetName());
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
      immediatemode_ptr = an_obj;
   } // if the object has name
   else
        immediatemode_ptr = new (BASE_SHMINFO) UTL_ImmediateMode();

   EV_ASSERT2(immediatemode_ptr, "Unable to create %s, %s",
              EV_NS(ev_GetAsciiTypeStr(GetObjType())),
              EV_NS(GetName()));
   SetShmAddr(immediatemode_ptr);

   // Implement on the loading of the rest of member data.
   // Please revise the above on the creation

   CodedString buf;
    if (GetComment())
        immediatemode_ptr->PutComment(buf.GetDecodeString(GetComment()));

    if (GetBuildPath())
        immediatemode_ptr->setBuildPath(GetBuildPath());

    if (GetFilePath())
        immediatemode_ptr->setImmediateFilePath(GetFilePath());

   // phase 2 load
    for (int path = 0; path < NumIncludePaths(); path++)
   {
        const char* ptrPath = GetIncludePath(path);
       if (ptrPath)
       {
           immediatemode_ptr->addIncludePath(ptrPath);
       }
   }
   
    for (int path = 0; path < NumLibraryPaths(); path++)
   {
        const char* ptrPath = GetLibraryPath(path);
       if (ptrPath)
       {
           immediatemode_ptr->addLinkerPath(ptrPath);
       }
   }
   
    for (int flag = 0; flag < NumLinkerFlags(); flag++)
   {
        const char* ptrFlag = GetLinkerFlag(flag);
       if (ptrFlag)
       {
           immediatemode_ptr->addLinkerFlag(ptrFlag);
       }
   }

    for (int flag = 0; flag < NumCompilerFlags(); flag++)
   {
        const char* ptrFlag = GetCompilerFlag(flag);
       if ((ptrFlag) && ((strncmp(ptrFlag, "-m32", 4) != 0) && (strncmp(ptrFlag, "-m64", 4) != 0)))
       {
           immediatemode_ptr->addCompilerFlag(ptrFlag);
       }
   }


   return TRUE;
}

void UTL_ImmediateMode::Save__vtl(FILE* file, int indent)
{

   if (!file || Status_NeedSave() == FALSE || isTemporary())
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
              EV_NS(buf.GetEncodeString(comment)));
   }
    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (file, "%s%s = %s;\n", EV_NS(Indent (indent + 1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

   // Implement what to be saved with this object
   // Save include paths
   int numPaths = getNumIncludePaths();
   for (unsigned idx = 0; idx < numPaths; idx++)
   {
      fprintf(file, "%s%s = \"%s\";\n",
              EV_NS(Indent(indent + 1)),
              EV_NS(MAKE_KEYWORD(EVA_INCLUDE_PATH)),
              EV_NS(getIncludePath(idx)));
   }

   // Save library paths
   numPaths = getNumLinkerPaths();
   for (unsigned idx = 0; idx < numPaths; idx++)
   {
      fprintf(file, "%s%s = \"%s\";\n",
              EV_NS(Indent(indent + 1)),
              EV_NS(MAKE_KEYWORD(EVA_LINKER_PATH)),
              EV_NS(getLinkerPath(idx)));
   }

   int numFlags = getNumCompilerFlags();
   for (unsigned idx = 0; idx < numFlags; idx++)
   {
        if ((strncmp(getCompilerFlag(idx), "-m32", 4) != 0) && (strncmp(getCompilerFlag(idx), "-m64", 4) != 0))
      {
         fprintf(file, "%s%s = \"%s\";\n",
                 EV_NS(Indent(indent + 1)),
                 EV_NS(MAKE_KEYWORD(EVA_COMPILER_FLAGS)),
                 EV_NS(getCompilerFlag(idx)));
      }
   }

   numFlags = getNumLinkerFlags();
   for (unsigned idx = 0; idx < numFlags; idx++)
   {
      fprintf(file, "%s%s = \"%s\";\n",
              EV_NS(Indent(indent + 1)),
              EV_NS(MAKE_KEYWORD(EVA_LINKER_FLAGS)),
              EV_NS(getLinkerFlag(idx)));
   }

   {
       // Save build path
       fprintf(file, "%s%s = \"%s\";\n",
               EV_NS(Indent(indent + 1)),
               EV_NS(MAKE_KEYWORD(EVA_BUILD_PATH)),
               EV_NS(getBuildPath()));
   }

   {
       // Save source file path
       fprintf(file, "%s%s = \"%s\";\n",
               EV_NS(Indent(indent + 1)),
               EV_NS(MAKE_KEYWORD(EVA_SOURCE)),
               EV_NS(getImmediateFilePath()));
   }

   fprintf(file, "}\n");
}
#endif