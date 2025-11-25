#pragma once
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// dighsb_clock.h - Header file for the DIGHSB_CLOCK Unison physical driver.
//  Converted to config loaded plugin driver.  SetBoardID no longer used.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "UTLDriver.h"

// DEFINEs
//--------------------------------------------------------------------------------------------------------------------------
// class DIGHSB_CLOCK_DRIVER 
//--------------------------------------------------------------------------------------------------------------------------
class DIGHSB_CLOCK_DRIVER : public UTL_DRIVER
{
private:
	void InitializeAllBoards();
	void InitializeCache();
	
public:

    int HWTypeDIGHSBCLK;       // Original hardware type prior to baselines

    int maxResources; 
    
    // Constructor
    DIGHSB_CLOCK_DRIVER();

    // Creates and registers resources and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // Handles system events
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // Initialize property cache
    void InitializeEntirePropertyCache();

	// Informs driver manager if there are any DIGHSB boards (if so, keeps driver loaded)
	void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload);

};
