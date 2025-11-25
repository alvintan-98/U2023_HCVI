////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef APPBLD_ARGUMETNS_H
#define APPBLD_ARGUMETNS_H

#include <vector>

class UTL_ApplicationLibrary;
typedef std::vector<UTL_ApplicationLibrary *> AppLibList;

//-------------------------------------------------------------------------------
// class Arguments
//-------------------------------------------------------------------------------
class Arguments
{
public:
  Arguments(int argc, char **argv);
  ~Arguments() {}

  const char *getProgName() const  { return _progName; }
  const char *getCFlags() const    { return _cflags; }
  bool        isForce() const      { return _force; }
  bool        isReloadOnly() const { return _reloadOnly; }
  AppLibList &getAppLibs()         { return _appLibs; }

  void usage() const;
  bool validateAppLibNames();

private:
  typedef std::vector<const char *> AppNameList;

  // disallow implicitly generated methods
  Arguments(const Arguments &);
  Arguments &operator=(const Arguments &);

  const char *_progName; // prog name
  const char *_cflags;   // additional compile flags
  bool        _force;    // force to recompile
  AppNameList _appNames; // app lib names to build
  AppLibList  _appLibs;  // app lib objects to build
  bool        _error;
  bool        _reloadOnly; // reload libraries without compiling
};

#endif
