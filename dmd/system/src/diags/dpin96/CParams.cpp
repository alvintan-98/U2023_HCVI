//---------------------------------------------------------------------------
#include <math.h>
#include <cstdlib>
#include <stdexcept>

#include "CParams.h"
#include "CException.h"
#include <exception>
#include <sstream>
#include <iostream>

//---------------------------------------------------------------------------
#if defined(PRAGMAS_SUPPORTED)
#pragma package(smart_init)
#endif

using namespace std;

//---------------------------------------------------------------------------
// class CParams
//---------------------------------------------------------------------------
CParams::~CParams()
{
  // Delete params
  ParamMap.clear();
}

