// ***************************************************************************** 
// fx2_digital_defaults.cpp
// ***************************************************************************** 
#include <dev/UTLDigitalSupport.h>
#include "fx2_digital.h"
#include "fx2_digital_levels.h"


static UTL_PROPERTY_MANAGER* propMgr;

// ***************************************************************************** 
// Properties classes
class FX2_DEFAULTS : public UTL_PROPERTY_STRUCT_PINML
{
public:
       FX2_DEFAULTS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE,        
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS 
                        | UTL_PROPERTY_WITHOUT_READ 
                        | UTL_PROPERTY_WITHOUT_CACHE ))
    {
    }

    void Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& value)
    {
        UTL_DigitalDefaultsStruct& defaults = (UTL_DigitalDefaultsStruct&) value; 

        propMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, DigitalDrvModeM1D(pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN)); // NEEDS SYNC TO DPIN96 IN UDIG
        propMgr->WriteProperty(DIGITAL_PR_CMPMODE, pins, DigitalCmpModeM1D(pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN)); // NEEDS SYNC TO DPIN96 IN UDIG
        propMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, defaults.loadMode);

        propMgr->WriteProperty(DIGITAL_PR_DRVSTATE, pins, DigitalDrvStateM1D(pins.GetNumPins(), DIGITAL_DRV_STATE_OFF));

        propMgr->WriteProperty(DIGITAL_PR_VIL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VIL));
        propMgr->WriteProperty(DIGITAL_PR_VIH, pins, defaults.levels + VIH_VIL_SEP);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VIH));
        propMgr->WriteProperty(DIGITAL_PR_VOH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VOH));
        propMgr->WriteProperty(DIGITAL_PR_VOL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VOL));

        // Instead of writing VCL and VCH to the absolute min/max values, obtain the appropriate 
        // constraints as the program may use a mixture of different x-series digital options which
        // utilize different clamp limits.
        FloatS1D min (pins.GetNumPins(), 0.0);
        FloatS1D max (pins.GetNumPins(), 0.0);

        propMgr->GetPropertyConstraints(DIGITAL_PR_VCL, pins, min, max);
        propMgr->WriteProperty(DIGITAL_PR_VCL, pins, min);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VCL));

        propMgr->GetPropertyConstraints(DIGITAL_PR_VCH, pins, min, max);
        propMgr->WriteProperty(DIGITAL_PR_VCH, pins, max);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VCH));

        propMgr->WriteProperty(DIGITAL_PR_VREF, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VREF_INITIALIZE));
        propMgr->WriteProperty(DIGITAL_PR_IOH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_IOH));
        propMgr->WriteProperty(DIGITAL_PR_IOL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_IOL));
    }
};


void FX2_DRIVER::InitializeDefaults()
{
    propMgr = GetPropertyManager();

    RegisterProperty(new FX2_DEFAULTS());
}
