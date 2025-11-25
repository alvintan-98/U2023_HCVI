//
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//
// Module: hsi_upc_digital.h
// Created: Nov 9, 2020
// Description:
//
//      This file contains definition of the class used by PatternCompile when UTLModelInterace
//      calls are made.  The Compiler will call these methods for each digital type.
//      during the pattern compile.
//
#ifndef __HSI_UPC_DIGITAL_H
#define __HSI_UPC_DIGITAL_H
#include "SACDigital.h"

class hsi_upc_digital : public SACDigital
{
    public:
        hsi_upc_digital();
        ~hsi_upc_digital();

        int SAC_SetupTranslation(unsigned int pid);
        int SAC_Translate(unsigned int pid);
        void SAC_DestructPattern(unsigned int pid);
};
#endif // __HSI_UPC_DIGITAL_H
