#pragma once
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// awghsb.h - Header file for the AWGHSB Unison physical driver.
//  Converted to config loaded plugin driver.  SetBoardID no longer used.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "UTLDriver.h"

//--------------------------------------------------------------------------------------------------------------------------
// class AWGHSB_DRIVER 
//--------------------------------------------------------------------------------------------------------------------------
class AWGHSB_DRIVER : public UTL_DRIVER
{
  public:
    int HWTypeAWGHSB;       // Original hardware type prior to baselines
    int HWTypeAWGHSB_BL2;   // Baseline 2 hardware type
    int HWTypeAWGHSB_BL3;   // Baseline 3 hardware type
    int HWTypeSWGHSB;       // Sequence capable + baseline 3 hardware type 

    // Constructor
    AWGHSB_DRIVER();

    // Creates and registers resources and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // Initialize all awghsb boards
    void InitializeAllBoards();

    // Handles system events
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // Initialize property cache
    void InitializeEntirePropertyCache();

	// Informs driver manager if there are any DIGHSB boards (if so, keeps driver loaded)
	void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload);

};
