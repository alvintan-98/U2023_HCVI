#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighr_clock.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UTLDriver.h"
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class DIGHR_CLOCK_DRIVER 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DIGHR_CLOCK_DRIVER : public UTL_DRIVER
{
  public:

    // hardware type
    int HWTypeDIGHRCLK;

    // constructor creates single object 
    DIGHR_CLOCK_DRIVER();

    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // handle each event accordingly
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // initialize properties cache
    void InitializeEntirePropertyCache ();

    // Informs driver manager if there are any DIGHR boards (if so, keeps driver loaded)
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);


private:

    // driver pointer
    static DIGHR_CLOCK_DRIVER* DIGHR_ClockDriver;
};

