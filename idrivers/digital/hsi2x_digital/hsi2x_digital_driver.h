#pragma once
///////////////////////////////////////////////////////
// Digital physical driver for HSI2x on Diamondx.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

// Pin type interpreter property. VI_PIN_TYPE_INTERPRETER is generic base
// class. The name is confuse.

#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDigitalSupport.h"

/* Catrina TO DO
class HSI2X_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
{
public:
    HSI2X_PIN_TYPE_INTERPRETER(UTL_DRIVER *parent_driver, int hw_type):
    VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type, DIGITAL_PR_PT_INTR, true)
    {}

    virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

};*/

class HSI2X_DRIVER : public UTL_DRIVER
{
public:
    HSI2X_DRIVER();

    void Initialize(UTL_DRIVER_MODE mode );
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void ProcessEvent(UTL_DRIVER_EVENT event);

    static int GetHWType() { return hwType; }
        
    // Return the driver instance.
    static HSI2X_DRIVER* GetInstance();
    static utl_HWAttr &GetHSI2XHWAttrFilter();
	static HSI2X_DRIVER *GetDriver() { return driver; }

private:
    static int hwType;
    static HSI2X_DRIVER *driver;
    int maxChannels;

    void InitializeProperties();
    void InitializeLevels();

};
