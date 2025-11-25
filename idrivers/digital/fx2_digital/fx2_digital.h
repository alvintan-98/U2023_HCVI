///////////////////////////////////////////////////////
//fx_digital.h
///////////////////////////////////////////////////////

#ifndef		FX2_DRIVER_H
#define		FX2_DRIVER_H

#include "dev/UTLLevelsDriverSupport.h"

#define FX2_NAME    	  "fx2_digital"
#define FX2_GENERIC_NAME  "digital"
#define FX2_VERSION       BUILD_ID

class FX2_DRIVER : public UTL_DRIVER
{
public:
    // constructor creates single object 
    FX2_DRIVER( void  );
    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode );
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);
    static int GetHWType () { return HWTypeFX2; }

    // Return the driver instance.
    static FX2_DRIVER* GetInstance() {return Instance;} 	

private:
    void InitializeDefaults();
    void InitializeLevels();
    void InitializePinModes();
    void InitializeConnect();
    void InitializePinStates();
    void InitializeDSP();

    static int HWTypeFX2;
    static FX2_DRIVER* Instance;
};

#endif


