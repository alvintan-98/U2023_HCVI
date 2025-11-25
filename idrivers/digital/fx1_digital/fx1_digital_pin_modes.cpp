// fx1_digital_pin_mjodes.cpp
// This is the physical driver for the pinmodes syntax of the FX1 digital. 
// ***************************************************************************** 
#define TPA 1
#include <tester_config.h>

#include <UnisonDriver.h>
#include "fx1_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include <FX1_tester_specific.hxx>

#include "XS_Utilities.h"

extern EV_TpaDConfig& ev_conf;

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 
// FX1_DRIVEMODE Property

class FX1_DRIVEMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
public:
    FX1_DRIVEMODE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> (        
                        DIGITAL_PR_DRVMODE, 
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE),
                        XS_NUM_DIGITAL_CHANNELS,
                        DIGITAL_DRV_MODE_PATTERN) 
    {
        AddConstraint(DIGITAL_DRV_MODE_PATTERN);
        AddConstraint(DIGITAL_DRV_MODE_LOW);
        AddConstraint(DIGITAL_DRV_MODE_HIGH);
        AddConstraint(DIGITAL_DRV_MODE_OFF);
        AddConstraint(DIGITAL_DRV_MODE_ON);
    }

    void Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalDrvModeM1D& value);
};

void FX1_DRIVEMODE::Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        switch(*viter) {
            case DIGITAL_DRV_MODE_PATTERN:
                evWrite(FAFMTMD, *piter, 0x20);
                break;
            case DIGITAL_DRV_MODE_LOW:
                evWrite(FAFMTMD, *piter, 0x2B);
                break;
            case DIGITAL_DRV_MODE_HIGH:
                 evWrite(FAFMTMD, *piter, 0x2F);
                break;
            case DIGITAL_DRV_MODE_ON:
                 evWrite(FAFMTMD, *piter, 0x23);
                 break;
            case DIGITAL_DRV_MODE_OFF:
                 evWrite(FAFMTMD, *piter, 0x22);
                break;
        }
    }

}

void FX1_DRIVEMODE::Read(const utl_IPinML& pins, DigitalDrvModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        unsigned read_value = ev_conf.GetCachedFAFMTMD((*piter).GetInstance());
        switch (read_value & 0xF) //FRCDAT, FRCDRV fields 
        {
            case 0xB:
                *viter = DIGITAL_DRV_MODE_LOW;
                break;
            case 0xF:
                *viter = DIGITAL_DRV_MODE_HIGH;
                break;
            case 0x3:
                *viter = DIGITAL_DRV_MODE_ON;
                break;
            case 0x2:
                *viter = DIGITAL_DRV_MODE_OFF;
                break;
            case 0x0:
            default:
                *viter = DIGITAL_DRV_MODE_PATTERN;
        }
    }
}

// ***************************************************************************** 
// FX1_COMPAREMODE Property

class FX1_COMPAREMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>
{
public:
    FX1_COMPAREMODE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>(        
                        DIGITAL_PR_CMPMODE, 
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE),
                        XS_NUM_DIGITAL_CHANNELS,
                        DIGITAL_CMP_MODE_PATTERN) 
    {
        AddConstraint(DIGITAL_CMP_MODE_PATTERN);
        AddConstraint(DIGITAL_CMP_MODE_MASK);
        AddConstraint(DIGITAL_CMP_MODE_ACTIVE);
        AddConstraint(DIGITAL_CMP_MODE_FLOAT);
    }

    void Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalCmpModeM1D& value);
};

void FX1_COMPAREMODE::Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter viter (value, piter);
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int t_pin = (*piter).GetInstance();
        switch(*viter) {
            case DIGITAL_CMP_MODE_PATTERN:
                evReg.Write(FAFMTMD, t_pin, 0x00200000); 
                evReg.Write(FAPFMSK, t_pin, 0); 
                break;
            case DIGITAL_CMP_MODE_MASK:
                evReg.Write(FAFMTMD, t_pin, 0x00230000);
                break;
            case DIGITAL_CMP_MODE_ACTIVE:
                evReg.Write(FAFMTMD, t_pin, 0x00220000); //sets MF bit to inhibit float strobes and windows
                evReg.Write(FAPFMSK, t_pin, 0); 
                break;
            case DIGITAL_CMP_MODE_FLOAT:
                evReg.Write(FAFMTMD, t_pin, 0x00210000); //sets MA bit to inhibit active strobes and windows
                evReg.Write(FAPFMSK, t_pin, 0); 
                break;       
        }
    }
}

void FX1_COMPAREMODE::Read(const utl_IPinML& pins, DigitalCmpModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        unsigned fafmtmd_value, fapfmsk_value;
        evRead(FAFMTMD, *piter, fafmtmd_value);
        evRead(FAPFMSK, *piter, fapfmsk_value);
        switch ((fafmtmd_value >> 16) & 0x3)
        {
        case 0x0:
            *viter = DIGITAL_CMP_MODE_PATTERN;
            break;
        case 0x1:
            *viter = DIGITAL_CMP_MODE_FLOAT;
            break;
        case 0x2:
            *viter = DIGITAL_CMP_MODE_ACTIVE;
            break;
        case 0x3:
            *viter = DIGITAL_CMP_MODE_MASK;
            break;
        }
        if (fapfmsk_value)
            *viter = DIGITAL_CMP_MODE_MASK;
    }
}

// ***************************************************************************** 
// FX1_LOADMODE Property

class FX1_LOADMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
    FX1_LOADMODE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>(        
                        DIGITAL_PR_LOADMODE, 
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE),
                        XS_NUM_DIGITAL_CHANNELS,
                        DIGITAL_LD_MODE_OFF) 
    {
        AddConstraint(DIGITAL_LD_MODE_OFF);
        AddConstraint(DIGITAL_LD_MODE_ACTIVE_LOAD);
        AddConstraint(DIGITAL_LD_MODE_VTT);
    }

    void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalLoadModeM1D& value);

};

void FX1_LOADMODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter viter (value, piter);

    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        switch(*viter) {
            case DIGITAL_LD_MODE_ACTIVE_LOAD:
                evWrite(PEMODE, *piter, 0x30400);
                break;
            case DIGITAL_LD_MODE_OFF:
                evWrite(PEMODE, *piter, 0x30600);
                break;
            case DIGITAL_LD_MODE_VTT:
                evWrite(PEMODE, *piter, 0x20600);
                break;
            default:
                break;
        }
    }
}

void FX1_LOADMODE::Read(const utl_IPinML& pins, DigitalLoadModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (value, piter);

    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        unsigned reg_value; evRead(PEMODE, *piter, reg_value);
        switch( reg_value & 0x10300 )                 // Check for RL & LOAD bits in PEMODE register
        {                                             //   RL  LOAD
            case 0x10000:                             //   --  ----
                *viter = DIGITAL_LD_MODE_ACTIVE_LOAD; //    1     0  
		break;                                // 
            case 0x10200:                             //
                *viter = DIGITAL_LD_MODE_OFF;         //    1     2
                break;                                //
            case 0x00200:                             //
                *viter = DIGITAL_LD_MODE_VTT;         //    0     2
                break;                                //
            default:
                *viter = DIGITAL_LD_MODE_OFF;
        }
    }
}


// ***************************************************************************** 

void FX1_DRIVER::InitializePinModes()
{
    pMan = GetPropertyManager();

    RegisterProperty (new FX1_DRIVEMODE ());
    RegisterProperty (new FX1_COMPAREMODE ());
    RegisterProperty (new FX1_LOADMODE ());
}
