////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <string>
#include "Arguments.h"

//-------------------------------------------------------------------------------
// class BuildPat
//-------------------------------------------------------------------------------
class BuildPat
{
public:
  BuildPat(EVO_PatSetup &patSetup, const IntArr &rows, bool force, const char *upc);
  ~BuildPat() {}

  static const char *findUpc();

  void buildPatterns() const;

private:
  enum CompileResult { None = 0, Fail = 1, Resync = 2, NoCompile = 4 };

  // disallow implicitly generated methods
  BuildPat(const BuildPat &);
  BuildPat &operator=(const BuildPat &);

  CompileResult build(int &cur, int mainRow, int subRow = -1) const;

  EVO_PatSetup    &_patSetup;
  const IntArr    &_rows;
  bool             _force;
  int              _total;
  IntArr           _subRowCnts; // # of subrows per row
  std::string      _una;
  std::string      _dfltPath;
  std::string      _upc;
};
