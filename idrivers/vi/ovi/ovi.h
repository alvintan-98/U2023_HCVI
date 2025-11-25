#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ovi.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical ovi DC power (VI) instrument driver wrappers the CX libraries ovi instrumment driver.
// 
// IMPLEMENTATION:
// OVI_IDRIVER in managed by the UTL driver managers and used by the generic VI driver.
// Base class overides below, all other implementation in ovi.cpp.
// 
// 2007-11-15 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UTLDriver.h"

#define OVI_NAME          "ovi"
#define OVI_GENERIC_NAME  "vi"
#define OVI_VERSION     BUILD_ID



#define OVI_MIN_VOLTAGE  -16.0
#define OVI_MAX_VOLTAGE   16.0

#define OVI_MIN_CURRENT  -1.0
#define OVI_MAX_CURRENT   1.0

#define OVI_MIN_INIT  -0.000050
#define OVI_MAX_INIT   0.000050


class OVI_DRIVER : public UTL_DRIVER
{

friend class OVI_GDT_Instrument;

    static OVI_DRIVER* OVIDriver;

    static	int HWTypeOVI;
    static	int HWTypeVI16;
    static	int HWTypeVI16B;

public:
    // constructor creates single object 
    OVI_DRIVER( void  );

    //	return the hardware type
    static int GetHardwareType( void ) { return HWTypeOVI; }

    // create and register resource and properties
    void Initialize( UTL_DRIVER_MODE driver_mode);
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    // handle each event accordingly
    void ProcessEvent( UTL_DRIVER_EVENT driver_event );

private:
    void InitializeEntirePropertyCache (void);
};
