//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprDisplayFormat.cxx
// Created: Sep 23, 2005
// Description:
//

#include <ExprDisplayFormat.hxx>
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include <ctype.h>

//////////////////////////////////////////////////////////////////////////////////
//
//   class ExprDisplayFormat
//
//////////////////////////////////////////////////////////////////////////////////
ExprDisplayFormat::ExprDisplayFormat()
  : units(), scale(0.0), flags(0)
{
}

ExprDisplayFormat::~ExprDisplayFormat()
{
  units.free();
}




bool ExprDisplayFormat::IsWhiteSpace(const char *str)
{
  bool allWhite = true;
  for (const char *c = str; c != NULL  &&  *c != '\0'; c++)
    if (!isspace(*c)) {
      allWhite = false;
      break;
    }

  return allWhite;
}


void ExprDisplayFormat::SetUnits(const char* u)
{
  if (u == NULL  ||  IsWhiteSpace(u)) {
    units.free();
    SetPropagated(false);
  }
  else
    units.strcpy(u, BASE_SHMINFO);
}

void ExprDisplayFormat::SetScale(double val)
{
  scale = val;
  SetPropagated(false);
}

bool ExprDisplayFormat::IsStatusFlagSet(StatusFlags f) const
{
  // I don't know what the compiler will do if I do a bit operation on two different
  // sized values - so take the compiler out of the loop
  unsigned tempFlags = flags;
  
  return ((f & tempFlags) != 0);
}


void ExprDisplayFormat::ResetStatusFlag(StatusFlags f)
{
  // I don't know what the compiler will do if I do a bit operation on two different
  // sized values - so take the compiler out of the loop
  unsigned tempFlags = flags;
  tempFlags = tempFlags & ~f;
  flags = tempFlags;
}


void ExprDisplayFormat::SetStatusFlag(StatusFlags f)
{
  // I don't know what the compiler will do if I do a bit operation on two different
  // sized values - so take the compiler out of the loop
  unsigned tempFlags = flags;
  tempFlags |= f;
  flags = tempFlags;
}


void ExprDisplayFormat::PropagateFormat(const ExprDisplayFormat &format)
{
  // if the given format has no user format, then this is a clear
  if (!format.HasUnits()) {
    if (IsPropagated()) ClearPropagatedFormat(false);
  }
  
  // don't propagate if we are not allowed to have formats propagated to us
  // or if our units are locked or if we have a non-propagated format set already
  else if (IsPropagatable()  &&
           !(HasUnits()  &&  !IsPropagated())) {
    SetUnits(format.GetUnits());
    SetScale(format.GetScale());
    SetPropagated(true);
  }
}


void ExprDisplayFormat::ClearPropagatedFormat(bool clearPropagatable)
{
  if (IsPropagated()) {
    SetUnits(NULL);
    SetScale(0.0);
  }

  if (clearPropagatable)
    SetPropagatable(false);
}


void ExprDisplayFormat::Print(EV_String &valStr, double value,
                              const char* actualUnit, EvEngPrefix defPrefix) const
{
  // Use passed in prefix. Added this so I could pass in EV_NO_PREFIX for units that
  // don't normally print with one (like dB and %) - then if the user does asks for
  // something strange (like "milli" with their %, I'll do it) - but otherwise we get
  // the old behavior.

  int sigDigits = 0;
  if (HasUnits()) { // has user unit
    f2eng(value / scale, sigDigits, defPrefix, &valStr);
    valStr += GetUnits();
  }
  else {
    f2eng(value, sigDigits, defPrefix, &valStr);
    valStr += actualUnit;
  }
}

double ExprDisplayFormat::GetPrintValue(double value) const
{
  return (HasUnits() ?  value / scale : value);
}

void ExprDisplayFormat::Clear()
{
  SetUnits(0);
  SetScale(0.0);
}


void  ExprDisplayFormat::DebugDump(FILE *fout, int indent) const
{
  fprintf(fout, "%s", BaseSharedObject::Indent (indent));
  fprintf(fout, "units = %s; ", HasUnits() ? GetUnits() : "");
  fprintf(fout, "scale = %g; ", scale);
  fprintf(fout, "flags = %x; ", flags);
}
