////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// The UTLAWave is to save .awav files from the tool and
// the implementation is copied from /vobs/bifs/io/IOWaveforms.cpp.
// Source: /vobs/src/4gl/primitives/UTLAWave.cpp
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "UnisonVars.h"

namespace UTLAWave
{
  enum Type { RRect, CRect, Polar };

  // fullfile expects a file name with the path
  // M1D versions generate per site file names by putting "_siteN" to the fullfile

  void Write(const char *fullfile, Type type, const UTL::FloatS1D &data,
             double sampleInterval, unsigned int points = 0);

  void Write(const char *fullfile, Type type, const UTL::UnsignedS1D &data,
             double sampleInterval, unsigned int points = 0);

  void Write(const char *fullfile, Type type, const UTL::FloatM1D &data,
             const UTL::FloatM &sampleInterval, const UTL::UnsignedM &points = UTL::UTL_VOID);

  void Write(const char *fullfile, Type type, const UTL::UnsignedM1D &data,
             const UTL::FloatM &sampleInterval, const UTL::UnsignedM &points = UTL::UTL_VOID);
}
