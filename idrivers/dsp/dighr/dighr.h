//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighr.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-02-27 jfulco 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef DIGHR_DRIVER_H
#define DIGHR_DRIVER_H

#include "UTLDriver.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define DIGHR_NAME         "dighr"
#define DIGHR_GENERIC_NAME "dsp"
#define DIGHR_VERSION      BUILD_ID


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class DIGHR_DRIVER 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DIGHR_DRIVER : public UTL_DRIVER
{
  public:

    // hardware type
    int HWTypeDIGHR;

    // constructor creates single object 
    DIGHR_DRIVER();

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
    static DIGHR_DRIVER* DIGHRDriver;
};

#endif
