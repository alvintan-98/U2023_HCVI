#pragma once

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      LtxEutUtils.h
// Created:     Jul 11, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/11/07       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/sys/unit_test/version1.2/ltx/linux/ltx_util/eut/Utilities.cpp
//
////////////////////////////////////////////////////////////////////////////////

// No longer used to gate including the header, but still needed by TestMacros.h
#define LTXEUTUTILS_H

#include <stdlib.h>

// AGUT uses these
int UTLoadRunUtso( const char* utso, bool agut );
int UTTestExceptions();
