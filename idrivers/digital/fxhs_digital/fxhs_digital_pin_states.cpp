// ***************************************************************************** 
// fxhs_digital_pin_states.cpp
// This is the physical driver for the pinmodes syntax of the FXHS digital. 
// ***************************************************************************** 
#include <UnisonDriver.h>
#include "fxhs_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include <FX1_tester_specific.hxx>

#include "XS_Utilities.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;
//#define DEBUG_PIN_STATES

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 
// FXHS_DRIVESTATE Property

class FXHS_DRIVESTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>
{
public:
    FXHS_DRIVESTATE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE> (        
                        DIGITAL_PR_DRVSTATE, 
                        // use property cache in simulator mode for saving values in place of simulator. 
                        // keep PROPERY_WITHOUT_CACHE unset to be able to use cache in simulator mode
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_NORMAL),
                        XS_NUM_DIGITAL_CHANNELS,
                        DIGITAL_DRV_STATE_OFF) 
    {
        AddConstraint(DIGITAL_DRV_STATE_OFF);
        AddConstraint(DIGITAL_DRV_STATE_LOW);
        AddConstraint(DIGITAL_DRV_STATE_HIGH);
    }
    //
    // Redirect the Get() call from property manager to Read().
    // Deside whether to use cache or hardware base on SimulatorMode inside Read()
    virtual void Get(const utl_IPinML& pins, DigitalDrvStateM1D& value)
    {
      Read(pins, value);

    }
    

    void Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value);
    void Read(const utl_IPinML& pins, DigitalDrvStateM1D& value);
};

void FXHS_DRIVESTATE::Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value)
{

    DigitalDrvModeM1D mode(pins.GetNumPins());
    pMan->GetProperty(DIGITAL_PR_DRVMODE, pins, mode);

    utl_IPinMLIter pi;
    utl_IREnumM1DIter vi (value, pi);
    utl_IREnumM1DIter mi (mode, pi);

    for (pi = pins.Begin() ; !pi.End() ; pi++)
    {
        if (((*mi) == DIGITAL_DRV_MODE_PATTERN) || (((*mi) == DIGITAL_DRV_MODE_ON) && ((*vi) != DIGITAL_DRV_STATE_OFF)))
        {
            if (pMan->GetSimulation())
                SetCache((*pi).GetInstance(), *vi);

            switch(*vi) {
            case DIGITAL_DRV_STATE_OFF:
                evWrite(FAFMTMD, *pi, 0x800);
                break;
            case DIGITAL_DRV_STATE_LOW:
                evWrite(FAFMTMD, *pi, 0xE00);
                break;
            case DIGITAL_DRV_STATE_HIGH:
                evWrite(FAFMTMD, *pi, 0xF00);
                break;
            default:
                UTL_ReportError(UTL_ERR_INTERNAL,"Invalid value not detected at Validation step", *pi, UTL_VOID, __FILE__, __LINE__);
                break;
            }
        }
    }
}

void FXHS_DRIVESTATE::Read(const utl_IPinML& pins, DigitalDrvStateM1D& value)
{
    DigitalDrvModeM1D mode(pins.GetNumPins());
    //with property cache disabled obtains calls DRIVEMODE::Read()
    pMan->GetProperty(DIGITAL_PR_DRVMODE, pins, mode);

    utl_IPinMLIter pi;
    utl_IRWEnumM1DIter vi (value, pi);
    utl_IRWEnumM1DIter mi (mode, pi);

    for (pi = pins.Begin() ; !pi.End() ; pi++)
    {
        switch(*mi)
        {
            case DIGITAL_DRV_MODE_OFF:
                *vi = DIGITAL_DRV_STATE_OFF;
                break;

            case DIGITAL_DRV_MODE_LOW:
                *vi = DIGITAL_DRV_STATE_LOW;
                break;

            case DIGITAL_DRV_MODE_HIGH: 
                *vi = DIGITAL_DRV_STATE_HIGH;
                break;

            case DIGITAL_DRV_MODE_ON:
            case DIGITAL_DRV_MODE_PATTERN:
                // Read from cache in simulator mode
                if (pMan->GetSimulation())
                    *vi = GetCache((*pi).GetInstance());
                else 
                {
                    unsigned read_value; evRead(FAFMTMD, *pi, read_value);
                    switch (read_value>>12 & 0x3) //IO, HL fields 
                    {
                        case 0x2: //IO = 1, HL = 0
                            *vi = DIGITAL_DRV_STATE_LOW;
                            break;
                        case 0x3://IO = 1, HL = 1
                            *vi = DIGITAL_DRV_STATE_HIGH;
                            break;
                        case 0x0://IO = 0, HL = 0
                        case 0x1://IO = 0, HL = 1
                            *vi = DIGITAL_DRV_STATE_OFF;   // Return for DIGITAL_DRV_MODE_PATTERN. Should never return for DIGITAL_DRV_MODE_ON
                            break;
                    }
                }
                break;

            default: 
                UTL_ReportError(UTL_ERR_INTERNAL,"Invalid value read from Drive Mode cache or hardware", *pi, UTL_VOID, __FILE__, __LINE__); 
        }
    }
}

// ***************************************************************************** 
// FXHS_COMPARESTATE Property

class FXHS_COMPARESTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
    friend class FXHS_TESTPIN;
public:
    FXHS_COMPARESTATE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
                        DIGITAL_PR_CMPSTATE,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_NORMAL),
                        XS_NUM_DIGITAL_CHANNELS,
                        DIGITAL_CMP_STATE_UNKNOWN)
    {
        AddConstraint(DIGITAL_CMP_STATE_FLOAT);
        AddConstraint(DIGITAL_CMP_STATE_REVERSE);
        AddConstraint(DIGITAL_CMP_STATE_LOW);
        AddConstraint(DIGITAL_CMP_STATE_HIGH);
    }

    void Read(const utl_IPinML& pins, DigitalCmpStateM1D& value); 

private:

    DIGITAL_CMP_STATE Read(const utl_PinSRec& pin)
    {
        unsigned value; 
        evRead(FAFMTMD, pin, value);
        switch (value>>14 & 0x3) //RH, RL fields 
        {
            case 0x1: //RH 0, RL = 1
                return DIGITAL_CMP_STATE_LOW;
            case 0x2://RH 1, RL = 0
                return DIGITAL_CMP_STATE_HIGH;
            case 0x0://RH 0, RL = 0
                return DIGITAL_CMP_STATE_FLOAT;
            case 0x3://RH 1, RL = 1
            default: //to supress warning message
                return DIGITAL_CMP_STATE_REVERSE;
        }
    }

};

void FXHS_COMPARESTATE::Read(const utl_IPinML& pins, DigitalCmpStateM1D& value)
{
    utl_IPinMLIter pi;
    utl_IRWEnumM1DIter vi (value, pi);

    for (pi = pins.Begin() ; !pi.End() ; pi++)
    {
        *vi = Read(*pi);
    }
}

//***********************************************************************************************

// FXHS_TESTSTATE Property

class FXHS_TESTSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
public:
    FXHS_TESTSTATE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(        
                        DIGITAL_PR_TESTSTATE, 
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ ),
                        XS_NUM_DIGITAL_CHANNELS,
                        DIGITAL_CMP_STATE_UNKNOWN) 
    {
        AddConstraint(DIGITAL_CMP_STATE_FLOAT);
        AddConstraint(DIGITAL_CMP_STATE_REVERSE);
        AddConstraint(DIGITAL_CMP_STATE_LOW);
        AddConstraint(DIGITAL_CMP_STATE_HIGH);
    }

};


//*********************************************************************************************

class FXHS_TESTPIN : public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
public:
    FXHS_TESTPIN () : UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(        
                        DIGITAL_PR_TESTPIN, 
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE|UTL_PROPERTY_WITHOUT_CACHE),
                        XS_NUM_DIGITAL_CHANNELS,
                        TM_PASS) 
    {
    }

    void Read(const utl_IPinML &pins, TMResultM1D& value);
};

void FXHS_TESTPIN::Read(const utl_IPinML &pins, TMResultM1D& value)
{
    utl_IPinMLIter pi;
    utl_IRWEnumM1DIter vi(value, pi);

    FXHS_TESTSTATE* testStateProp = static_cast<FXHS_TESTSTATE*>(pMan->GetPropertyInstance(DIGITAL_PR_TESTSTATE));
    FXHS_COMPARESTATE* cmpStateProp = static_cast<FXHS_COMPARESTATE*>(pMan->GetPropertyInstance(DIGITAL_PR_CMPSTATE));

    for (pi = pins.Begin(); !pi.End(); pi++)
    {
        DIGITAL_CMP_STATE test_state = testStateProp->GetCache((*pi).GetInstance());
        DIGITAL_CMP_STATE read_state = cmpStateProp->Read(*pi);

        *vi = read_state == test_state ? TM_PASS : TM_FAIL;
    }
}

void FXHS_DRIVER::InitializePinStates()
{
    pMan = GetPropertyManager();

    RegisterProperty (new FXHS_DRIVESTATE ());
    RegisterProperty (new FXHS_COMPARESTATE ());
    RegisterProperty (new FXHS_TESTSTATE ());
    RegisterProperty (new FXHS_TESTPIN ());
}
