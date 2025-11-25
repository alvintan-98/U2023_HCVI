////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.hxx"
// #include "CodedString.hxx"
#include <UTL_ApplicationLibrary.h>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/ApplicationLibrary.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetApplicationLibrary function (which takes a ApplicationLibrary BaseSymbol object as input and
// outputs a ProgramData::ApplicationLibrary object) with the central dispatcher.
std::shared_ptr<ProgramData::ApplicationLibrary> GetApplicationLibrary(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerApplicationLibrary(EV_APPL_LIB, GetApplicationLibrary);
}


bool convert(ProgramData::ApplicationLibrary_LibraryType libType)
{
    switch (libType)
    {
    case ProgramData::ApplicationLibrary_LibraryType::Optimized: return true; break;
    case ProgramData::ApplicationLibrary_LibraryType::Debug: return false; break;
    }
    throw runtime_error(string(__FUNCTION__) + " unknown enum type");
    return false;
}

void BaseSymbolLoadVisitor::visit(const ProgramData::ApplicationLibrary& programDataAppLib)
{
    if (object->GetType() != EV_APPL_LIB)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UTL_ApplicationLibrary* appLib = static_cast<UTL_ApplicationLibrary*>(object);

    if (appLib == nullptr || appLib->IsLoaded())
        return;

    appLib->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataAppLib, appLib);

    if (programDataAppLib.name)
    {
        if (programDataAppLib.libraryType)
            appLib->setLibType(convert(*programDataAppLib.libraryType));

        if (programDataAppLib.name)
            appLib->setLibraryName(programDataAppLib.name->c_str());

        if (programDataAppLib.libraryPath)
            appLib->setLibraryPath(programDataAppLib.libraryPath->c_str());

        if (programDataAppLib.buildPath)
            appLib->setBuildPath(programDataAppLib.buildPath->c_str());

        for (auto&& includePath : programDataAppLib.includePaths)
            if (includePath)
                appLib->addIncludePath(includePath->c_str());

        for (auto&& linkerPath : programDataAppLib.linkerPaths)
            if (linkerPath)
                appLib->addLinkerPath(linkerPath->c_str());

        for (auto&& includeFile : programDataAppLib.includeFiles)
            if (includeFile)
                appLib->addIncludeFile(includeFile->c_str());

        for (auto&& linkerFlag : programDataAppLib.linkerFlags)
            if (linkerFlag)
                appLib->addLinkerFlag(linkerFlag->c_str());

        // these are the files and compiler flags for the ApplicationLibrary->Source level
        for (auto&& sourceFile : programDataAppLib.sourceFiles)
        {
            if (!sourceFile || !sourceFile->file) continue;
            appLib->begSrcField();
            appLib->addSourceFile(sourceFile->file->c_str());
            for (auto&& cFlag : sourceFile->compilerFlags)
                if (cFlag)
                    appLib->addCompilerFlag(cFlag->c_str());
            appLib->endSrcField();
        }

        // these are the compiler flags on the ApplicationLibrary level
        for (auto&& cFlag : programDataAppLib.compilerFlags)
            if (cFlag)
                appLib->addCompilerFlag(cFlag->c_str());

        for (auto&& dependsOn : programDataAppLib.dependsOn)
            if (dependsOn && dependsOn->name)
                appLib->addDependsOnName(dependsOn->name->c_str());

        for (auto&& dependsOnUnso : programDataAppLib.dependsOnUnso)
            if (dependsOnUnso)
                appLib->addDependsOnNameUnso(dependsOnUnso->c_str());
    }
}

std::shared_ptr<ProgramData::ApplicationLibrary> GetApplicationLibrary(const BaseSymbol* object)
{
    tr_check_shm_sem_c                               CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::ApplicationLibrary> rval = std::shared_ptr<ProgramData::ApplicationLibrary>(new ProgramData::ApplicationLibrary());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_APPL_LIB)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    // Add custom code here
    const UTL_ApplicationLibrary* appLib = static_cast<const UTL_ApplicationLibrary*>(object);

    rval->libraryType = const_cast<UTL_ApplicationLibrary*>(appLib)->isLibraryTypeOptimized()
                            ? ProgramData::ApplicationLibrary_LibraryType::Optimized
                            : ProgramData::ApplicationLibrary_LibraryType::Debug;

    rval->libraryPath = const_cast<UTL_ApplicationLibrary*>(appLib)->getLibraryPath();

    rval->buildPath = const_cast<UTL_ApplicationLibrary*>(appLib)->getBuildPath();

    int numIncludePaths = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumIncludePaths();
    for (int ii = 0; ii < numIncludePaths; ++ii)
        rval->includePaths.push_back(const_cast<UTL_ApplicationLibrary*>(appLib)->getIncludePath(ii));

    int numLinkers = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumLinkerPaths();
    for (int ii = 0; ii < numLinkers; ++ii)
        rval->linkerPaths.push_back(const_cast<UTL_ApplicationLibrary*>(appLib)->getLinkerPath(ii));

    int numIncludeFiles = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumIncludeFiles();
    for (int ii = 0; ii < numIncludeFiles; ++ii)
        rval->includeFiles.push_back(const_cast<UTL_ApplicationLibrary*>(appLib)->getIncludeFile(ii));

    int numLinkerFlags = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumLinkerFlags();
    for (int ii = 0; ii < numLinkerFlags; ++ii)
        rval->linkerFlags.push_back(const_cast<UTL_ApplicationLibrary*>(appLib)->getLinkerFlag(ii));

    int numCompilerFlags = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumCompilerFlags();
    for (int ii = 0; ii < numCompilerFlags; ++ii)
        rval->compilerFlags.push_back(const_cast<UTL_ApplicationLibrary*>(appLib)->getCompilerFlag(ii));

    int numSourceFiles = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumSourceFiles();
    for (int ii = 0; ii < numSourceFiles; ++ii)
    {
        ProgramData::ApplicationLibrary_SourceFile sFile = ProgramData::ApplicationLibrary_SourceFile();
        sFile.file                                      = const_cast<UTL_ApplicationLibrary*>(appLib)->getSourceFileString(ii);

        auto numSourceFlags = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumCompilerFlagsOfSource(ii);
        for (int jj = 0; jj < numSourceFlags; ++jj)
            sFile.compilerFlags.push_back(const_cast<UTL_ApplicationLibrary*>(appLib)->getCompilerFlagOfSource(ii, jj));

        rval->sourceFiles.push_back(sFile);
    }

    int numDependsOn = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumDependsOnAppl();
    for (int ii = 0; ii < numDependsOn; ++ii)
    {
        ProgramData::ApplicationLibrary_Reference dependsOn = ProgramData::ApplicationLibrary_Reference();
        dependsOn.name                                     = const_cast<UTL_ApplicationLibrary*>(appLib)->getDependsOnAppl(ii)->getLibraryName();

        rval->dependsOn.push_back(dependsOn);
    }

    int numDependsOnUnso = const_cast<UTL_ApplicationLibrary*>(appLib)->getNumDependsOnUnso();
    for (int ii = 0; ii < numDependsOnUnso; ++ii)
    {
        rval->dependsOnUnso.push_back(const_cast<UTL_ApplicationLibrary*>(appLib)->getDependsOnUnso(ii));
    }

    return rval;
}
#ifdef LEGACY_ASCII
boolean EVA_ApplicationLibrary::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
    if (GetShmAddr() != NULL)
        return TRUE;

    if (GetName() != NULL)
    {
        UTL_ApplicationLibrary* appLib = (UTL_ApplicationLibrary*)TR_FindSymbol(GetName(), GetObjType());
        if (appLib == NULL)
            return FALSE;

        appLib->setLibType(_lib_type);
        appLib->setLibraryName(getLibraryName().c_str());
        appLib->setLibraryPath(getLibraryPath().c_str());
        appLib->setBuildPath(_build_path.c_str());

        for (auto item : getIncludePaths())
            appLib->addIncludePath(item.c_str());

        for (auto item : _linker_path)
            appLib->addLinkerPath(item.c_str());

        for (auto item : getIncludeFiles())
            appLib->addIncludeFile(item.c_str());

        for (auto item : _linker_flag)
            appLib->addLinkerFlag(item.c_str());

        for (auto item : getSourceFiles())
        {
            appLib->begSrcField();
            appLib->addSourceFile(item.file.c_str());
            for (auto flag : item.compilerFlags)
                appLib->addCompilerFlag(flag.c_str());
            appLib->endSrcField();
        }
        // these are compiler flags that aren't specific to a file
        for (auto item : _compiler_flag)
            appLib->addCompilerFlag(item.c_str());

        for (auto item : _depends_on)
            appLib->addDependsOnName(item.c_str());

        for (auto item : _depends_on_unso)
            appLib->addDependsOnNameUnso(item.c_str());

        SetShmAddr(appLib);
    }
    return TRUE;
}

void UTL_ApplicationLibrary::Save__vtl(FILE* the_file, int the_indent)
{
    if ((the_file == NULL) && (Status_NeedSave() == FALSE))
        return;

    EVResource KeyWord(EV_KEYWORD);

    fprintf(the_file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS(getLibraryName()));

    const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
        CodedString buf;
        fprintf(the_file, "%s%s = \"%s\";\n",
                EV_NS(Indent(the_indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString((char*)comment)));
    }
    // this is to match indentation in DLLApplSave.cxx
    EV_String   str(the_indent + 1, "   ");
    const char* indent = str.getSafeString();

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf(the_file, "%s%s = %s;\n", indent, EV_NS(MAKE_KEYWORD(UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    // if path is changed by Save As, relative linker paths need update
    // other paths are ok since source/binary files will be copied to the new directory
    const char* path = GetAioPathName();
    my_application.updateLinkerPath(path ? path : GetAIODefaultPath());

    my_application.save(the_file, the_indent, false);

    int numDependsOn = getNumDependsOnAppl();
    for (int idx = 0; idx < numDependsOn; ++idx)
    {
        UTL_ApplicationLibrary* appl = my_dependsOnAppl[idx].dref();
        if (appl)
            fprintf(the_file, "%s%s = %s;\n", indent,
                    EV_NS(MAKE_KEYWORD(EVA_DEPENDSON_LIB)),
                    EV_NS(appl->GetName()));
    }

    int numDependsOnUnso = getNumDependsOnUnso();
    for (int idx = 0; idx < numDependsOnUnso; ++idx)
    {
        const char* filename = my_dependsOnUnso[idx].dref();
        if (filename)
            fprintf(the_file, "%s%s = \"%s\";\n", indent,
                    EV_NS(MAKE_KEYWORD(EVA_DEPENDSON_LIB)), filename);
    }

    fprintf(the_file, "}\n");
} // UTL_ApplicationLibrary::Save__vtl */
#endif
