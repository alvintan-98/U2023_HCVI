// ***************************************************************************** 
// fx2_digital_defaults.cpp
// ***************************************************************************** 
#include <UTLDigitalSupport.h>
#include "fxhv_digital.h"
#include "fxhv_digital_levels.h"


static UTL_PROPERTY_MANAGER* propMgr;

// ***************************************************************************** 
// Properties classes
class FXHV_DEFAULTS : public UTL_PROPERTY_STRUCT_PINML
{
public:
       FXHV_DEFAULTS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE,        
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
        propMgr->WriteProperty(DIGITAL_PR_VREF, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_VREF));
        propMgr->WriteProperty(DIGITAL_PR_IOH, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_IOH));
        propMgr->WriteProperty(DIGITAL_PR_IOL, pins, defaults.levels);
        propMgr->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), DIGITAL_TASK_IOL));
    }
};


void FXHV_DRIVER::InitializeDefaults()
{
    propMgr = GetPropertyManager();

    RegisterProperty(new FXHV_DEFAULTS());
}
