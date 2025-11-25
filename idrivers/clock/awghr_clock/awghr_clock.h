#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// awghr_clock.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "dev/UTLDriver.h"
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class AWGHR_CLOCK_DRIVER 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class AWGHR_CLOCK_DRIVER : public UTL_DRIVER
{
  public:

    // hardware type
    int HWTypeAWGHRCLK;

    // constructor creates single object 
    AWGHR_CLOCK_DRIVER();

    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // handle each event accordingly
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // initialize properties cache
    void InitializeEntirePropertyCache ();

   // Informs driver manager if there are any AWGHR boards (if so, keeps driver loaded)
 	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

 
};

