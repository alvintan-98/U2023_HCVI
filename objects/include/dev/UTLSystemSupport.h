/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

enum UTL_XS_SYSTEM_DRIVER_EVENT {
    UTL_XS_SYSTEM_DRIVER_INIT_TPA,
    UTL_XS_SYSTEM_DRIVER_PRE_LOAD,
    UTL_XS_SYSTEM_DRIVER_POST_LOAD,
    UTL_XS_SYSTEM_DRIVER_END_OF_TEST,
    UTL_XS_SYSTEM_DRIVER_INIT_UNKNOWN
}; // enum UTL_XS_SYSTEM_DRIVER_EVENT

enum UTL_XS_DIGITAL_DRIVER_EVENT {
    UTL_XS_DIGITAL_DRIVER_INIT_SET_BOARD_ID,
    UTL_XS_DIGITAL_DRIVER_INIT_PROGRAM_PRE_LOAD,
    UTL_XS_DIGITAL_DRIVER_INIT_PROGRAM_POST_LOAD,
    UTL_XS_DIGITAL_DRIVER_INIT_PROGRAM_PRE_UNLOAD,
    UTL_XS_DIGITAL_DRIVER_INIT_PROGRAM_POST_UNLOAD,
    UTL_XS_DIGITAL_DRIVER_INIT_PROGRAM_START,
    UTL_XS_DIGITAL_DRIVER_INIT_END_OF_TEST,
    UTL_XS_DIGITAL_DRIVER_INIT_UNKNOWN
}; // enum UTL_XS_DIGITAL_DRIVER_EVENT

// ---------------------------------------------------------------------------
// The following is used to call initialization of various X-Series drivers
// which are at presently embedded in the enVision libraries.
// ---------------------------------------------------------------------------
void UTL_XS_SystemDriver (const UTL_XS_SYSTEM_DRIVER_EVENT event);
void UTL_XS_DigitalDriver (const UTL_XS_DIGITAL_DRIVER_EVENT event);
void UTL_XS_InitSystemPinAttr ();
void UTL_XS_AddPinAttr (int pin, int tpin, int site);
void UTL_XS_UpdateSystemPinAttr ();


