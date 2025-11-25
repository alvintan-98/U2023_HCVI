/*
 * @file rfmux_noise_api.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          05/23/2023           Created, Only add noise specific API's into this file.
 *
 */
#include "rfmux_config.h" 
#include "rfmux_module.h" 
#include "rfmux_hardware.h"
#include "rfmux_global_init.h"
#include "rfmux_measure_api.h"
#include "rfmux_noise_api.h"
#include "rfmux_cache_manager.h"

using namespace LTXC;
using namespace RFMUX;
using namespace UTL;

namespace
{
    RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
}

void UTL_RFMUX_PR_SOURCE_NOISE_SETUP::GetConstraints(double& mini, double& maxi) const
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SOURCE_NOISE_SETUP::GetConstraints()" << std::endl;
      
}

void UTL_RFMUX_PR_SOURCE_NOISE_SETUP::Write(const utl_IPinML& pins, const FloatM1D& frequency)
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SOURCE_NOISE_SETUP::Write()" << std::endl;
     
     RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);
     
    //set the source mux path on the PortEXP module and call the RedDragon
    SetNoiseSourcePath(pins, frequency);
    Xfer_PROPERTY_FLOAT_PM1D::Write(pins, frequency);
}

double UTL_RFMUX_PR_SOURCE_NOISE_SETUP::GetNoiseSourceDSACalfactor (const int port, const double freq)
{
    double *cf_rfmux = RFMUX_HARDWARE::get().GetCalObj()->Get(RFMUX_NOISE_SOURCE, port, 0, 0, 0, 0, 0, 0, 0, freq);

    if(!cf_rfmux)
    {
        char key[100];
        sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", port,0,0,0,0,0,0,0);  
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Noise Calfactor", UTL_VOID, NO_SITES, "Port:0:0:0:0:0:0", StringS(key), "Frequency", FloatS(freq), __FILE__, __LINE__);
        return 0; 
    }
    
    return cf_rfmux[1];
}

void UTL_RFMUX_PR_SOURCE_NOISE_SETUP::SetNoiseSourcePath(const utl_IPinML &pins, const FloatM1D& frequency)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_frequency(frequency, i_pin);

    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        const utl_PinSRec &psrec(*i_pin);
        const int portChan(psrec.GetBoardChannel());
        RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portChan);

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

        RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portChan);
        RFMUX_MODULE *mod = RFMUX_HARDWARE::get().GetModule(moduleUsed);
        RF_PORT modOutputLeg = (RF_PORT)RFMUX_MOD_OUTPUT_FROM_PIN(portChan);

        if (!mod)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PORTEXP Module supporting this RF pin not found in the system", UTL_VOID, NO_SITES, "Pin Number", IntS(portChan), "Module Number", EnumS<RF_MODULE>(moduleUsed), __FILE__, __LINE__);
            return;
        }

        //connect mux path
        mod->setModSectionMux(hwc, modSection, modOutputLeg);

        // set PortExp DSA to Noise DSA CF
        double noise_CF_DSA = 6.0; // nominal value
        if (!(cacheMan.NominalCalFactor->GetCache() & RF_NOISE_SRC))
        {
            noise_CF_DSA = cacheMan.SourceNoiseSetup->GetNoiseSourceDSACalfactor(portChan, *i_frequency);
        }
        mod->setDSA(hwc, modSection, modOutputLeg, noise_CF_DSA);
    }
}

void UTL_RFMUX_PR_NOISE_SOURCE::Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise)
{
   if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_NOISE_SOURCE::Write()" << std::endl;

     Xfer_PROPERTY_ENUM_PM1D::Write(pins, noise);
}

void UTL_RFMUX_PR_NOISE_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
   if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_NOISE_MEASURE_READ::Read()" << std::endl;
 
    Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value);
}


void UTL_RFMUX_PR_NOISE_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
   if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_NOISE_MEASURE_SETUP::Write()" << std::endl; 
     
    //set the measure mux path on the PortEXP module and call the RedDragon
    int numPins = pins.GetNumPins();
    const UTL_RF_NOISE_MEASURE_STRUCT &st = (const UTL_RF_NOISE_MEASURE_STRUCT &)value;    
    RFMUX_MEASURE_SUPPORT::get().SetMeasurePath(pins, UTL_RF_MEASURE_STRUCT(UTL_RF_MEASURE_SETUP_TASK,
                                    RF_SCALAR,
                                    FloatM1D(numPins, 0),
                                    st.Frequency,
                                    UTL_VOID,
                                    UTL_VOID,
                                    UTL_VOID,
                                    UTL_VOID,
                                    UTL_VOID,
                                    UTL_VOID,
                                    UTL_VOID), false);
                                    
    PinML basePins;                           
    RFMUX_MEASURE_SUPPORT::get().GetBasePinML(st.SrcPins, RF_SOURCE_NOISE, basePins);
    
    RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);    
    RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(UTL_GetInternalPinML(st.SrcPins));
    
    Xfer_PROPERTY_STRUCT_PINML::Write(pins, UTL_RF_NOISE_MEASURE_STRUCT(st.Task,
                                                                        st.Frequency,
                                                                        st.SrcFrequency,
                                                                        basePins,
                                                                        st.DUTGain,
                                                                        st.Averages,
                                                                        st.LOMode,
                                                                        st.NoiseMode));
}


