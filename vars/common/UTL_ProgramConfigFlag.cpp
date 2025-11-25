////////////////////////////////////////////////////////////////////
// UTL_ProgramConfigFlag.cpp
///////////////////////////////////////////////////////////////////
// Creator: Peter Reiter
// Date: 6/18/2012
//
// This file contains a helper class for the ProgramConfig flag
// This is a flag which is set during execution of the ProgramConfig
// function and is used to lock out certain functionality that
// is not legal during execution of that function
#include <UTL_ProgramConfigFlag.h>

bool ProgramConfigFlag::programConfigFlag = false;
