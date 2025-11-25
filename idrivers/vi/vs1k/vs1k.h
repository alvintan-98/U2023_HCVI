#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K driver
////////////////////////////////////////////////////////////////////////////////
#include "UnisonDriverDiag.h"
#include "include/dev/UTLViDiagSupport.h"

////////////////////////////////////////////////////////////////////////////////
// Driver class:
class VS1K_DRIVER: public UTL_DRIVER
{
	friend class VS1K_GDT_Instrument;

public:

    VS1K_DRIVER 		(void);

    ~VS1K_DRIVER 		(void);

    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

    void Initialize 	(UTL_DRIVER_MODE driver_mode);
	void InitializeEntirePropertyCache 	( void );
	void InitializeHardware			 	( void );
	void ResetSlots					 	( void );

    void ProcessEvent 	(UTL_DRIVER_EVENT driver_event);

    void RegisterDiagProperties(int maxChannels);

	void PowerUpBulkInit( bool init );

    static std::string GetSerialNumber ( unsigned int slot );

};
