//
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//
// Module: mp_upc_digital.h
// Created: Apr 3, 2013
// Description:
//
//      This file contains definition of the class used by PatternCompile when UTLModelInterace
//      calls are made.  The Compiler will call these methods for each digital type.
//      during the pattern compile.
//
#pragma once
#include "SACDigital.h"

class mp_upc_digital : public SACDigital
{
    public:
        mp_upc_digital();
        ~mp_upc_digital();

        int SAC_SetupTranslation(unsigned int pid);
        int SAC_Translate(unsigned int pid);
        void SAC_DestructPattern(unsigned int pid);
};

