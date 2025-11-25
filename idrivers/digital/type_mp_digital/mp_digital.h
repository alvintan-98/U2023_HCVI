/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "UTLDriver.h"
#include "include/dev/UTLDelayManager.h"

#define MP_TYPE_NAME   	 "type_mp_digital"
#define MP_INSTR_NAME    "MP"
#define MP_GENERIC_NAME  "digital"
#define MAX_CHANNELS_PER_BOARD_MP 96

// ---------------------------------------------------------------------------
// class MP_DIGITAL_DRIVER is the digital type driver for the MP1 instrument
// ---------------------------------------------------------------------------
class MP_DIGITAL_DRIVER : public UTL_DRIVER
{

public:

    // ---------------------------------------------------------------------------
    // MP_DIGITAL_DRIVER::MP_DIGITAL_DRIVER Constructor
    // ---------------------------------------------------------------------------
    MP_DIGITAL_DRIVER ();

    // ---------------------------------------------------------------------------
    // MP_DIGITAL_DRIVER::~MP_DIGITAL_DRIVER Destructor
    // ---------------------------------------------------------------------------
    ~MP_DIGITAL_DRIVER ();

    // ---------------------------------------------------------------------------
    // MP_DIGITAL_DRIVER::Initialize
    // ---------------------------------------------------------------------------
    void Initialize (UTL_DRIVER_MODE driver_mode);
    void InitializeBurst();
    void InitializeFailLog();
    void InitializeFlags();
    void InitializeMisc();
    void InitializeSync();
    void InitializeUtilities();
    void InitializeDSPCapt();
    void InitializeDiags();
    void InitializeFixtureCal();
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

    static int Get_MP_HWType()			{ return MP1_HWType; }
    static MP_DIGITAL_DRIVER *GetDriver()	{ return driver; }
    static utl_HWAttr &GetHwAttrFilter();

    // ---------------------------------------------------------------------------
    // MP_DIGITAL_DRIVER::ProcessEvent
    // ---------------------------------------------------------------------------
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);
    void PreInitialize();

private:

    MP_DIGITAL_DRIVER (const MP_DIGITAL_DRIVER &);             // Copy constructor (not implemented)
    MP_DIGITAL_DRIVER &operator = (const MP_DIGITAL_DRIVER &); // Assignment operator (not implemented)
    void InitializeCapture();

    void SetDUTSafeMode(bool val);

    static int MP1_HWType;
    static MP_DIGITAL_DRIVER *driver;
};
