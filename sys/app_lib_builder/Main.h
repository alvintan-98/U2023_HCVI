////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef APPBLD_MAIN_H
#define APPBLD_MAIN_H

#include "ev_enum.hxx"

//-------------------------------------------------------------------------------
// class Main
//-------------------------------------------------------------------------------
class Main
{
public:
  enum ExitType { GoodExit, CrashExit, TermExit };

  static EV_TESTPROGSTATE saveState()     { return _saveState; }
  static int              exitSignal()    { return _exitSig; }
  static bool             exitRequested() { return _exitRequest != GoodExit; }
  static bool             isCrash()       { return _exitRequest == CrashExit; }
  static bool             debug()         { return _debug; }

  static void saveState(EV_TESTPROGSTATE state) { _saveState = state; }
  static void setExitRequest(ExitType type, int sig)
              { _exitRequest = type; _exitSig = sig; }

private:
  Main(); // diallowed

  static ExitType         _exitRequest;
  static int              _exitSig;
  static EV_TESTPROGSTATE _saveState;
  static bool             _debug;
};

#endif
