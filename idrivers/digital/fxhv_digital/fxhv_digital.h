///////////////////////////////////////////////////////
//fx_digital.h
///////////////////////////////////////////////////////

#ifndef        FXHV_DRIVER_H
#define        FXHV_DRIVER_H

#include "UTLLevelsDriverSupport.h"

#define FXHV_NAME          "fxhv_digital"
#define FXHV_GENERIC_NAME  "digital"
#define FXHV_VERSION       BUILD_ID

class FXHV_DRIVER : public UTL_DRIVER
{

public:
    // constructor creates single object 
    FXHV_DRIVER( void  );
    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode );
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);
    static int GetHWType () { return HWTypeFXHV; }

    // Return the driver instance.
    static FXHV_DRIVER* GetInstance() {return Instance;} 	

private:
	
   void InitializeDefaults();
     void InitializeLevels();
     void InitializePinModes();
     void InitializeConnect();
//   void InitializeBurst();
//   void InitializeDsp();
//   void InitializeFailLog();
//   void InitializeFrequency();
//   void InitializeMisc();
//   void InitializeMto();
//   void InitializePeriod();
     void InitializePinStates();
//   void InitializeSync();
     void InitializeDSP();

    static int HWTypeFXHV;
    static FXHV_DRIVER* Instance;

};

#endif


