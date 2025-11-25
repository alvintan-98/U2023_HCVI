

//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Andy Day
// Module: EVm_Levels.h
// Created: Aug 9, 2004
// Description:
//
// History:
//    08-09-2004  aday   Initial version
//

#ifndef EVM_LEVELS_H
#define EVM_LEVELS_H

#include <Pgid.hxx>

#include "EVm_Include.h"

//  set each pin to the same level for the given pin group
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetLevels( const EV_Pgid& pgid, MSD_LEVEL_TYPE ltype, float levelVal ));

#endif




