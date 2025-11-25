// ***************************************************************************** 
// mp_digital_misc.cpp
// This is the physical driver for the misc functionality of the mp digital. 
// ***************************************************************************** 

#include "mp_digital.h"
#include "support_lib/mp_digital/pattern_support/MP_Pattern.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"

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
// MP_MC_DATA Property
// ***************************************************************************** 

                       
class MP_MC_DATA : public  UTL_PROPERTY_STRUCT  
{
public:
    MP_MC_DATA () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_MC_DATA,
                        GetUsageFlags(false, true, true, true, false, false, false)
                        )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void MP_MC_DATA::Write(const UTL_GENERIC_STRUCT& value)
{
    const UTL_ModCounterStruct* pValue = dynamic_cast<const UTL_ModCounterStruct*>(&value);
    
    // get digital setup pins of my instrument type
    UTLDigitalSetupSupport setup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    const PinML pins = setup.GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter( MP_DIGITAL_DRIVER::GetHwAttrFilter() );
    utl_IPinMLIter iter = iPins.Begin();
    if (iter.End()) return;


    // MP only supports Task1 and Task2  versions of this property.
    switch (pValue->Task) 
    {
        case 1: 
            MP_PatternManager::Instance()->ModifyLoopCounter(*pValue, MP_DIGITAL_DRIVER::Get_MP_HWType()); //SPR 134507  PHX supports only dd1096_32
            break;
        case 2:
            MP_PatternManager::Instance()->ModifyRepeatCounter(*pValue, MP_DIGITAL_DRIVER::Get_MP_HWType()); //SPR 134507  PHX supports only dd1096_32
            break;
        default:
        {
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                       "Error with ModifyCounter(): Task is not supported by MP type.");
    
        }
    }
       
    return;
}

bool MP_MC_DATA::Validate(const UTL_GENERIC_STRUCT& value) const
{

    UTL_ModCounterStruct* pValue = (UTL_ModCounterStruct*)&value;
    // Here do basic error checking

    bool retStatus = true;
    // Validate here..
    return retStatus;
}

// ***************************************************************************** 
// This property allows the digital type driver to report to the global
// driver the partner pins in mux mode.
//
// Inputs:
//   pin - the pin whose partner pins are requested
//   UTL_MUX_PIN_GROUP_STRUCT.site - the displayable site
// Outputs:
//   UTL_MUX_PIN_GROUP_STRUCT.partnerPinsVector - array of pins grouped for mux mode
//   UTL_MUX_PIN_GROUP_STRUCT.masterPin - master of the group. This could be the input pin or one of the pins in the returned vector
// ***************************************************************************** 

class MP_MUX_PIN_GROUP : public  UTL_PROPERTY_STRUCT_PINML
{
public:
  MP_MUX_PIN_GROUP() :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_MUX_PIN_GROUP,
			      static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) {
  }
  void Read(const utl_IPinML& pin, UTL_GENERIC_STRUCT& value);
};

void MP_MUX_PIN_GROUP::Read(const utl_IPinML& pin, UTL_GENERIC_STRUCT& value)
{
    LTXC::MP::WFCompiler *wfc = LTXC::MP::WFCompilerManager::Instance() -> GetActiveWFCompiler();
    if (wfc != NULL)
        wfc->ReportXORPartnerPins(pin, value);
    return;    
}
void MP_DIGITAL_DRIVER::InitializeMisc()
{
    pMan = GetPropertyManager();
    // RegisterProperty calls should start here.
    RegisterProperty (new MP_MC_DATA());     
    RegisterProperty (new MP_MUX_PIN_GROUP());
}


