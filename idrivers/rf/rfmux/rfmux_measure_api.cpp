/*
 * @file rfmux_measure_api.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Joao Mendes               06/20/2023           Implementation of SetAttenUser() API and measure driver application
 *@author Venkat Kandasamy          05/30/2023           Added UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF support.
 *@author Venkat Kandasamy          05/23/2023           Moved from rfmux_props.cpp, Only add measure specific API's into this file.
 *
 */

#include "rfmux_config.h" // first include to assure can build standalone
#include "rfmux_measure_api.h" // first include to assure can build standalone
#include "rfmux_module.h"
#include "rfmux_hardware.h"
#include "rfmux_cache_manager.h"
#include "UTLSerMapIterSupport.h" 
#include "dev/UTLRFSetupManager.h"
#include "../support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "rfmux_global_init.h"
#include "support_lib/data_buffer/namedBufferSupport.h" // For PinMapContext support.

using namespace LTXC;
using namespace RFMUX;
using namespace UTL;

namespace
{
    RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MEASURE_SUPPORT::get()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_MEASURE_SUPPORT &RFMUX_MEASURE_SUPPORT::get()
{
    static RFMUX_MEASURE_SUPPORT *self(new RFMUX_MEASURE_SUPPORT);
    return *self;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MEASURE_SUPPORT::getRFMUXResourceNums()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::vector<int> RFMUX_MEASURE_SUPPORT::GetRFMUXResourceNums()
{
    std::vector<int> rsrcNums;
    for (auto elem : msrPathCalfactor) 
    {
        if (resourceToModuleSectMap.find(elem.first) == resourceToModuleSectMap.end())
         continue;
        
        int modSect = resourceToModuleSectMap[elem.first];
        
        //only add to list the current active pin of that module section
        if (activeResourceInModuleSect[modSect] == elem.first)
            rsrcNums.push_back(elem.first);
    }
    return rsrcNums;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MEASURE_SUPPORT::SetMeasurePath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_MEASURE_SUPPORT::SetMeasurePath(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value, bool isUserMeasure)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MEASURE_SETUP::SetMeasurePath()" << std::endl; 

    const UTL_RF_MEASURE_STRUCT& stMsr = (const UTL_RF_MEASURE_STRUCT&)value;
    const UTL_RF_USER_MEASURE_STRUCT& stUserMsr = (const UTL_RF_USER_MEASURE_STRUCT&)value;
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_freq(isUserMeasure? stUserMsr.Frequency : stMsr.Frequency, i_pin);

    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        const utl_PinSRec &psrec(*i_pin);
        const int portChan(psrec.GetBoardChannel());
       
        //if base pin, no change in level
        if (portChan < RFMUX_FIRST_PORT)
        {
            //if reference port being used, switch PME module back to bypass
            if (portChan >= 25 && portChan <= 32)
            {
                RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portChan+8);
                RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portChan+8);
                RFMUX_MODULE* mod = RFMUX_HARDWARE::get().GetModule(moduleUsed);

                if (mod)
                    mod->setModSectionInput(hwc, modSection, RF_MUX_BYPASS);
            }
            continue;
        }

        // #2. connect switches of module here
        RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portChan);
        RFMUX_MODULE* mod = RFMUX_HARDWARE::get().GetModule(moduleUsed);
        RF_PORT modOutputLeg = (RF_PORT)RFMUX_MOD_OUTPUT_FROM_PIN(portChan);

        RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portChan);
        
        double userDSA = cacheMan.AttenUserDSA->GetUserAtten(portChan);
        
        if (!mod)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PORTEXP Module supporting this RF pin not found in the system", UTL_VOID, NO_SITES, "Pin Number", IntS(portChan), "Module Number", EnumS<RF_MODULE>(moduleUsed), __FILE__, __LINE__);
            return false;
        }

        mod->setModSectionMux(hwc, modSection, modOutputLeg, userDSA);
        
    }
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MEASURE_SUPPORT::GetMeasureDSACalfactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_MEASURE_SUPPORT::GetMeasureDSACalfactor(int portNum, double freq, int dsaStep)
{
    if (dsaStep < 0 || dsaStep > 64)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid User DSA Step for measure", UTL_VOID, NO_SITES, "Instrument", StringS("PORTEXP"), "Min DSA Step", IntS(0), "Max DSA Step", IntS(64), "Selected DSA Step", IntS(dsaStep), __FILE__, __LINE__);
        return -1;
    }
    if (dsaStep == 0)
        return 0.0;

    //get Measure DSA Calfactors
    double* cf_msrDSA = RFMUX_HARDWARE::get().GetCalObj()->Get(RFMUX_SCALAR_MEASURE_RF_DSA_DELTA_GAIN, portNum/*port Number*/, 1, 0, 0, 0, 0, 0, 0, freq);

    double result = 0.0;
    
    if (cf_msrDSA) 
        result = cf_msrDSA[dsaStep];

    return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MEASURE_SUPPORT::GetNominalCalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_MEASURE_SUPPORT::GetNominalCalFactors(const unsigned int portNum, const double frequency)
{
    double userAtten = cacheMan.AttenUserDSA->GetUserAtten(portNum);
        
    return GetNominalPathLoss(frequency, false, false) - userAtten;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_MEASURE_SUPPORT::GetBasePinML()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_MEASURE_SUPPORT::GetBasePinML(const PinML& overlayPins, unsigned short setupType, PinML& basePins)
{
    UTL_RF_SETUP_MANAGER *RFSetupManager = UTL_RF_SETUP_MANAGER::GetRFSetupManager();
    if(RFSetupManager)
    {
        //save the current selection and put it back
        PinML currentPin = RFSetupManager->GetCurrentPin(setupType);
        
        RFSetupManager->FindPin(overlayPins, setupType, true);
        basePins = RFSetupManager->GetCurrentPin(setupType);
        
        RFSetupManager->SelectPin(currentPin, setupType, false);
    } 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_MEASURE_SETUP::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // trace
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MEASURE_SETUP::Write()" << std::endl;

    // > update calfactor map used by base driver to account for RFMUX loss
    // > make HW connection from PME Pin to Base Ref Port
    RFMUX_MEASURE_SUPPORT::get().SetMeasurePath(pins, value, false);

    RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);
    Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_USER_MEASURE_SETUP::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_USER_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_USER_MEASURE_SETUP::Write()" << std::endl;

    // > update calfactor map used by base driver to account for RFMUX loss
    // > make HW connection from PME Pin to Base Ref Port
    RFMUX_MEASURE_SUPPORT::get().SetMeasurePath(pins, value, true);

    RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);
    Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_DIG_MEASURE_SETUP::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_DIG_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MEASURE_SETUP::Write()" << std::endl;  
    
    Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_MEASURE_START::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_MEASURE_START::Write(utl_IPinML const &pins, int const &value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_USER_MEASURE_SETUP::Write()" << std::endl;  
    
    Xfer_PROPERTY_INT_PINML::Write(pins, value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_ENVELOPE_POWER::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_ENVELOPE_POWER::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MEASURE_SETUP::Write()" << std::endl;  
    
    //const UTL_RF_ENVELOPE_POWER_STRUCT& st = (const UTL_RF_ENVELOPE_POWER_STRUCT&)value;
    //Xfer_PROPERTY_STRUCT_PINML::Write(pins, UTL_RF_ENVELOPE_POWER_STRUCT(st.Task, st.Window, st.Hold, st.Ratio));
    Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_FREQUENCY_DOMAIN_READ::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_FREQUENCY_DOMAIN_READ::Read (const utl_IPinML& pins, FloatM2D& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_FREQUENCY_DOMAIN_READ::Read()" << std::endl;  
    
    Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_TIME_DOMAIN_READ::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_TIME_DOMAIN_READ::Read (const utl_IPinML& pins, FloatM2D& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_TIME_DOMAIN_READ::Read()" << std::endl;  
    
    Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_MEASURE_READ::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_MEASURE_READ::Read (const utl_IPinML& pins, FloatM1D& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MEASURE_READ::Read()" << std::endl;  
    
    //get read value from base driver, then apply loss of RFMUX path
    Xfer_PROPERTY_FLOAT_PM1D::Read(pins, value);
    
    	// loop pins
	/*utl_IPinMLIter i_pin;
	utl_IRWFloatM1DIter i_value(value, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
        // get pin info
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();

        double pinFreq = cacheMan.MeasureFrequency->GetCache(instance);
        double pathLoss = RFMUX_MEASURE_SUPPORT::get().getMuxPathLoss(port, pinFreq);
        
        (*i_value) = (*i_value) + pathLoss;
    }*/

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_MEASURE_FREQUENCY::Validate()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_MEASURE_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MEASURE_FREQUENCY::Validate()" << std::endl;  
    
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_MEASURE_FREQUENCY::GetConstraints()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_MEASURE_FREQUENCY::GetConstraints(double& mini, double& maxi) const
{
    mini = 0.0e9; 
    maxi = 12.0e9; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_LO_FREQUENCY::Validate()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_LO_FREQUENCY::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_LO_FREQUENCY::Validate()" << std::endl;  
    
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_LO_FREQUENCY::GetConstraints()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_LO_FREQUENCY::GetConstraints(double& mini, double& maxi) const
{
    mini = 10e6;
    maxi = 8.5e9;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF::Validate()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF::Validate()" << std::endl;  
    
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF::Write()" << std::endl;  
        
   	PinML digPins = GlobalInit::get().setupMgr->GetDIGPins();
    LTXC::NamedBuffer::NamedBufferSupp::PinMapContext nbufPinContext;
    utl_IPinML digIPins(UTL_GetInternalPinML(digPins));
    utl_IPinMLIter i_pin;
	for(i_pin = pins.Begin(); !i_pin.End(); ++i_pin) 
	{         
        nbufPinContext.addMapping(*i_pin, digIPins.GetPinRec(i_pin->GetSite(), i_pin->GetPinIndex()));
    }
    
    nbufPinContext.registerMap(); // Map auto deregisters when going away.
    
    Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_RF_CALFACTOR::Validate()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_RF_CALFACTOR::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_RF_CALFACTOR::Validate()" << std::endl;  
    
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_RF_CALFACTOR::GetConstraints()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_RF_CALFACTOR::GetConstraints(double& mini, double& maxi) const
{
    mini = -64;
    maxi = 64;
}

void UTL_RFMUX_PR_READ_RF_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_READ_RF_CALFACTORS::Read()" << std::endl;  
  
    RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);   
    Xfer_PROPERTY_FLOAT_PM1D::Read(pins, value);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_READ_CALFACTORS::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_READ_CALFACTORS::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_READ_CALFACTORS::Write()" << std::endl;  
    
    const UTL_RF_READ_CALFACTOR_STRUCT& st = (const UTL_RF_READ_CALFACTOR_STRUCT&)value;
    



    // if reading calfactor of Vector2P or Swept2P, convert Pin2 to base pin and pass that down
    if (st.Task == UTL_RF_PR_READ_2PORTVECTOR_CALFACTOR_TASK || st.Task == UTL_RF_PR_READ_2PORTSWEPT_CALFACTOR_TASK)
    {
        PinML basePins;                    
        RFMUX_MEASURE_SUPPORT::get().GetBasePinML(st.Pin2, RF_SETUP_MEASURE, basePins);

        Xfer_PROPERTY_STRUCT_PINML::Write(pins, UTL_RF_READ_CALFACTOR_STRUCT(st.Task,
                                                                             st.Frequency,
                                                                             st.Frequencies,
                                                                             st.Bandwidths,
                                                                             st.NoiseCalfactorType,
                                                                             basePins[0], /*Pin2 base pin*/
                                                                             st.Elements));
    }
    else
    {
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
    }
}
