////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <vector>
#include "PatSetup.hxx"

typedef std::vector<int> IntArr;

//-------------------------------------------------------------------------------
// class Arguments
//-------------------------------------------------------------------------------
class Arguments
{
public:
  Arguments(int argc, char **argv);
  ~Arguments() {}

  const char    *getProgName() const { return _progName; }
  EVO_PatSetup  *getPatSetup() const { return _patSetup; }
  bool           isForce() const     { return _force; }
  const IntArr  &getRows() const     { return _rows; }

  void usage() const;
  bool validate();

private:
  typedef std::vector<const char *> PatNames;

  // disallow implicitly generated methods
  Arguments(const Arguments &);
  Arguments &operator=(const Arguments &);

  const char   *_progName;     // prog name
  const char   *_patSetupName; // PatSetup name
  EVO_PatSetup *_patSetup;
  bool          _force;        // force to recompile
  IntArr        _rows;         // PatternList row numbers to build
  bool          _error;
};
