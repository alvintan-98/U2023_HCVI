////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// The EV_RuntimeParamCheck class is to replace three ETIC parameter checking
// functions with UTL_ErrorLog functions in Unison. It is created to support
// Margin and Plot objects.
//
// The ETICs allow parameter checking to suppress errors to the user but
// latch them into a flag that the Plot and Margin can test. This is done so
// these utilities can quietly bypass a point that violates the constraints.
//
// In Unsion, all types of errors are suppressed when requested.
// Usage 1) When errors are reported by UTL_ReportError()
//    ErrorCheckFlag = true : Errors are processed normally.
//    ErrorCheckFlag = false: Errors are not processed and just set ErrorCheckFail to true.
//    It is expected ErrorCheckFlag is set to false before test and reset to true
//    after test during Margin and Plot.
// Usage 2) ErrorCheckFail is set regardless of ErrorCheckFlag
//    See an example in /vobs/src/4gl/oint/hwoint/hwoint.cxx.
//    It initializes ErrorCheckFail to false at the start of Execute() and
//    set to to true if there's any parameter error. Margin and Plot checks
//    ErrorCheckFail after Execute() is done. This is same behavior as ETIC.
//
////////////////////////////////////////////////////////////////////////////////
#ifndef EVRUNTIMEPARAMCHECK_HXX
#define EVRUNTIMEPARAMCHECK_HXX

#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"

class EV_RuntimeParamCheck
{
public:
  static void SetCheckFlag(bool set) {
      UTL_ErrorLog::instance()->SuppressErrorDisplay(!set);
  }

  static void SetCheckFail(bool set) {
      UTL_ErrorLog::instance()->SetInternalError(set);
  }

  static bool GetCheckFail() {
    return UTL_ErrorLog::instance()->GetInternalError();
  }

private:
  EV_RuntimeParamCheck(); // not allowed
};

#endif
