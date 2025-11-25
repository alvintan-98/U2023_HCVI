/*
 * @file rfmux_vector_api.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          05/23/2023           Created, Only add vector specific API's into this file.
 *
 */
#include "rfmux_config.h" 
#include "rfmux_module.h" 
#include "rfmux_hardware.h"
#include "rfmux_global_init.h"
#include "rfmux_vector_api.h"
#include "rfmux_measure_api.h"
#include "rfmux_cache_manager.h"
#include "rfmux_measure_api.h"

using namespace LTXC;
using namespace RFMUX;
using namespace UTL;

void UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_READ::Read()" << std::endl;

    Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value);  
}

bool UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_SETUP::Validate()" << std::endl;  

    return (Xfer_PinBase::Validate(pins, value));
}

void UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_SETUP::Write()" << std::endl; 
     
    const UTL_RF_VECTOR_MEASURE_STRUCT &st = (const UTL_RF_VECTOR_MEASURE_STRUCT &)value;

    int numPins = pins.GetNumPins();   
    FloatM1D level(numPins, st.Level);
    FloatM1D updatedLevels;   
    if(RFMUXSourceSetup->SetSourcePath(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_TASK, level, st.Frequency, UTL_VOID, UTL_VOID, (RFPerformanceS)RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_UNKNOWN), updatedLevels))
    {  
        RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, UTL_RF_VECTOR_MEASURE_STRUCT(st.Task,
                                          st.ForwardPins,
                                          st.Level,
                                          st.Frequency,
                                          st.DUTGain,
                                          st.ResolutionBandwidth,
                                          st.Averages,
                                          st.Wait,
                                          st.RatioAverages,
                                          st.Path1,
                                          st.Path2));
    }

}


void UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_READ::Read()" << std::endl;
     
    RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);
    RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(UTL_GetInternalPinML(RFMUX_CACHE_MANAGER::get().Vector2PortSetup->m_pins), true);
   
    Xfer_PROPERTY_FLOAT_PM2D::Read(pins, value);
}

bool UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_SETUP::Validate()" << std::endl;  

    const UTL_RF_VECTOR_MEASURE_STRUCT &st = (const UTL_RF_VECTOR_MEASURE_STRUCT &)value;

    PinML baseForwardPins;   
                            
    RFMUX_MEASURE_SUPPORT::get().GetBasePinML(st.ForwardPins, RF_SETUP_MEASURE, baseForwardPins);
    
    return (Xfer_PinBase::Validate(pins, UTL_RF_VECTOR_MEASURE_STRUCT(st.Task,
                                      baseForwardPins,
                                      st.Level,
                                      st.Frequency,
                                      st.DUTGain,
                                      st.ResolutionBandwidth,
                                      st.Averages,
                                      st.Wait,
                                      st.RatioAverages,
                                      st.Path1,
                                      st.Path2)));
}

void UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if(RFMUX_DRIVER::IsDebugActive()) 
     RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_SETUP::Write()" << std::endl; 
     
    const UTL_RF_VECTOR_MEASURE_STRUCT &st = (const UTL_RF_VECTOR_MEASURE_STRUCT &)value;

    int numPins = pins.GetNumPins();
    FloatM1D level(numPins, st.Level);
    FloatM1D updatedLevels; 
    if((RFMUXSourceSetup->SetSourcePath(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_TASK, level, st.Frequency, UTL_VOID, UTL_VOID, (RFPerformanceS)RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_UNKNOWN), updatedLevels)) &&
       RFMUX_MEASURE_SUPPORT::get().SetMeasurePath(UTL_GetInternalPinML(st.ForwardPins),
                                                  UTL_RF_MEASURE_STRUCT(UTL_RF_MEASURE_SETUP_TASK,
                                                  RF_SCALAR,
                                                  FloatM1D(numPins, 0),
                                                  FloatM1D(numPins, 1e9),
                                                  UTL_VOID,
                                                  UTL_VOID,
                                                  UTL_VOID,
                                                  UTL_VOID,
                                                  UTL_VOID,
                                                  UTL_VOID,
                                                  UTL_VOID), false))
    {  
    
        PinML baseForwardPins; 
        RFMUX_MEASURE_SUPPORT::get().GetBasePinML(st.ForwardPins, RF_SETUP_MEASURE, baseForwardPins);
       
        RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(pins);
        RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(UTL_GetInternalPinML(st.ForwardPins));
        
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, UTL_RF_VECTOR_MEASURE_STRUCT(st.Task,
                                          baseForwardPins,
                                          st.Level,
                                          st.Frequency,
                                          st.DUTGain,
                                          st.ResolutionBandwidth,
                                          st.Averages,
                                          st.Wait,
                                          st.RatioAverages,
                                          st.Path1,
                                          st.Path2));
                                          
                                          
        m_pins = st.ForwardPins;
    }

}