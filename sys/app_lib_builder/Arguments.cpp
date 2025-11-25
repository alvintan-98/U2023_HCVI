////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "Arguments.h"
#include "Main.h"
#include "UTL_ApplicationLibrary.h"

using namespace std;

//-------------------------------------------------------------------------------
Arguments::Arguments(int argc, char **argv)
        : _cflags(0), _force(false), _error(false), _reloadOnly(false)
{
  _progName = argv[0];

  if (Main::debug()) {
    cout << "appLibBuiler Arguments:" << endl;
    for (int cnt = 1; cnt < argc; ++cnt)
      cout << cnt << ": " << argv[cnt] << endl;
  }

  for (int cnt = 1; cnt < argc; ++cnt) {
    if (strlen(argv[cnt]) == 0) // empty
      continue;
    if (strcmp(argv[cnt], "-force") == 0)
      _force = true;
    else if (strcmp(argv[cnt], "-cflags") == 0 && cnt + 1 < argc)
      _cflags = argv[++cnt];
    else if (strcmp(argv[cnt], "-reload") == 0)
      _reloadOnly = true;
    else if (argv[cnt][0] != '-')
      _appNames.push_back(argv[cnt]);
    else {
      _error = true;
      cerr << _progName << ": Invalid argument '" << argv[cnt] << "'" << endl;
      usage();
      return;
    }
  }
}

//-------------------------------------------------------------------------------
void Arguments::usage() const
{
  cerr << endl << "Usage: " << _progName
       << " [-force | -cflags \"compile-flags\" | -reload] [applib-names]" << endl
       << " -force : force compilation" << endl
       << " -cflags \"compile-flags\" : add additional compile flags" << endl
       << " -reload : reload libraries without compiling" << endl
       << " applib-names : application library names to build or reload" << endl
       << " if no application library name is specified build or reload "
          "all application libraries" << endl;
}

//-------------------------------------------------------------------------------
bool Arguments::validateAppLibNames()
{
  if (_error)
    return false;

  SharedMemory::lock shmLock;

  // validate given names
  for (AppNameList::iterator itr = _appNames.begin(); itr != _appNames.end(); ++itr) {
    BaseSymbol *obj = TR_FindSymbol(*itr, EV_APPL_LIB);
    if (obj)
      _appLibs.push_back((UTL_ApplicationLibrary *)obj);
    else {
      cerr << _progName << ": Undefined ApplicationLibrary '" << *itr << "'" << endl;
      return false;
    }
  }

  // get all application library objects
  int maxObject = 1024;
  BaseSymbol *objects[maxObject];
  int numAppLib = EV_GetObjectPtrList(objects, maxObject, EV_APPL_LIB, NULL, TRUE);

  // check if any old .unso.so file is loaded to relink for .un.so files
  if (!_appLibs.empty()) {
    for (int idx = 0; idx < numAppLib; ++idx) {
      UTL_ApplicationLibrary *appl = (UTL_ApplicationLibrary *)objects[idx];
      if (appl && appl->oldLibFileLoaded()) {
        // add to the list if not added yet
        bool found = false;
        for (AppLibList::iterator itr = _appLibs.begin(); itr != _appLibs.end(); ++itr) {
          if (*itr == appl) {
            found = true;
            break;
          }
        }
        if (!found)
          _appLibs.push_back(appl);
      }
    }
  }

  // add all libraries if no name is specified
  if (_appLibs.empty()) {
    for (int idx = 0; idx < numAppLib; ++idx) {
      UTL_ApplicationLibrary *appl = ((UTL_ApplicationLibrary *)objects[idx]);
      if (appl && (_force || appl->needCompilation() || _reloadOnly && appl->needReloading()))
        _appLibs.push_back(appl);
    }
  }

  if (Main::debug()) {
    cout << "appLibBuiler Library List:" << endl;
    for (AppLibList::iterator itr = _appLibs.begin(); itr != _appLibs.end(); ++itr)
      cout << " " << (*itr)->getLibraryName();
    cout << endl;
  }

  return (!_appLibs.empty());
}

