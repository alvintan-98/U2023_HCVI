//
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//
// Module: pd_upc_digital.h
// Created: Dec 17, 2012
// Description:
//
//      This file contains definition of the class used by PatternCompile when UTLModelInterace
//      calls are made.  The Compiler will call these methods for each digital type.
//      during the pattern compile.
//
#ifndef __PD_UPC_DIGITAL_H
#define __PD_UPC_DIGITAL_H
#include "SACDigital.h"

class pd_upc_digital : public SACDigital
{
    public:
        pd_upc_digital();
        ~pd_upc_digital();

        int SAC_SetupTranslation(unsigned int pid);
        int SAC_Translate(unsigned int pid);
        void SAC_DestructPattern(unsigned int pid);
};
#endif // __PD_UPC_DIGITAL_H
