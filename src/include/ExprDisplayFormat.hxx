//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprDisplayFormat.hxx
// Created: Sep 23, 2005
// Description:
//

#ifndef EXPRDISPLAYFORMAT_HXX
#define EXPRDISPLAYFORMAT_HXX

#include <primitives.h>
#include <BaseSharedObject.hxx>
#include <sm_chrptr.hxx>
#include <array_typedefs.hxx>

// diana, 9/6/2005
// This new class is meant to encapsulate all aspects of user definable, user
// configurable expression display formats. This includes the units that should be
// displayed, the engineering prefix and precision with which to format the value,
// and configurable graphical elements such as cell color. 
//
// A word about the display units... the display units work as follows:
// 1. If the user enters a unit that is recognized by expressions, then the resolution
//    of the expression's type must be equivalent to the type entered by the user, 
//    e.g. AR (amps times ohms) is equivalent to V (volts). The user's version of the 
//    units will of course be used for display purposes. This is the simple case.
// 
// 2. If the user enters a unit that is NOT recognized by expressions, then any
//    expression type will be accepted as the input for this expression. But
//    internally, its type will be set to be a unit-less SCALAR and all other
//    references to this expression will enforce standard type restrictions as a
//    SCALAR. Combination of this expression with others that require a different
//    type will require the user to cast one expression or the other for type
//    compatibility.
//
// Note EvEngPrefix is an enum defined in primitives.h - I put it there because I
// want it to be an argument to the new version of feng, called f2eng.
//
class ExprDisplayFormat : public BaseSharedObject
{
public:
  enum StatusFlags {
    FORMAT_PROPAGATABLE = 0x1,  // display format is permitted to be propagated into me
    FORMAT_PROPAGATED   = 0x2   // display format was propagated from parent expr
  };

  
  ExprDisplayFormat();
  ExprDisplayFormat(const ExprDisplayFormat &fmt) : BaseSharedObject() { *this = fmt; }
  ~ExprDisplayFormat();

  // operator= copies the cell attribute controls (the flags are never copied)
  // to override that behavior, call Copy
  ExprDisplayFormat& operator=(const ExprDisplayFormat &fmt)
  { Copy(fmt); return *this; }

  // note that the flags are never copied
  void Copy(const ExprDisplayFormat &fmt);

  
  bool HasUnits() const { return !units.IsNull(); }
  
  const char* GetUnits() const { return units.dref(); }
  void SetUnits(const char* u);

  double GetScale() const { return scale; }
  void   SetScale(double val);
  
  bool IsPropagated() const { return IsStatusFlagSet(FORMAT_PROPAGATED); }
  void SetPropagated(bool prop)
  { prop ? SetStatusFlag(FORMAT_PROPAGATED) : ResetStatusFlag(FORMAT_PROPAGATED); }
  
  bool IsPropagatable() const { return IsStatusFlagSet(FORMAT_PROPAGATABLE); }
  void SetPropagatable(bool prop)
  { prop ? SetStatusFlag(FORMAT_PROPAGATABLE) : ResetStatusFlag(FORMAT_PROPAGATABLE); }
  
  void PropagateFormat(const ExprDisplayFormat &format);
  void ClearPropagatedFormat(bool clearPropagatable);
  
  void Print(EV_String &valStr, double value, const char* actualUnit,
             EvEngPrefix defPrefix = EV_DEFAULT_PREFIX) const;
  double GetPrintValue(double value) const;

  void Clear();

  void DebugDump(FILE *fout, int indent = 0) const;

  static bool IsWhiteSpace(const char *);

private:
  sm_chrptr units; // user specified display unit
  double    scale; // user specified scale to mutiply
  unsigned  flags;

  bool IsStatusFlagSet(StatusFlags f) const;
  void ResetStatusFlag(StatusFlags f);
  void SetStatusFlag(StatusFlags f);
};

#endif
