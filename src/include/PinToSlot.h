#pragma once

/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PinToSlot.h
//
// Purpose: Function prototype definitions used by TestHeadSetup.cxx.
// The content of this file came from TestHeadSetup.hxx, and was refactored as
// part of SPR 159052 (FX diags Unison Conversion), to avoid bringing unwanted
// header file dependencies into Unison diag code.
//
//////////////////////////////////////////////////////////////////////////


//
// Take a pin number and returns the slot number that pin's PEC occupies.
int PinToTestHeadSlot (int pin);
inline int pinToSlot (int pin) {return PinToTestHeadSlot (pin); };

int pinToChan (int pin);
int slotChanToPin (int slot, int chan);

