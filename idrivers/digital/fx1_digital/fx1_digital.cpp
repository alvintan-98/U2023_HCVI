// ***************************************************************************** 
// fx1_digital.cpp
// This is the physical driver for the FX1 digital. This driver handles all hardware
// specific properties that apply to the FX1 digital. The global properties are
// handled in the xs_digital driver.
// ***************************************************************************** 

#include <UnisonDriver.h>
#include "fx1_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include <FX1_tester_specific.hxx>
#include "target_name.h"

int FX1_DRIVER::HWTypeFX1 = -1;

FX1_DRIVER *FX1_DRIVER::Instance = NULL;
static UTL_PROPERTY_MANAGER *pMan = NULL;

class FX1_GDT_Instrument : public UTL_DIGITAL_GDT_Instrument
{
public:
    FX1_GDT_Instrument (int hw_type) : UTL_DIGITAL_GDT_Instrument (hw_type) { }
    ~FX1_GDT_Instrument () { }
    virtual void InitializeSpecific ();
};

void FX1_GDT_Instrument::InitializeSpecific ()
{
    int hwType = GetHardwareType();
    RegisterPanel ("fx1_digital", DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL ("GDT_DIGITAL_FX1", "FX1.xml", "FX1", hwType));

    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    0,  "DIGITAL_DRV_MODE_PATTERN",    DIGITAL_DRV_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    1,  "DIGITAL_DRV_MODE_HIGH",       DIGITAL_DRV_MODE_HIGH);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    2,  "DIGITAL_DRV_MODE_LOW",        DIGITAL_DRV_MODE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    3,  "DIGITAL_DRV_MODE_OFF",        DIGITAL_DRV_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    4,  "DIGITAL_DRV_MODE_ON",         DIGITAL_DRV_MODE_ON);

    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   0,  "DIGITAL_DRV_STATE_OFF",       DIGITAL_DRV_STATE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   1,  "DIGITAL_DRV_STATE_LOW",       DIGITAL_DRV_STATE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   2,  "DIGITAL_DRV_STATE_HIGH",      DIGITAL_DRV_STATE_HIGH);

    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  0,  "DIGITAL_CMP_MODE_PATTERN",    DIGITAL_CMP_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  1,  "DIGITAL_CMP_MODE_MASK",       DIGITAL_CMP_MODE_MASK);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  2,  "DIGITAL_CMP_MODE_ACTIVE",     DIGITAL_CMP_MODE_ACTIVE);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  3,  "DIGITAL_CMP_MODE_FLOAT",      DIGITAL_CMP_MODE_FLOAT);

    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     0,  "DIGITAL_LD_MODE_OFF",         DIGITAL_LD_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     1,  "DIGITAL_LD_MODE_VTT",         DIGITAL_LD_MODE_VTT);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     2,  "DIGITAL_LD_MODE_ACTIVE_LOAD", DIGITAL_LD_MODE_ACTIVE_LOAD);

    LoadEnum( DIGITAL_GDT_PR_DCL_STATE, 0, "PASSIVE", UTL_PASSIVE);
    LoadEnum( DIGITAL_GDT_PR_DCL_STATE, 1, "ACTIVE", UTL_ACTIVE);
    LoadEnum( DIGITAL_GDT_PR_PPMU_STATE, 0, "PASSIVE", UTL_PASSIVE);
    LoadEnum( DIGITAL_GDT_PR_PPMU_STATE, 1, "ACTIVE", UTL_ACTIVE);
}





// ***************************************************************************** 
// FX1_DRIVER class

FX1_DRIVER::FX1_DRIVER()  
    : UTL_DRIVER(FX1_NAME, FX1_GENERIC_NAME, FX1_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{   
	Instance = this;
    // register all supported hardware types
    HWTypeFX1   = RegisterHardwareType("FX1");
}

void FX1_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
    {
    	// Do not register the digital resource here. That is done in the 
	// xs_digital driver.
    }
    
    InitializeLevels();
    InitializePinModes();
    InitializeConnect();
    InitializePinStates();
    InitializeDefaults();
    InitializeDSP();

    RegisterGDTInstrument (new FX1_GDT_Instrument (HWTypeFX1));
}

void FX1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "TH_PECFX");
}

void FX1_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
	    break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
	    break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
        case UTL_DRIVER_EVENT_END_OF_TEST:
			GetProperty(DIGITAL_PR_VIH)->InitializeCache();
			GetProperty(DIGITAL_PR_VIL)->InitializeCache();
			GetProperty(DIGITAL_PR_VOH)->InitializeCache();
			GetProperty(DIGITAL_PR_VOL)->InitializeCache();
			GetProperty(DIGITAL_PR_VCH)->InitializeCache();
			GetProperty(DIGITAL_PR_VCL)->InitializeCache();
			GetProperty(DIGITAL_PR_VREF)->InitializeCache();
			GetProperty(DIGITAL_PR_IOH)->InitializeCache();
			GetProperty(DIGITAL_PR_IOL)->InitializeCache();
            break;
    }
}

extern "C" UTL_DRIVER* get_fx1_digital_driver_instance()
{
    if (FX1_DRIVER::GetInstance() == NULL) {
        new FX1_DRIVER();
	pMan = FX1_DRIVER::GetInstance()->GetPropertyManager();
    }
    return FX1_DRIVER::GetInstance();
}

