// *****************************************************************************
// pd3x_digital_defaults.cpp
// This is the physical driver defaults syntax of the PD3X digital.
// *****************************************************************************

#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "pd3x_digital.h"
#include "pd3x_digital_levels.h"

using namespace LTXC::PD3x; // for RuntimeManager

static UTL_PROPERTY_MANAGER* propMgr;

// *****************************************************************************
//      Property: INITIALIZE
//      Description: Initialize instrument
// *****************************************************************************
class PD3x_DEFAULTS : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_DEFAULTS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE,
        UTL_PROPERTY_DESCRIPTION(   UTL_PROPERTY_WITHOUT_VALIDATE | 
                                    UTL_PROPERTY_WITHOUT_READ | 
                                    UTL_PROPERTY_WITHOUT_CACHE | 
                                    UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
        {
            // Intentionally left blank
        }

    void Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& value)
    {
        UTL_DigitalDefaultsStruct& defaults = (UTL_DigitalDefaultsStruct&) value;

        // levels
        propMgr->WriteProperty(DIGITAL_PR_IOH, pins, defaults.levels); // 0.0
        propMgr->WriteProperty(DIGITAL_PR_IOL, pins, defaults.levels); // 0.0
        propMgr->WriteProperty(DIGITAL_PR_RLV, pins, FloatM1D(pins.GetNumPins(), 252000.0)); // 252K ohm

        // levels - compliance mode dependent
        ComplianceModeM1D complianceModeM1D;
        RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
        utl_IPinMLIter pinItr;
        utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);

        FloatM1D voh(pins.GetNumPins()), vol(pins.GetNumPins()), vref(pins.GetNumPins());
        utl_IRWFloatM1DIter vohItr(voh, pinItr);
        utl_IRWFloatM1DIter volItr(vol, pinItr);
        utl_IRWFloatM1DIter vrefItr(vref, pinItr);        
        for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
            if (*cpmItr == COMPLIANCE_MODE_25V) {
                *vohItr = VOH_MIN_MODE_25V;
                *volItr = VOL_MIN_MODE_25V;
                *vrefItr = VREF_MIN_MODE_25V;                
            } else if (*cpmItr == COMPLIANCE_MODE_12p5V) {
                *vohItr = VOH_MIN_MODE_12p5V;
                *volItr = VOL_MIN_MODE_12p5V;
                *vrefItr = VREF_MIN_MODE_12p5V;            
            } else { // COMPLIANCE_MODE_INVALID
                *vohItr = VOH_MIN_MODE_12p5V;
                *volItr = VOL_MIN_MODE_12p5V;
                *vrefItr = VREF_MIN_MODE_12p5V;
            }
        }
        propMgr->WriteProperty(DIGITAL_PR_VOH, pins, voh);
        propMgr->WriteProperty(DIGITAL_PR_VOL, pins, vol);
        propMgr->WriteProperty(DIGITAL_PR_VREF, pins, vref);

        // pin modes
        propMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, defaults.drvMode); // DIGITAL_DRV_MODE_OFF
        propMgr->WriteProperty(DIGITAL_PR_CMPMODE, pins, defaults.cmpMode); // DIGITAL_CMP_MODE_MASK
        propMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, defaults.loadMode); // DIGITAL_LD_MODE_OFF

        // Dut connect 
        propMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, defaults.loadMode); // CONNECT_OFF
    }
};

// *****************************************************************************
// PD3x_DRIVER
// *****************************************************************************
void PD3x_DRIVER::InitializeDefaults()
{
    propMgr = GetPropertyManager();
    RegisterProperty(new PD3x_DEFAULTS());
}

