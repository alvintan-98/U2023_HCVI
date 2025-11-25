////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "Arguments.h"
#include "Main.h"

using namespace std;

//-------------------------------------------------------------------------------
Arguments::Arguments(int argc, char **argv) : _patSetupName(0),
                                              _patSetup(0),
                                              _force(false),
                                              _error(false)
{
  _progName = argv[0];

  if (Main::debug()) {
    cout << "patBuilder Arguments:" << endl;
    for (int cnt = 1; cnt < argc; ++cnt)
      cout << cnt << ": " << argv[cnt] << endl;
  }

  for (int cnt = 1; cnt < argc; ++cnt) {
    if (strlen(argv[cnt]) == 0) // empty
      continue;
    if (strcmp(argv[cnt], "-force") == 0)
      _force = true;
    else if (strcmp(argv[cnt], "-patsetup") == 0 && cnt + 1 < argc)
      _patSetupName = argv[++cnt];
    else if (strspn(argv[cnt], "0123456789") == strlen(argv[cnt])) // if number
      _rows.push_back(atoi(argv[cnt]));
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
  cerr << endl << "Usage: " << _progName << "-patsetup PatSetup-name"
       << " [-force] [row-numbers]" << endl
       << " -patsetup   : PatSetup name" << endl
       << " -force      : force compilation" << endl
       << " row-numbers : PatternList row numbers to build" << endl
       << " if no row number is specified build all rows in PatSetup" << endl;
}

//-------------------------------------------------------------------------------
bool Arguments::validate()
{
  if (_error)
    return false;

  if (!_patSetupName) {
    cerr << _progName << ": Missing PatSetup" << endl;
    return false;
  }

  SharedMemory::lock shmLock;

  // find patSetup
  BaseSymbol *obj = TR_FindSymbol(_patSetupName, EV_PAT_SETUP);
  if (!obj) {
    cerr << _progName << ": Undefined PatSetup '" << _patSetupName << "'" << endl;
    return false;
  }

  _patSetup = static_cast<EVO_PatSetup *>(obj);
  if (_rows.empty()) { // add all rows if no row number is specified
    int numRows = _patSetup->GetNumPatternListRows();
    for (int idx = 0; idx < numRows; ++idx)
      if (_patSetup->GetPatternListRowObject(idx))
        _rows.push_back(idx);
  }
  else { // check if row numbers are valid
    for (IntArr::iterator itr = _rows.begin(); itr != _rows.end(); ++itr)
      if (!_patSetup->GetPatternListRowObject(*itr)) {
        cerr << _progName << ": Invalid PatternList row number '" << *itr << "'" << endl;
        return false;
      }
  }

  if (Main::debug()) {
    cout << "patBuilder Row List:" << endl;
    for (IntArr::iterator itr = _rows.begin(); itr != _rows.end(); ++itr)
      cout << " " << (*itr);
    cout << endl;
  }

  return (!_rows.empty());
}

