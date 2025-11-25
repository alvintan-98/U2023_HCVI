#pragma once
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// dighsb.h - Header file for the DIGHSB Unison physical driver.
//  Converted to config loaded plugin driver.  SetBoardID no longer used.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "UTLDriver.h"

// DEFINEs
#define DIGHSB_PHYSICAL_NAME    	"dighsb"
#define DIGHSB_GENERIC_NAME     	"dsp"
#define DIGHSB_VERSION          	BUILD_ID

//--------------------------------------------------------------------------------------------------------------------------
// class DIGHSB_DRIVER 
//--------------------------------------------------------------------------------------------------------------------------
class DIGHSB_DRIVER : public UTL_DRIVER
{
private:
	void InitializeAllBoards();
	void InitializeCache();
	
public:

    int HWTypeDIGHSB;       // Original hardware type prior to baselines
    int HWTypeDIGHSB_BL2;   // Baseline 2 hardware type
    int HWTypeDIGHSB_BL3;   // Baseline 3 hardware type

    int maxResources; 
    
    // Constructor
    DIGHSB_DRIVER();
    ~DIGHSB_DRIVER();

    // Creates and registers resources and properties
    void Initialize (UTL_DRIVER_MODE driver_mode );

    // Handles system events
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // Initialize property cache
    void InitializeEntirePropertyCache();

	// Informs driver manager if there are any DIGHSB boards (if so, keeps driver loaded)
	void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload);

};
