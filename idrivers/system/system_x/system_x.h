#pragma once
///////////////////////////////////////////////////////
//
//              SYSTEM X SERIES DRIVER
//
///////////////////////////////////////////////////////
#include "dev/UTLDriver.h"
#include "GOemTester.h"

#define SYSTEM_X_VERSION        BUILD_ID
//      #define SYSTEM_X_VERSION        "0.0.1"

class SYSTEM_X_DRIVER : public UTL_DRIVER {

private:
  static int hwTypeDMM34401A;
  static int hwTypeDMM3458A;
  static int hwTypeDMM34461A;
    static SYSTEM_X_DRIVER* SYSTEM_XDriver;
    std::map<int, unsigned> SeqTriggerSyncLines;

    // API to register system models
    void InitializeSystemModels ();

public:
  static int GetHWTypeDMM34401A()  { return hwTypeDMM34401A; }
  static int GetHWTypeDMM3458A()   { return hwTypeDMM3458A; }
  static int GetHWTypeDMM34461A()  { return hwTypeDMM34461A; }
    int HWTypeSYS_ABUS;
    int HWTypeSYS_DMMURV5;
    int HWTypeSYSX_TRIGGERIN;
    int HWTypeSYSX_TRIGGEROUT;
    int HWTypeSYS_SSBASYNC;
    int HWTypeSYS_PXISYNC;
    int HWTypeSYS_XIO;
    int HWTypeOVI;
    int HWTypeSYS_PINLESS;

    SYNCBUS_LINE GetTriggerSyncLine    (UINT instance);
    UINT         GetTriggerSource      (UINT instance);
    void         SetTriggerSyncLine    (UINT instance, UINT line);
    void         DeleteTriggerSyncLine (UINT instance);

    // constructor creates single object
    SYSTEM_X_DRIVER(void);

    // create and register resource and properties
    void Initialize(UTL_DRIVER_MODE driver_mode);

    // create and register DCV related resource and properties
    void InitializeDiags();

    // Stores the Board IDs information
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );

    UTL_DRIVER::UTL_BOARD_ENTRY_LIST &GetBoardIDs(bool &OkayToUnload) const ;

    // handle each event accordingly
    void ProcessEvent(UTL_DRIVER_EVENT driver_event);

protected:
    void InitializeEntirePropertyCache();
};
