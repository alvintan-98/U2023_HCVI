////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      CompileMethod.cxx
// Created:     Aug 08, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/08/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <sys/stat.h>
#include <queue>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <CompileMethod.hxx>
#include <MakefileModification.hxx>
#include <MethodCompiler.hxx>
#include <boost/utility/string_view.hpp>
#include "EV_TesterName.hxx"

using namespace std;

extern EV_TesterName* gtester;


// GLOBAL VARIABLE DECLARATION *************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS IMPLEMENTATION ********************************************************
CompiledStatus::CompiledStatus(const EV_RefString& the_path)
    : my_path(the_path)
    , my_applications(PointerKeeper<EV_DLLAppl>::NO_DELETE)
    , my_evso(EVSOKeeper::NO_DELETE)
{
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
CompiledStatus::~CompiledStatus(void)
{
}

//------------------------------------------------------------------------------
int CompiledStatus::add(const EVSOStatus* the_status)
{
    if (the_status == NULL)
        return -1;
    int pos = my_evso.add_pointer_address((EVSOStatus*)the_status);
    my_applications.add_pointer_address((EV_DLLAppl*)the_status->application(), true);
    return pos;
}

//------------------------------------------------------------------------------
bool CompiledStatus::updateMakefile(bool        the_debug_flags,
                                    const char* the_tester,
                                    bool        the_compile,
                                    bool        saveTmpFile)
{
    bool update = false;

    ApplKeeper appl(ApplKeeper::NO_DELETE, "APPLICATIONS", my_applications.get_last() + 1);
    for (int ii = 0; ii < num_evsoStatus(); ++ii)
        if (my_evso[ii] && my_evso[ii]->application())
            if (!(EVSOStatus::isAllTgtError(my_evso[ii]->get_error()) || my_evso[ii]->get_error() == EVSOStatus::NoRequest || my_evso[ii]->get_error() == EVSOStatus::AppLibDepErr || my_evso[ii]->get_error() == EVSOStatus::SkipCmpl))
                appl.add_pointer_address((EV_DLLAppl*)my_evso[ii]->application());

    EV_RefString ltx(gtester->GetArchPath().c_str());
    EV_RefString ltxPath = CompileUnderSystem::CurrentSystem().archNameReplacement(ltx);

    if (appl.get_pointer_address(0))
    {
        update = appl.get_pointer_address(0)->writeMakefile(ltxPath, "", saveTmpFile);

        if (update)
            my_makefilePath = appl.get_pointer_address(0)->whereToBuildIntoPath(true, NULL, false);
    }

    return update;
}

//------------------------------------------------------------------------------
bool CompiledStatus::update_error(EVSOStatus::ErrorType the_err)
{
    for (int ii = 0; ii < num_evsoStatus(); ii++)
        my_evso[ii]->change_status(the_err);
    return true;
}

//------------------------------------------------------------------------------
EVSOStatus* CompiledStatus::verifyApplDependsOnNames(EVSOStatus::ErrorType& err, char* msg)
{
    MethodCompiler* mc = MethodCompiler::instance();

    for (int idx = 0; idx < num_evsoStatus(); ++idx)
    {
        // skip if not requested
        EVSOStatus* status = my_evso[idx];
        if (status->get_error() == EVSOStatus::NoRequest)
            continue;

        const EV_DLLAppl* appl = status->application();
        if (!appl)
            continue;

        // check application library
        unsigned int numNames = appl->getNumDependsOnNames();
        for (unsigned int num = 0; num < numNames; ++num)
        {
            const char*       name = appl->getDependsOnName(num);
            const EV_DLLAppl* dep  = mc->findAppLib(name);
            if (!dep)
            { // error
                err = status->change_status(EVSOStatus::AppLibDepErr);
                sprintf(msg, "Undefined or failed DependsOnLibrary '%s'", name);
                return status;
            }
        }

        // check unso files
        unsigned int numUnso = appl->getNumDependsOnNamesUnso();
        for (unsigned int num = 0; num < numUnso; ++num)
        {
            const char* unsoFile = appl->getDependsOnNameUnso(num);
            if (mc->getFromSrchPath(unsoFile, appl).isEmpty())
            { // error
                err = status->change_status(EVSOStatus::AppLibDepErr);
                mc->getSrchLibError(unsoFile, msg);
                return status;
            }
        }
    }

    return 0;
}

//------------------------------------------------------------------------------
EVSOStatus* CompiledStatus::verifyApplCircularDep(EVSOStatus::ErrorType& err, char* msg)
{
    MethodCompiler* mc = MethodCompiler::instance();

    for (int idx = 0; idx < num_evsoStatus(); ++idx)
    {
        // skip if status already has error or not requested
        EVSOStatus* status = my_evso[idx];
        if (status && (status->get_error() == EVSOStatus::AppLibDepErr || status->get_error() == EVSOStatus::NoRequest))
            continue;

        const EV_DLLAppl* appl = status->application();
        if (!appl)
            continue;

        // verify and add application libraries
        unsigned int num, numNames = appl->getNumDependsOnNames();
        for (num = 0; num < numNames; ++num)
        {
            const char* name = appl->getDependsOnName(num);
            EV_DLLAppl* dep  = mc->findAppLib(name);
            if (!dep)
                continue;

            // check if depends on has error
            CompiledStatus* compile   = mc->findCompiledStatus(dep);
            EVSOStatus*     depStatus = compile->my_evso[0];
            if (depStatus && depStatus->get_error() == EVSOStatus::AppLibDepErr)
            {
                err = status->change_status(EVSOStatus::AppLibDepErr);
                sprintf(msg, "Failed DependsOnLibrary '%s'", dep->getLibraryName());
                return status;
            }

            if (isCircularDependsOn(dep, appl))
            { // error
                err = status->change_status(EVSOStatus::AppLibDepErr);
                sprintf(msg, "Circular dependency: '%s' and '%s' depend on each other",
                        appl->getLibraryName(), dep->getLibraryName());
                return status;
            }

            // add to the depentdent array of application libs
            my_applDependsOn.add_pointer_address(dep, true);
        }

        // verify and add unso files
        unsigned int numUnso = appl->getNumDependsOnNamesUnso();
        for (num = 0; num < numUnso; ++num)
        {
            // add to the depentdent array of unso files if found
            const char* unsoFile = appl->getDependsOnNameUnso(num);
            if (!mc->getFromSrchPath(unsoFile, appl).isEmpty())
                my_unsoDependsOn.push_back(unsoFile);
        }
    }

    return 0;
}

//------------------------------------------------------------------------------
bool CompiledStatus::searchApplDependsOn(vector<CompiledStatus*>& compArr) const
{
    int numDedependsOn = numApplDependsOn();
    for (int num = 0; num < numDedependsOn; ++num)
    {
        const EV_DLLAppl* dep = applDependsOn(num);
        int               idx = 0;
        for (; idx < compArr.size(); ++idx)
        {
            // get the 1st one since should have only one status for application lib
            if (dep == compArr[idx]->my_evso[0]->application())
                break;
        }
        if (idx == compArr.size()) // not found
            return false;
    }
    return true;
}

//------------------------------------------------------------------------------
EVSOStatus* CompiledStatus::setApplDependsOnInfo(bool                   forceCompile,
                                                 EVSOStatus::ErrorType& err, char* msg)
{
    // get the 1st one since should have only one status for application lib
    EV_DLLAppl* appl = const_cast<EV_DLLAppl*>(my_evso[0]->application());
    if (!appl)
        return 0;

    // clear arrays first
    appl->clearDependsOnNames();
    appl->clearDependsOnIncPaths();

    if (numApplDependsOn() < 1 && my_unsoDependsOn.size() < 1) // no depends on
        return 0;

    MethodCompiler* mc = MethodCompiler::instance();

    // add depends on application lib fullpath names
    int numDependsOn = numApplDependsOn();
    for (int num = 0; num < numDependsOn; ++num)
    {
        const EV_DLLAppl* dep = applDependsOn(num);
        if (dep)
        {
            // if dependent failed to compile
            EVSOStatus* status = mc->findCompiledStatus(dep)->my_evso[0];
            if (status)
            {
                EVSOStatus::ErrorType type = status->errResult();
                if (type >= EVSOStatus::NoMakefile && type != EVSOStatus::SkipCmpl)
                {
                    err = my_evso[0]->change_status(EVSOStatus::AppLibDepFail);
                    sprintf(msg, "  Unable to build due to failed DependsOnLibrary '%s'",
                            dep->getLibraryName());
                    return my_evso[0];
                }
            }

            appl->addDependsOnName(dep->getLibraryNameFullname().getSafeString());
        }
    }

    // add depends on unso fullpath files
    for (StringArr::iterator itr = my_unsoDependsOn.begin();
         itr != my_unsoDependsOn.end(); ++itr)
    {
        if (*itr)
            appl->addDependsOnName(mc->getFromSrchPath(*itr, appl));
    }

    // set depends on include paths
    setDependsOnIncPaths(appl);

    // check if any depends on's header file is changed
    if (!forceCompile && isHeaderFileDirty(appl))
        appl->setDirty(Appl_Recompile);

    return 0;
}

//------------------------------------------------------------------------------
void CompiledStatus::setDependsOnIncPaths(EV_DLLAppl* root) const
{
    MethodCompiler* mc = MethodCompiler::instance();

    // add depends on application lib include paths
    if (numApplDependsOn() > 0)
    {
        // breath-first traverse
        queue<const EV_DLLAppl*> depQueue;

        depQueue.push(root);
        while (!depQueue.empty())
        {
            const EV_DLLAppl* appl = depQueue.front();

            // add include path
            if (appl != root)
            {
                int numIncPaths = appl->getNumIncludePaths();
                for (int num = 0; num < numIncPaths; ++num)
                    root->addDependsOnIncPath(appl->getIncludePathFullname(num));
            }

            // add depends on to the queue
            const CompiledStatus* compile      = (appl == root ? this : mc->findCompiledStatus(appl));
            int                   numDependsOn = compile->numApplDependsOn();
            for (int idx = 0; idx < numDependsOn; ++idx)
            {
                const EV_DLLAppl* dep = compile->applDependsOn(idx);
                if (dep)
                    depQueue.push(dep);
            }

            depQueue.pop(); // remove front
        }
    }

    // add the include paths of all search paths
    if (my_unsoDependsOn.size() > 0)
    {
        DLLSrchPath& srchPath = mc->srchPath();
        int          numLibs  = srchPath.numFoundLibs();
        for (int idx = 0; idx < numLibs; ++idx)
        {
            EV_RefString path, libNamePath;
            if (srchPath.getFoundIncPaths(idx, EV_DLLAppl::PREFIX, EV_DLLAppl::EXTENSION,
                                          path, libNamePath))
            {
                if (path.hasString())
                    root->addDependsOnIncPath(path);
                if (libNamePath.hasString())
                    root->addDependsOnIncPath(libNamePath);
            }
        }
    }
}

//------------------------------------------------------------------------------
bool CompiledStatus::isHeaderFileDirty(EV_DLLAppl* root) const
{
    struct stat tmpStat;
    if (numApplDependsOn() < 1 || stat(root->getLibraryNameFullname().getSafeString(), &tmpStat) < 0)
        return false;

    MethodCompiler* mc      = MethodCompiler::instance();
    time_t          libTime = tmpStat.st_mtime;

    // breath-first traverse
    queue<const EV_DLLAppl*> depQueue;

    depQueue.push(root);
    while (!depQueue.empty())
    {
        const EV_DLLAppl* appl = depQueue.front();

        // compare the header file timestamp with the lib
        if (appl != root)
        {
            for (unsigned int hdr = 0; hdr < appl->getNumIncludeFiles(); ++hdr)
            {
                EV_RefString file(appl->getIncludeFileFullname(hdr));
                if (stat(file, &tmpStat) >= 0 && tmpStat.st_mtime > libTime)
                    return true;
            }
        }

        // add depends on to the queue
        const CompiledStatus* compile      = (appl == root ? this : mc->findCompiledStatus(appl));
        int                   numDependsOn = compile->numApplDependsOn();
        for (int idx = 0; idx < numDependsOn; ++idx)
        {
            const EV_DLLAppl* dep = compile->applDependsOn(idx);
            if (dep)
                depQueue.push(dep);
        }

        depQueue.pop(); // remove front
    }

    return false;
}

//------------------------------------------------------------------------------
bool CompiledStatus::isCircularDependsOn(const EV_DLLAppl* appl, const EV_DLLAppl* target) const
{
    if (appl == target)
        return true;

    MethodCompiler* mc       = MethodCompiler::instance();
    unsigned int    numNames = appl->getNumDependsOnNames();
    for (unsigned int num = 0; num < numNames; ++num)
    {
        const char*       name = appl->getDependsOnName(num);
        const EV_DLLAppl* dep  = mc->findAppLib(name);
        if (dep && isCircularDependsOn(dep, target))
            return true;
    }

    return false;
}

//==============================================================================
