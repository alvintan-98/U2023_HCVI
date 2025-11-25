//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_driver.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-12 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "UTLDriver.h"
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS HB_PPMU_DRIVER 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class HB_PPMU_DRIVER : public UTL_DRIVER
{
  public:

    // constructor creates single object 
    HB_PPMU_DRIVER(const char* hw_type, const char* iu_name);

    // destructor 
    ~HB_PPMU_DRIVER();

    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // handle each event accordingly
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // initialize properties cache
    void InitializeEntirePropertyCache ();

		// initialize all dighb boards
		void InitializeAllBoards ();

    // set board IDs
    void SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &ok_to_unload);

		// hardware type
		int GetHardwareType() { return m_hw_type_id; }

		// debug
		void Debug (const char* format, ...);

	private:

		// hardware type
		int m_hw_type_id;
		const char* m_hw_type;

		// IU
		const char* m_iu_name;
};

