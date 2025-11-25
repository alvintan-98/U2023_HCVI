////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/primitives/UTLCsv.cpp
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <vector>
#include "UnsignedVars.h"

namespace UTLCsv
{
// Boolean
  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolS1D &data);

  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolS2D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolM1D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolM2D &data);

// Float
  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatS1D &data);

  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatS2D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatM1D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatM2D &data);

// Integer
  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntS1D &data);

  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntS2D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntM1D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntM2D &data);

// Unsigned
  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedS1D &data);

  void Write(const char *fullfile, const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedS2D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedM1D &data);

  void Write(const char *fullfile, const std::vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName,
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedM2D &data);
}

