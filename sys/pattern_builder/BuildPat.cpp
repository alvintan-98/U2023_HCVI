////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include "BuildPat.h"
#include "Main.h"
#include "filestuff.h"

using namespace std;

namespace {
  const char *CompileTime    = "Compile Time =";
  int         CompileTimeLen = strlen(CompileTime);
}

//-------------------------------------------------------------------------------
BuildPat::BuildPat(EVO_PatSetup &patSetup, const IntArr &rows, bool force, const char *upc)
               : _patSetup(patSetup), _rows(rows), _force(force), _total(0), _upc(upc)
{
  SharedMemory::lock shmLock;

  // get una file
  _una = GetAIODefaultFullFilename();

  // get the default path to resolve the relative path
  const char *loadFile = patSetup.GetAioLoadFromFile();
  _dfltPath = (loadFile && *loadFile ? dir_part(loadFile) : GetAIODefaultPath());

  // get total # of rows to build
  int size = _rows.size();
  _subRowCnts.resize(size, 0);
  for (int idx = 0; idx < size; ++idx) {
    if (Main::exitRequested())
      return;

    int numSubRows = _patSetup.GetNumPatternListSubRows(_rows[idx]);
    if (numSubRows > 0) {
      _total += numSubRows;
      _subRowCnts[idx] = numSubRows;
    }
    else
      ++_total;
  }
}

//-------------------------------------------------------------------------------
const char *BuildPat::findUpc()
{
  const char *upc = tr_find_file(getenv("PATH"), "upc");
  if (!upc)
    cout << "\nError: Cannot find upc from PATH" << endl;

  return upc;
}

//-------------------------------------------------------------------------------
void BuildPat::buildPatterns() const
{
  // build each pattern
  int cnt = 0;
  int size = _rows.size();
  for (int idx = 0; idx < size; ++idx) {
    if (Main::exitRequested())
      return;

    int rowIdx     = _rows[idx];
    int numSubRows = _subRowCnts[idx];

    // compile pattern
    CompileResult result = None;
    if (numSubRows > 0) {
      for (int sub = 0; sub < numSubRows; ++sub) {
        if (Main::exitRequested())
          return;
        result = static_cast<CompileResult>(result | build(cnt, rowIdx, sub));
      }
    }
    else
      result = build(cnt, rowIdx);

    if (Main::exitRequested())
      return;

    // resync if recompiled successfully
    if (result == Resync) {
      SharedMemory::lock shmLock;
      // SPR 158743
      //cout << "Marking for reload " << _patSetup.GetPatternListRowObjectName(rowIdx)
      cout << "Marking for revert " << _patSetup.GetPatternListRowObjectName(rowIdx)
           << " ..." << endl;
      cout << (_patSetup.ResyncPattern(rowIdx) ?
      //         "Marked for reload successfully" : "Error: Failed to mark") << endl;
                "Marked for revert successfully" : "Error: Failed to mark") << endl;
    }
  }
}

//------------------------------------------------------------------------------
BuildPat::CompileResult BuildPat::build(int &cur, int mainRow, int subRow) const
{
  // notify progress
  _patSetup.NotifyBuildProgress(++cur, _total);

  // get the file info
  CompileResult res = Fail;
  const char *filename = 0;
  const char *srcPath  = 0;
  const char *binPath  = 0;
  std::string objectPath;
  objectPath = _dfltPath;

  {
    SharedMemory::lock shmLock;
    filename = _patSetup.GetPatternListRowSourceFile(mainRow, subRow);
    bool inherited = _patSetup.PatternListRowIsInherited(mainRow);
    if (inherited == true) {
        const char *parentPatSetupName = _patSetup.PatternListRowGetInheritedParent(mainRow);
        BaseSymbol *obj = TR_FindSymbol(parentPatSetupName, EV_PAT_SETUP);
        if (obj != NULL) {
            EVO_PatSetup* parentPatSetup = static_cast<EVO_PatSetup *>(obj);
            const char *loadFile = parentPatSetup->GetAioLoadFromFile();
            objectPath = (loadFile && *loadFile ? dir_part(loadFile) : GetAIODefaultPath());
        }
    }
    srcPath  = _patSetup.GetPatternListRowSourcePath(mainRow, subRow);
    binPath  = _patSetup.GetPatternListRowBinaryPath(mainRow, subRow);
  }
  if (!filename)
    return res;

  if (!srcPath || !binPath) {
    SharedMemory::lock shmLock;
    const char *name = _patSetup.GetPatternListRowObjectName(mainRow);
    cout << "\nError: No " <<  (!srcPath ? "source" : "binary") << " file path defined for ";
    if (name && *name)
      cout << name << endl;
    else
      cout << "mainRow=" << mainRow << " subRow=" << subRow << endl;
    return res;
  }

  // resolve relative paths
  const char *src = ResolveObjectFile("", srcPath, true,  objectPath.c_str());
  const char *bin = ResolveObjectFile("", binPath, false, objectPath.c_str());

  if (!src) {
    cout << "\nError: Cannot resolve source file path " << srcPath << endl;
    return res;
  }

  if (!bin) {
    cout << "\nError: Cannot resolve binary file path " << binPath << endl;
    return res;
  }

  // build the command to compile
  ostringstream strm;
  strm << _upc;
  if (_force) strm << " -f"; // append force option
  strm << " -I " << _una << " -sp " << src << " -bp " << bin << " "
       << filename << PatternLV::GetSrcExtS();

  // output the command to tool
  cout << endl << strm.str() << endl;

  // to get both stdout & stderr
  strm << " 2>& 1";

  // open pipe to run upc
  FILE *file = popen(strm.str().c_str(), "r");
  if (!file) {
    cout << "\nError: Cannot popen to run " << strm.str() << endl;
    return res;
  }

  // redirect output to tool
  res = NoCompile;
  char buf[1024];
  while (fgets(buf, 1024, file)) {
    cout << buf;
    if (strncmp(buf, CompileTime, CompileTimeLen) == 0) // compiled successfully
      res = Resync;
    else if (res != Resync)
      res = Fail;
  }
  pclose(file);

  return res;
}
