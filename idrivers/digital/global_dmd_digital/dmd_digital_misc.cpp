// ***************************************************************************** 
// dmd_digital_misc.cpp
// This is the physical driver for the misc functionality of the Diamond digital. 
// ***************************************************************************** 

#include "dmd_digital.h"
#include <CInstrumentManager.h>
#include "DMD_Pattern.h"
#include <time.h>

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 
// DMD_MC_DATA Property
// ***************************************************************************** 

                       
class DMD_MC_DATA : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_MC_DATA () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_MC_DATA,
                        GetUsageFlags(false, true, true, true, false, false, false)
                        )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void DMD_MC_DATA::Write(const UTL_GENERIC_STRUCT& value)
{
    const UTL_ModCounterStruct* pValue = dynamic_cast<const UTL_ModCounterStruct*>(&value);
    // DMD only supports Task1 and Task2  versions of this property.
    switch (pValue->Task) 
    {
        case 1: 
            DMD_PatternManager::Instance()->ModifyLoopCounter(*pValue, DIGITAL_DMD_DRIVER::Get_DD1096_32_HWType()); //SPR 134507  PHX supports only dd1096_32
            break;
        case 2:
            DMD_PatternManager::Instance()->ModifyRepeatCounter(*pValue, DIGITAL_DMD_DRIVER::Get_DD1096_32_HWType()); //SPR 134507  PHX supports only dd1096_32
            break;
        default:
        {
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                       "Error with ModifyCounter(): Task is not supported.");
    
        }
    }
       
    return;
}

bool DMD_MC_DATA::Validate(const UTL_GENERIC_STRUCT& value) const
{

    UTL_ModCounterStruct* pValue = (UTL_ModCounterStruct*)&value;
    // Here do basic error checking

    bool retStatus = true;
    // Validate here..
    return retStatus;
}

void DIGITAL_DMD_DRIVER::InitializeMisc()
{
    pMan = GetPropertyManager();
    // RegisterProperty calls should start here.
    RegisterProperty (new DMD_MC_DATA());     
    
}
