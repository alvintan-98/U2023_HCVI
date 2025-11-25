///////////////////////////////////////////////////////
//fx_digital.h
///////////////////////////////////////////////////////

#ifndef        FX1_DRIVER_H
#define        FX1_DRIVER_H

#include "dev/UTLLevelsDriverSupport.h"

#define FX1_NAME          "fx1_digital"
#define FX1_GENERIC_NAME  "digital"
#define FX1_VERSION       BUILD_ID

class FX1_DRIVER : public UTL_DRIVER
{

public:
    // constructor creates single object 
    FX1_DRIVER( void  );
    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode );
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);
    static int GetHWType () { return HWTypeFX1; }

    // Return the driver instance.
    static FX1_DRIVER* GetInstance() {return Instance;} 	


private:
    void InitializeDefaults();
    void InitializeLevels();
    void InitializePinModes();
    void InitializeConnect();
    void InitializePinStates();
    void InitializeDSP();

    static int HWTypeFX1;
    static FX1_DRIVER* Instance;

};

#endif


