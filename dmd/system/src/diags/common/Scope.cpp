//=============================================================================
//
// Classes
//	Scope
//
// Description
//	This base class is to provide general interface to control scope
//
// Copyright © Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu May 2008
//=============================================================================

//=============================== Include files===============================
#include <iostream>

#include "Scope.h"
#include "Util.h"

using namespace CSC::Diag::Scope;

//
// Scope - constructor
//
Scope::Scope(){}

//
// Scope - virtual destructor
//

Scope::~Scope(){}

void Scope::waitTimeout (double seconds)
{
    CSCUtil::wait(seconds);
}
