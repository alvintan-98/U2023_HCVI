////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <iostream>
#include <sstream>
#include <map>
#include <list>
#include "BuildGroup.h"
#include "Main.h"

#include "pstream.h"

using namespace std;

//-------------------------------------------------------------------------------
BuildGroup::BuildGroup(AppLibList &appLibs, bool reloadOnly)
{
  AppLibGroupList groups;
  {
    SharedMemory::lock shmLock;
    // get the list of ancestors of each app lib to build
    // the returned list is in the order to unload/load by dependency
    UTL_ApplicationLibrary::getAncestors(groups, appLibs);
  }
  if (Main::exitRequested())
    return;

  // only one library
  if (appLibs.size() == 1) {
    _libsToCompile.push_back(CompileLib(appLibs[0], 0));
    _libGroups.push_back(AppLibGroup(groups[0].getLibList(), 0));
    return;
  }

  // group app lists sharing the same libraries
  UTL_ApplicationLibrary::buildLibGroups(_libGroups, groups);

  if (Main::exitRequested() || reloadOnly)
    return;

  // build libraries to compile in the sequence based on dependency
  // e.g. if lib A depends on B and B depends on C, the list should be C,B,A
  buildCompileList(appLibs);
}

//-------------------------------------------------------------------------------
void BuildGroup::buildCompileList(AppLibList &appList)
{
  typedef list<int> IntList;
  IntList grpValueArr;
  map<int, CompileLib> grpValueMap;

  // find max size of lib lists
  int maxSize = 0;
  for (AppLibGroupList::iterator gItr = _libGroups.begin(); gItr != _libGroups.end(); ++gItr) {
    int size = (*gItr).getNumLibs();
    if (size > maxSize)
      maxSize = size;
  }

  // assigned weighted values to be able to sort
  int numLibs = appList.size();
  for (int idx = 0; idx < numLibs; ++idx) {
    bool found = false;
    AppLibGroupList::iterator gItr = _libGroups.begin();
    for ( ; !found && gItr != _libGroups.end(); ++gItr) {
      AppLibList &list  = (*gItr).getLibList();
      int         grpId = (*gItr).getGroupId();

      // search list of the group
      for (int listIdx = 0; listIdx < list.size(); ++listIdx) {
        UTL_ApplicationLibrary *appl = list[listIdx];
        if (appList[idx] == appl) { // found in the group
          found = true;
          int val = grpId * maxSize + listIdx;
          grpValueArr.push_back(val);
          grpValueMap.insert(make_pair(val, CompileLib(appl, grpId)));
          break;
        }
      }
    }
  }

  // sort the array
  grpValueArr.sort();

  // build compile list as sorted
  for (IntList::iterator vItr = grpValueArr.begin(); vItr != grpValueArr.end(); ++vItr)
    _libsToCompile.push_back(grpValueMap[*vItr]);
}

//------------------------------------------------------------------------------
bool BuildGroup::inCompileList(UTL_ApplicationLibrary *lib)
{
  if (_libsToCompile.empty())
    return false;

  // search if lib is in the compile list
  CompileLibList::iterator itr = _libsToCompile.begin();
  for ( ; itr != _libsToCompile.end(); ++itr) {
    UTL_ApplicationLibrary *appl((*itr).getAppLib());
    if (appl && appl == lib)
      return true;
  }
  return false;
}

//------------------------------------------------------------------------------
bool BuildGroup::dependsOnFailed(CompileLibList::iterator &cItr)
{
  if (!_libGroups[(*cItr).getGroupId()].compileFailed())
    return false;

  SharedMemory::lock shmLock;

  CompileLib &compileLib = (*cItr);
  ostringstream strm;

  // search if any of my dependsOn failed
  CompileLibList::iterator itr = _libsToCompile.begin();
  for ( ; itr < cItr; ++itr) {
    CompileLib &lib = (*itr);
    if (lib.getGroupId() == compileLib.getGroupId() && lib.compileFailed() &&
        compileLib.getAppLib()->isDependsOn(lib.getAppLib()))
      strm << " '" << lib.getAppLib()->getLibraryName() << "'";
  }

  if (!strm.str().empty()) {
    compileLib.setFail();
    cout << " \n Error : Cannot build Application Library "
         << compileLib.getAppLib()->getLibraryName()
         << " due to failed DependsOnLibrary" << strm.str() << endl;
    return true;
  }

  return false;
}

//------------------------------------------------------------------------------
namespace
{
    struct ProcessApplibBuild
    {
        void operator()(std::string const & cmd) const
        {
            // Read in up to 1024 bytes at a time from the combined stdout+stderr
            // Output it to std::cout and strm until EOF is seen

            // We do the redirect of stderr to stdout (2>&1) so that we can guarantee things
            // get printed to std::cout in the right order. Maybe we don't actually need to output the stdout
            // stuff to the customer, but that's what we do today.

            // Sleep to not eat CPU

            // This is non-blocking so we can also check for exit (ie. test tool tells us to stop) and force a kill.

            redi::ipstream child(cmd + " 2>&1", redi::pstreams::pstdout);

            char buf[1024];
            std::stringstream strm;
            std::streamsize n;
            bool sawEOF = false;
            while (!sawEOF)
            {
                if (!sawEOF)
                {
                    while ((n = child.out().readsome(buf, sizeof(buf))) > 0)
                    {
                        std::cout.write(buf, n).flush();
                        strm.write(buf, n);
                    }
                    if (child.eof())
                    {
                        sawEOF = true;
                    }
                }
                usleep(100000);
                // If we got an exit requested, send a sigterm to the child
                // This will be sent until we see EOF from stdout.
                // Sometimes gmake -j N can take a few kills to stop.
                if (Main::exitRequested())
                    child.rdbuf()->kill();
            }
            strm.flush();

            // Search errors from the command output out of the strm
            std::vector<std::string> failedLibs = LTXC::AppLibBuilder::GetFailedLibraries(strm.str());
            for (auto itr = failedLibs.begin(); itr != failedLibs.end(); ++itr) {
                auto it = map.find(*itr);
                if (it != map.end())
                {
                    CompileLib & compileLib = *(it->second);
                    compileLib.setFail();
                    groups[compileLib.getGroupId()].setFail();
                }
            }
            // AppLibBuilder calls this multiple times with different targets (clean, compile, etc)
            // If we're exiting, let the caller know so they don't call anymore.
            if (Main::exitRequested())
              throw LTXC::AppLibBuilder::BuildExitRequested();
        }
        AppLibGroupList & groups;
        std::map<std::string, CompileLib *> const & map;
    };
}

void BuildGroup::compileLibraries(const char *cflags, bool isForce, const std::string& mountPoint)
{
    // Data to pass to Build which goes and does the actual build
    std::vector<LTXC::AppLibBuilder::LibraryData> libData;

    // This map will contain the list of libraries to consider building
    // If the user specified a list of libraries on the command line, we
    // will only build them even if they have other dependencies
    // It'll refer back to the CompileLib which is used for marking failures
    std::map<std::string, CompileLib *> librariesToConsider;

    {
        // generateLibraryCommand requires shmem
        // None of this should take very long, so lock shmem until we've called 
        // all the generateLibraryCommand's we need to.
        SharedMemory::lock shmLock;

        for (auto it = _libsToCompile.begin(); it != _libsToCompile.end(); ++it)
        {
            CompileLib & compileLib = *it;
            UTL_ApplicationLibrary const * appLib(compileLib.getAppLib());
            if (!appLib)
                continue;

            // if any of my dependsOn lib failed, don't consider this library for building
            // and output an error message
            if (dependsOnFailed(it))
            {
                it = _libsToCompile.erase(it);
                continue;
            }

            librariesToConsider.insert(std::make_pair(appLib->getLibraryName(), &compileLib));
        }

        // Now iterate the libraries and build up the LibraryData from it.
        // This will contain names, cmds, and dependencies needed to build a top level Makefile.
        // We also generate the makefile as well. generateLibraryCommand on
        // UTL_ApplicationLibrary will do this for us.
        for (auto it = _libsToCompile.begin(); it != _libsToCompile.end(); ++it)
        {
            CompileLib const & compileLib = *it;
            UTL_ApplicationLibrary * appLib = compileLib.getAppLib();
            if (!appLib)
                continue;

            LTXC::AppLibBuilder::LibraryData data {};
            const char* mount_point = (!mountPoint.empty() ? mountPoint.c_str() : NULL);
            
            data.name = appLib->getLibraryName();
            data.baseCmd = appLib->generateLibraryCommand( cflags, NULL, "$(MAKE)", false, mount_point );

            // There's some weird logic to support read-only libraries that TI used to do
            // We'll keep supporting it for now.
            if (data.baseCmd == "skip")
            {
                _libGroups[compileLib.getGroupId()].setSkip(appLib);
                continue;
            }

            int numDepends = appLib->getNumDependsOnAppl();
            data.dependencies.reserve(numDepends);

            for(int jt = 0; jt < numDepends; ++jt)
            {
                auto * dep = appLib->getDependsOnAppl(jt);
                if (!dep)
                    continue;
                
                // Only consider dependencies that we plan to build
                std::string name = dep->getLibraryName();
                if (librariesToConsider.count(name) == 0)
                    continue;

                data.dependencies.push_back(std::move(name));
            }
            libData.push_back(std::move(data));
        }
    }

    // Now we try to build everything:

    ProcessApplibBuild builder { _libGroups, librariesToConsider };
    LTXC::AppLibBuilder::Build(libData, isForce, builder);
}

//------------------------------------------------------------------------------
void BuildGroup::reloadLibraries()
{
  // for each group unload all then load all libs in the group
  for (AppLibGroupList::iterator itr = _libGroups.begin(); itr != _libGroups.end(); ++itr) {
    if (Main::exitRequested())
      return;

    // skip if some libraries fail to compile
    if ((*itr).compileFailed())
      continue;

    // get app libraries of the group
    AppLibList &appLibs = (*itr).getLibList();
    cout << " \n";

    // check if the first one doesn't need reload because compile is skipped
    UTL_ApplicationLibrary *skip = (*itr).getSkip();
    if (skip && skip != appLibs[0])
      skip = 0;

    // if lib A depends on B and B depends on C and C is recompiled
    // unload A, B, C and load C, B, A in that order

    SharedMemory::lock shmLock;

    // unload libraries from the last one i.e. from the furthest ancestor
    AppLibList::reverse_iterator rAppItr = appLibs.rbegin();
    for ( ; rAppItr != appLibs.rend(); ++rAppItr) {
      if (*rAppItr == skip)
        continue;

      if (!(*rAppItr)->unloadLibrary(!inCompileList(*rAppItr), true)) {
        // utlrt not responding within time limit
        cout << " Error : Fail to unload library" << endl;
        return;
      }
    }

    // load libraries from the first one i.e. from myself
    AppLibList::iterator appItr = appLibs.begin();
    for ( ; appItr != appLibs.end(); ++appItr) {
      if (*appItr == skip)
        continue;

      bool timeout;
      if (!(*appItr)->loadLibrary(0, !inCompileList(*appItr), true, &timeout)) {
        cout << " Error : Fail to load library" << endl;
        if (timeout) // utlrt not responding within time limit
          return;
        break;
      }
    }
  }
}


//-------------------------------------------------------------------------------
CompileLib::CompileLib() : _appl(0), _groupId(-1), _fail(false)
{
}

CompileLib::CompileLib(UTL_ApplicationLibrary *appl, int groupId)
                : _appl(appl), _groupId(groupId), _fail(false)
{
}

CompileLib::CompileLib(const CompileLib &clib)
                : _appl(clib._appl), _groupId(clib._groupId), _fail(clib._fail)
{
}

CompileLib &CompileLib::operator=(const CompileLib &clib)
{
  if (&clib != this) {
    _appl    = clib._appl;
    _groupId = clib._groupId;
    _fail    = clib._fail;
  }
  return *this;
}
