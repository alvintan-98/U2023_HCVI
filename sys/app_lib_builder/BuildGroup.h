////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef APPBLD_BUILDGROUP_H
#define APPBLD_BUILDGROUP_H

#include "UTL_ApplicationLibrary.h"

class CompileLib;

//-------------------------------------------------------------------------------
// class BuildGroup
//-------------------------------------------------------------------------------
class BuildGroup
{
public:
  BuildGroup(AppLibList &appLibs, bool reloadOnly);
  ~BuildGroup() {}

  void compileLibraries(const char *cflags, bool isForce, const std::string& mountPoint);
  void reloadLibraries();

private:
  typedef std::vector<CompileLib> CompileLibList;

  // disallow implicitly generated methods
  BuildGroup();
  BuildGroup(const BuildGroup &);
  BuildGroup &operator=(const BuildGroup &);

  void buildCompileList(AppLibList &appList);
  bool inCompileList(UTL_ApplicationLibrary *lib);
  bool dependsOnFailed(CompileLibList::iterator &cItr);


  CompileLibList  _libsToCompile; // application libraries to compile in order
  AppLibGroupList _libGroups;     // libraries to unload/load in groups
                                  // unload from the end and load from the begin
};

//-------------------------------------------------------------------------------
// class CompileLib
//-------------------------------------------------------------------------------
class CompileLib
{
public:
  CompileLib();
  CompileLib(UTL_ApplicationLibrary *appl, int groupId);
  CompileLib(const CompileLib &clib);
  ~CompileLib() {}

  CompileLib &operator=(const CompileLib &clib);

  UTL_ApplicationLibrary *getAppLib() const     { return _appl; }
  int                     getGroupId() const    { return _groupId; }
  bool                    compileFailed() const { return _fail; }

  void setFail() { _fail = true; }

private:
  UTL_ApplicationLibrary *_appl;
  int                     _groupId; // group it belongs to
  bool                    _fail;    // fail  to compile
};

#endif
