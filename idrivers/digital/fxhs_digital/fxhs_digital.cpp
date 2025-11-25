// ***************************************************************************** 
// fxhs_digital.cpp
// This is the physical driver for the FXHS digital. This driver handles all hardware
// specific properties that apply to the FXHS digital. The global properties are
// handled in the xs_digital driver.
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "fxhs_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include "FX1_tester_specific.hxx"
#include "target_name.h"

int FXHS_DRIVER::HWTypeFXHS = -1;
FXHS_DRIVER *FXHS_DRIVER::Instance = NULL;

extern UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *PRLoadMode;   // defined in fxhs_digital_pin_modes.cpp

namespace {
 UTL_PROPERTY_MANAGER *pMan = NULL;
// ---------------------------------------------------------------------------
class FXHS_GDT_Instrument : public UTL_DIGITAL_GDT_Instrument
{
public:
    FXHS_GDT_Instrument (int hw_type) : UTL_DIGITAL_GDT_Instrument (hw_type) { }
    ~FXHS_GDT_Instrument () { }
    virtual void InitializeSpecific ();
};
}

void FXHS_GDT_Instrument::InitializeSpecific ()
{
    int hwType = GetHardwareType();
    RegisterPanel ("fxhs_digital", DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL ("GDT_DIGITAL_FXHS", "FXHS.xml", "FXHS", hwType));

    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    0,  "DIGITAL_DRV_MODE_PATTERN",  DIGITAL_DRV_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    1,  "DIGITAL_DRV_MODE_HIGH",     DIGITAL_DRV_MODE_HIGH);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    2,  "DIGITAL_DRV_MODE_LOW",      DIGITAL_DRV_MODE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    3,  "DIGITAL_DRV_MODE_OFF",      DIGITAL_DRV_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    4,  "DIGITAL_DRV_MODE_ON",       DIGITAL_DRV_MODE_ON);

    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   0,  "DIGITAL_DRV_STATE_OFF",     DIGITAL_DRV_STATE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   1,  "DIGITAL_DRV_STATE_LOW",     DIGITAL_DRV_STATE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   2,  "DIGITAL_DRV_STATE_HIGH",    DIGITAL_DRV_STATE_HIGH);

    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  0,  "DIGITAL_CMP_MODE_PATTERN",  DIGITAL_CMP_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  1,  "DIGITAL_CMP_MODE_MASK",     DIGITAL_CMP_MODE_MASK);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  2,  "DIGITAL_CMP_MODE_ACTIVE",   DIGITAL_CMP_MODE_ACTIVE);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  3,  "DIGITAL_CMP_MODE_FLOAT",    DIGITAL_CMP_MODE_FLOAT);

    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     0,  "DIGITAL_LD_MODE_OFF",       DIGITAL_LD_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     1,  "DIGITAL_LD_MODE_VTT",       DIGITAL_LD_MODE_VTT);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     2,  "DIGITAL_LD_MODE_HVTT",      DIGITAL_LD_MODE_HVTT);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     3,  "DIGITAL_LD_MODE_ACTIVE_LOAD", DIGITAL_LD_MODE_ACTIVE_LOAD);

    LoadEnum( DIGITAL_GDT_PR_DCL_STATE,     0,  "PASSIVE",                   UTL_PASSIVE);
    LoadEnum( DIGITAL_GDT_PR_DCL_STATE,     1,  "ACTIVE",                    UTL_ACTIVE);
    LoadEnum( DIGITAL_GDT_PR_PPMU_STATE,    0,  "PASSIVE",                   UTL_PASSIVE);
    LoadEnum( DIGITAL_GDT_PR_PPMU_STATE,    1,  "ACTIVE",                    UTL_ACTIVE);
}

// ***************************************************************************** 
// FXHS_DRIVER class

FXHS_DRIVER::FXHS_DRIVER()  
    : UTL_DRIVER(FXHS_NAME, FXHS_GENERIC_NAME, FXHS_VERSION, UTL_DRIVER_TYPE_PHYSICAL)
{   
	Instance = this;
    // register all supported hardware types
    HWTypeFXHS = RegisterHardwareType("FXHS"); 
}

void FXHS_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
    	// Do not register the digital resource here. That is done in the xs_digital driver.
    }
    
    InitializeLevels();
    InitializePinModes();
    InitializeConnect();
    InitializePinStates();
    InitializeDefaults();
    InitializeDSP();
    RegisterGDTInstrument (new FXHS_GDT_Instrument (HWTypeFXHS));

}

void FXHS_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "TH_PECHS");
}

void FXHS_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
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

extern "C" UTL_DRIVER* get_fxhs_digital_driver_instance()
{
    if (FXHS_DRIVER::GetInstance() == NULL) {
        new FXHS_DRIVER();
	pMan = FXHS_DRIVER::GetInstance()->GetPropertyManager();
    }
    return FXHS_DRIVER::GetInstance();
}

