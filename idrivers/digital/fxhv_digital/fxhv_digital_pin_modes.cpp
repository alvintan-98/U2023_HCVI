// fxhv_digital_pin_mjodes.cpp
// This is the physical driver for the pinmodes syntax of the FXHV digital. 
// ***************************************************************************** 
#define TPA 1
#include <tester_config.h>

#include <UnisonDriver.h>
#include "fxhv_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include <FX1_tester_specific.hxx>

#include "XS_Utilities.h"
#include "rtts_stubs.h"

extern EV_TpaDConfig& ev_conf;

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 
// FXHV_DRIVEMODE Property

class FXHV_DRIVEMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
public:
    FXHV_DRIVEMODE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> (        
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

void FXHV_DRIVEMODE::Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value)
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

void FXHV_DRIVEMODE::Read(const utl_IPinML& pins, DigitalDrvModeM1D& value)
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
// FXHV_COMPAREMODE Property

class FXHV_COMPAREMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>
{
public:
    FXHV_COMPAREMODE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>(        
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

void FXHV_COMPAREMODE::Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value)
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

void FXHV_COMPAREMODE::Read(const utl_IPinML& pins, DigitalCmpModeM1D& value)
{ 
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter(value, piter);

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
// FXHV_LOADMODE Property

class FXHV_LOADMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
    FXHV_LOADMODE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>(        
                        DIGITAL_PR_LOADMODE, 
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE),
                        XS_NUM_DIGITAL_CHANNELS,
                        DIGITAL_LD_MODE_OFF) 
    {
        AddConstraint(DIGITAL_LD_MODE_OFF);
        AddConstraint(DIGITAL_LD_MODE_ACTIVE_LOAD);
        //DIGITAL_LD_MODE_VTT mode is not supported so in case of input parameter it should
        //generate an error.
        //AddConstraint(DIGITAL_LD_MODE_VTT); 
    }

    void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalLoadModeM1D& value);

};

void FXHV_LOADMODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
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
            /*case DIGITAL_LD_MODE_VTT: not supported
                evWrite(PEMODE, *piter, 0x20600);
                break;*/
            default:
                break;
        }
    }
}

void FXHV_LOADMODE::Read(const utl_IPinML& pins, DigitalLoadModeM1D& value)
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
            /*case 0x00200:                           //
                *viter = DIGITAL_LD_MODE_VTT;         //    0     2
                break;                                // DIGITAL_LD_MODE_VTT mode is not supported*/ 
            default:
                *viter = DIGITAL_LD_MODE_OFF;
        }
    }
}

// ***************************************************************************** 
// FXHV_DIFFMODE Property

class FXHV_DIFFMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DIFF_MODE>
{
public:
    FXHV_DIFFMODE () : UTL_PROPERTY_ENUM_PM1D<DIGITAL_DIFF_MODE>(        
        DIGITAL_PR_DIFFMODE, 
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE),
        XS_NUM_DIGITAL_CHANNELS,
        DIGITAL_DIFF_NONE) 
    {
        // DIGITAL_DIFF_INPUT and DIGITAL_DIFF_BIDIRECT is not supported , so
        // in case of input params it should rise an error message
        //AddConstraint(DIGITAL_DIFF_INPUT);
        AddConstraint(DIGITAL_DIFF_OUTPUT);
        //AddConstraint(DIGITAL_DIFF_BIDIRECT);
        AddConstraint(DIGITAL_DIFF_NONE);
    }
    
    void Write(const utl_IPinML& pins, const DigitalDiffModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalDiffModeM1D& value);
    bool Validate(const utl_IPinML& pins, const DigitalDiffModeM1D& value) const;
    
private:
    struct DiffMode_PinSRec_Str
    {
        int m_diffMode;             //differential mode
        utl_PinSRec m_pinSRec;
        DiffMode_PinSRec_Str (int diffMode, const utl_PinSRec&pinSRec):
        m_diffMode(diffMode), m_pinSRec(pinSRec){};
        
    };
    
    typedef std::multimap<int, DiffMode_PinSRec_Str> CHANNEL_MAP;
    mutable CHANNEL_MAP chMap;
};

namespace
{
    const char * GetDigitalDiffModeName (DIGITAL_DIFF_MODE mode)
    {
        switch(mode)
        {
            case DIGITAL_DIFF_NONE:
                return "DIGITAL_DIFF_NONE";
            case DIGITAL_DIFF_INPUT:
                return "DIGITAL_DIFF_INPUT";
            case DIGITAL_DIFF_OUTPUT:
                return "DIGITAL_DIFF_OUTPUT";
            case  DIGITAL_DIFF_BIDIRECT:
                return "DIGITAL_DIFF_BIDIRECT";
        }
        return "UNDEFINED_DIFF_MODE";
    }
}

bool FXHV_DIFFMODE::Validate(const utl_IPinML& pins, const DigitalDiffModeM1D& value) const
{
    if (!UTL_PROPERTY_ENUM_PM1D<DIGITAL_DIFF_MODE>::Validate(pins, value))
        return false;
    
    utl_IPinMLIter piter;
    utl_IREnumM1DIter viter (value, piter);
    
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int channel = (*piter).GetInstance();
        
        DiffMode_PinSRec_Str diff_pin(*viter, (*piter));
        chMap.insert(CHANNEL_MAP::value_type( channel - channel & 1, diff_pin));
    }
    
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        
        int channel = (*piter).GetInstance(); 
        //if both odd/even channels from pair are supplied
        if (chMap.count(channel) == 2) 
        {
            CHANNEL_MAP::iterator it = chMap.find(channel); 
            
            CHANNEL_MAP::iterator first_it = it;
            CHANNEL_MAP::iterator second_it = ++it;
            
            DIGITAL_DIFF_MODE mode1 = DIGITAL_DIFF_MODE((*first_it).second.m_diffMode);
            DIGITAL_DIFF_MODE mode2 = DIGITAL_DIFF_MODE((*second_it).second.m_diffMode);
            
            
            // Error when one of the channels from pair is in diff mode, the other is not.
            if( ((mode1 != DIGITAL_DIFF_NONE) && (mode2 == DIGITAL_DIFF_NONE))
               || ((mode2 != DIGITAL_DIFF_NONE) && (mode1 == DIGITAL_DIFF_NONE)) )
            {
                char ErrorBuff[300];
                char pinname1[200] = {0};
                char pinname2[200] = {0};
                
                strncpy(pinname1, (*first_it).second.m_pinSRec.GetPinName(), sizeof(pinname1));
                strncpy(pinname2, (*second_it).second.m_pinSRec.GetPinName(), sizeof(pinname2));
                
                snprintf(ErrorBuff, sizeof(ErrorBuff),
                         "Unable to program differential mode %s on pin %s (slot %d, channel %d, site %d) and %s on pin %s (slot %d, channel %d, site %d). " \
                             "The differential mode selection must be the same for even and odd tester channels.",
                         GetDigitalDiffModeName(mode1), pinname1, channel / PINS_PER_PE, channel % PINS_PER_PE, (*first_it).second.m_pinSRec.GetSite(),
                         GetDigitalDiffModeName(mode2), pinname2, channel / PINS_PER_PE, (channel % PINS_PER_PE) + 1, (*second_it).second.m_pinSRec.GetSite());
                
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , ErrorBuff,
								NO_SITES, UTL_VOID, __FILE__, __LINE__);
                chMap.erase(chMap.begin(), chMap.end());
                return false;
            }
        }
    }
    return true;
}



void FXHV_DIFFMODE::Write(const utl_IPinML& pins, const DigitalDiffModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IREnumM1DIter viter (value, piter);
    
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int channel = (*piter).GetInstance(); 
        //In case both odd/even pair is supplied by user, the one supplid at even channel is
        //given the priority, in case both values are not DIFF_NONE(the opposite case is caught at Validation)
        //Otherwise, when one channel only from an even/odd pair is supplied, the value is written
        //to the even channel
        if (chMap.count(channel - channel%2) == 2 && channel%2 == 1)
            //skip writing, for it's written at channel%2 == 0 condition
            continue;
        
        unsigned reg_value;
        switch(*viter) {
/*            case DIGITAL_DIFF_INPUT:   not supported mode
                // write 001 to DM, 000 to CM 
                reg_value = 0x980000;
                break;*/
            case DIGITAL_DIFF_OUTPUT:
                // write 000 to DM 001 to CM 
                reg_value = 0x890000;
                break;
/*            case DIGITAL_DIFF_BIDIRECT:  not supported mode
                // write 001 to both DM and CM fields
                reg_value = 0x990000;
                break;*/
            case DIGITAL_DIFF_NONE:
                // write 000 to both DM and CM fields
                reg_value = 0x880000;
                break;
        }
        //Writes value to even channel
        tr_write_int(DCLCR, ~(channel - channel%2), reg_value, 0);
    }
    chMap.erase(chMap.begin(), chMap.end());
}

void FXHV_DIFFMODE::Read(const utl_IPinML& pins, DigitalDiffModeM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (value, piter);
    
    for (piter = pins.Begin() ; !piter.End() ; piter++)
    {
        int channel = (*piter).GetInstance();
        
        int e;
        //Read the value from the even channel of the odd/even pair 
        unsigned reg_value = tr_read_int(TPA_0, DCLCR, ~(channel - channel%2), &e);
        switch( reg_value>>16 & 0x77 ) //Check for CM, DM, bits in DCLCR register
        {
/*            case 0x10: //  DM=001, CM=000  not supported mode
                *viter = DIGITAL_DIFF_INPUT;
                break;*/
            case 0x01: //  DM=000, CM=001
                *viter = DIGITAL_DIFF_OUTPUT;
                break;
/*            case 0x11: // DM=001, CM=001 not supported ,ode
                *viter = DIGITAL_DIFF_BIDIRECT;
                break;*/
            case 0x00: //  DM=000, CM=000
                *viter = DIGITAL_DIFF_NONE;
                break;
        }
    }
}

// ***************************************************************************** 

void FXHV_DRIVER::InitializePinModes()
{
    pMan = GetPropertyManager();

    RegisterProperty (new FXHV_DRIVEMODE ());
    RegisterProperty (new FXHV_COMPAREMODE ());
    RegisterProperty (new FXHV_LOADMODE ());
    RegisterProperty (new FXHV_DIFFMODE ());
}
