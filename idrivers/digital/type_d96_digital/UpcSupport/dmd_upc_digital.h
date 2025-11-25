//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SACDigital.h
// Created: Apr 26, 2012
// Description:
//
//   This file contains definition of the class used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.
//
#ifndef __DMD_UPC_DIGITAL_H
#define __DMD_UPC_DIGITAL_H
#include "SACDigital.h"

class dmd_upc_digital : public SACDigital {
public:
    dmd_upc_digital();
    ~dmd_upc_digital();

    int SAC_SetupTranslation(unsigned int pid);
    int SAC_Translate(unsigned int pid);
    void SAC_DestructPattern(unsigned int pid);
};
#endif // __DMD_UPC_DIGITAL_H
