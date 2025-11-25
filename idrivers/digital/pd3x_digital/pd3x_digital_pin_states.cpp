// *****************************************************************************
// pd3x_digital_pin_states.cpp
// This is the physical driver for the pin states syntax of the PD3X digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "pd3x_digital.h"
#include "registers/PHX_PD3x.h"
#include "UTLDriverSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

static UTL_PROPERTY_MANAGER* propMgr = NULL;

// *****************************************************************************
//	Property: DRVSTATE
// *****************************************************************************
class PD3x_DRVSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>
{
public:
    PD3x_DRVSTATE(int maxChannels, DIGITAL_DRV_STATE init = DIGITAL_DRV_STATE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE> (DIGITAL_PR_DRVSTATE, 
                                               UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ |
                                                                        UTL_PROPERTY_WITHOUT_WRITE |
                                                                        UTL_PROPERTY_WITHOUT_CACHE | 
                                                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS), 
                                               maxChannels, init)
    {
        AddConstraint( DIGITAL_DRV_STATE_OFF );
    }
};

// *****************************************************************************
//	Property: CMPSTATE
// *****************************************************************************
class PD3x_CMPSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
public:
    PD3x_CMPSTATE (int maxChannels, DIGITAL_CMP_STATE init = DIGITAL_CMP_STATE_UNKNOWN) : 
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(DIGITAL_PR_CMPSTATE,
                                              UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | 
                                                                       UTL_PROPERTY_THREAD_READ_BACKGROUND | 
                                                                       UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                              maxChannels, init)
    {
        AddConstraint(DIGITAL_CMP_STATE_LOW);
        AddConstraint(DIGITAL_CMP_STATE_HIGH);
        AddConstraint(DIGITAL_CMP_STATE_FLOAT);
        AddConstraint(DIGITAL_CMP_STATE_REVERSE);
    }
    void Read(const utl_IPinML& pins, DigitalCmpStateM1D& value);
};

void PD3x_CMPSTATE::Read(const utl_IPinML& pins, DigitalCmpStateM1D& value)
{
    if (propMgr->GetSimulation()) { 
        value = DIGITAL_CMP_STATE_UNKNOWN;
        return;
    }

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register& reg(hwc.getRegister());

    utl_IPinMLIter pinIter;
    utl_IRWEnumM1DIter valueIter(value, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        reg.setResource((*pinIter).GetTesterBusResourceItem());
        unsigned int compState = reg.read(TG_MODE_STB) & (TG_MODE_STB_CLO | TG_MODE_STB_CHI);
        if (compState == TG_MODE_STB_CLO) { // CHI = 0; CLO = 1
            *valueIter = DIGITAL_CMP_STATE_LOW;
        }
        else if (compState == TG_MODE_STB_CHI) { // CHI = 1; CLO = 0
            *valueIter = DIGITAL_CMP_STATE_HIGH;
        }
        else if (compState) {  // CHI = 1; CLO = 1
            *valueIter = DIGITAL_CMP_STATE_REVERSE;
        }
        else { // CHI = 0; CLO = 0
            *valueIter = DIGITAL_CMP_STATE_FLOAT;
        }
    }
}

// *****************************************************************************
//	Property: TESTSTATE
//	Description: This property stores the expected comparator state for 
//               the specified pins that will be used in TestCompareState
//               statement
// *****************************************************************************
class PD3x_TESTSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
public:
    PD3x_TESTSTATE (int maxChannels, DIGITAL_CMP_STATE init = DIGITAL_CMP_STATE_UNKNOWN) : 
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>( DIGITAL_PR_TESTSTATE,
                                               UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | 
                                                                        UTL_PROPERTY_WITHOUT_WRITE | 
                                                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                               maxChannels, init)
        {
                AddConstraint(DIGITAL_CMP_STATE_LOW);
                AddConstraint(DIGITAL_CMP_STATE_HIGH);
                AddConstraint(DIGITAL_CMP_STATE_FLOAT);
                AddConstraint(DIGITAL_CMP_STATE_REVERSE);
        }
};

// *****************************************************************************
//	Property: TESTPIN
//	Description: This statement reads the current state of the comparators 
//               for specified pins (via DIGITAL_PR_CMPSTATE) and check against
//               the expected state (stored in DIGITAL_PR_TESTSTATE) and 
//               returns a multi-site test result.
// *****************************************************************************
class PD3x_TESTPIN : public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
public:
    PD3x_TESTPIN (int maxChannels, TM_RESULT init = TM_PASS) : 
    UTL_PROPERTY_ENUM_PM1D<TM_RESULT>( DIGITAL_PR_TESTPIN,
                                       UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | 
                                                                UTL_PROPERTY_WITHOUT_CACHE | 
                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        maxChannels, init)
        {
            // Intentionally left blank
        }
    void Read(const utl_IPinML &pins, TMResultM1D& value);
};

void PD3x_TESTPIN::Read(const utl_IPinML &pins, TMResultM1D& value)
{
    DigitalCmpStateM1D controleStates(pins.GetNumPins());
    propMgr->GetProperty(DIGITAL_PR_TESTSTATE, pins, controleStates);

    DigitalCmpStateM1D hardwareStates(pins.GetNumPins());
    propMgr->GetProperty(DIGITAL_PR_CMPSTATE, pins, hardwareStates);

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter hardwareStateItr(hardwareStates, pinItr);
    utl_IREnumM1DIter controlStateItr(controleStates, pinItr);
    utl_IRWEnumM1DIter resultItr(value, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
        *resultItr = (*controlStateItr == *hardwareStateItr) ? TM_PASS : TM_FAIL;
    }
}

//-------------------------------------------------------------------------------
class PD3x_MEAS_CMP_STATE: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_MEAS_CMP_STATE():
    UTL_PROPERTY_STRUCT_PINML ( DIGITAL_PR_MEAS_CMP_STATE,
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY  |
                                                            UTL_PROPERTY_WITHOUT_CACHE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                            UTL_PROPERTY_WITHOUT_LOCAL_SS ))
    {
        // Intentionally left blank
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

void PD3x_MEAS_CMP_STATE::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    utl_IPinML pd3xPins(pins);
    pd3xPins.SetFilter(PD3x_DRIVER::GetPD3xHWAttrFilter());
    if (pd3xPins.GetFilteredTesterBusResource().empty()) {
        return; // No pd3x pins
    }

    UTL_MEAS_CMP_STATE_STRUCT& st = (UTL_MEAS_CMP_STATE_STRUCT&) value;

    DigitalCmpStateM1D& cmpState = st.cmpState;
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE>& highCmpState = st.highCmpState;
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE>& lowCmpState = st.lowCmpState;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter cmpStateItr(cmpState, pinItr);
    utl_IRWEnumM1DIter highCmpStateItr(highCmpState, pinItr);
    utl_IRWEnumM1DIter lowCmpStateItr(lowCmpState, pinItr);    

    if (propMgr->GetSimulation()) { 
        cmpState     = DIGITAL_CMP_STATE_UNKNOWN;        
        highCmpState = UTL_LOW_HIGH_CMP_STATE_UNKNOWN;
        lowCmpState  = UTL_LOW_HIGH_CMP_STATE_UNKNOWN;
        return;
    }

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register& reg(hwc.getRegister());

    // high/low comparator state follows the definition of CHI/CLO bits from DIGITAL_PR_CMPSTATE
    for (pinItr = pd3xPins.Begin(); !pinItr.End(); ++pinItr)
    {        
        reg.setResource((*pinItr).GetTesterBusResourceItem());
        unsigned int compState = reg.read(TG_MODE_STB) & (TG_MODE_STB_CLO | TG_MODE_STB_CHI);

 	if (compState == TG_MODE_STB_CLO) {      // DIGITAL_CMP_STATE_LOW
            (*cmpStateItr)     = DIGITAL_CMP_STATE_LOW;        
            (*highCmpStateItr) = UTL_LOW_HIGH_CMP_STATE_OFF;
            (*lowCmpStateItr)  = UTL_LOW_HIGH_CMP_STATE_ON;
            
        }
        else if (compState == TG_MODE_STB_CHI) { // DIGITAL_CMP_STATE_HIGH
            (*cmpStateItr)     = DIGITAL_CMP_STATE_HIGH;        
            (*highCmpStateItr) = UTL_LOW_HIGH_CMP_STATE_ON;
            (*lowCmpStateItr)  = UTL_LOW_HIGH_CMP_STATE_OFF;

        }
        else if (compState) {                    // CHI = 1; CLO = 1
            (*cmpStateItr)     = DIGITAL_CMP_STATE_REVERSE;        
            (*highCmpStateItr) = UTL_LOW_HIGH_CMP_STATE_ON;
            (*lowCmpStateItr)  = UTL_LOW_HIGH_CMP_STATE_ON;
        }
        else {                                  // CHI = 0; CLO = 0
            (*cmpStateItr)     = DIGITAL_CMP_STATE_FLOAT;        
            (*highCmpStateItr) = UTL_LOW_HIGH_CMP_STATE_OFF;
            (*lowCmpStateItr)  = UTL_LOW_HIGH_CMP_STATE_OFF;
        }
    }
}

// *****************************************************************************
// PD3x_DRIVER
// *****************************************************************************
void PD3x_DRIVER::InitializePinStates()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new PD3x_DRVSTATE (_maxChannels));
    RegisterProperty (new PD3x_CMPSTATE (_maxChannels));
    RegisterProperty (new PD3x_TESTSTATE (_maxChannels));
    RegisterProperty (new PD3x_TESTPIN (_maxChannels));

    // for GDT display
    RegisterProperty (new PD3x_MEAS_CMP_STATE ());
}
