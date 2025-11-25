///////////////////////////////////////////////////////
//fx_digital.h
///////////////////////////////////////////////////////

#ifndef		FXHS_DRIVER_H
#define		FXHS_DRIVER_H

#include "dev/UTLLevelsDriverSupport.h"

#define FXHS_NAME    	  "fxhs_digital"
#define FXHS_GENERIC_NAME  "digital"
#define FXHS_VERSION       BUILD_ID

class FXHS_DRIVER : public UTL_DRIVER
{
public:
    // constructor creates single object 
    FXHS_DRIVER( void  );
    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);
    static int GetHWType () { return HWTypeFXHS; }

    // Return the driver instance.
    static FXHS_DRIVER* GetInstance() {return Instance;} 	

private:
    void InitializeDefaults();
    void InitializeLevels();
    void InitializePinModes();
    void InitializeConnect();
    void InitializePinStates();
    void InitializeDSP();

    static int HWTypeFXHS;
    static FXHS_DRIVER* Instance;

};

#endif


