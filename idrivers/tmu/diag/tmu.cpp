//------------------------------------------------------------------------------------------------------------------------------------
// tmu.cpp    TMU APPS DRIVER
//------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic Time Measurement Unit (TMU) instrument driver defines the APIs for all of the TMU physical instrument drivers.
// The strategy is to have the generic driver provide the superset of all TMU functions, and have the phyical 
// drivers ignore APIs that they cannot support.
// This module implements a set of TMU properties that represent atomic parameters to a TMU instrument,
// amd a set of APIs that breakdown a users function into property values.  The physical driver then builds
// hardware manipulation APIs from the properties.
// This scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
// 
// IMPLEMENTATION:
// Data classes:
// TMU_PR is the set of TMU properties.
// TMU parameter enums which work with the generic APIs.
// UTL_TMU class contains the API for Unison users.
// Initializes property names and IDs for generic and all physical drivers.
// All generic APIs.
//
// KRL 01-Aug-09  Added xseries and diamond support 
// PMM 31-Mar-08
//------------------------------------------------------------------------------------------------------------------------------------


#include "UnisonDriver.h"
#include "tmu_driver.h"
#include <UTLWaitTimeCollector.h>

#include <UTL_TracerExtensions.h>
#include <UTL_ModelSupport.h>


PinML CurrentTmuTestPins = UTL_VOID;
PinML CurrentTmuRefPins  = UTL_VOID;   
PinML CurrentTmuTrigPins = UTL_VOID;
bool  CurrentTmuPinsFromGDT = false;


const   char *TMU_VERSION   =   BUILD_ID;

extern TMU_DRIVER* TMUDriver;
static UTL_DELAY_MANAGER*    DelayManager       = UTL_DELAY_MANAGER::GetDelayManager();
extern UTL_PROPERTY_MANAGER* tmuPropertyManager;

//-------------------------------------------------------------------------------------------------
// Start of TMU API
//-------------------------------------------------------------------------------------------------
// ***************************************************************************** 
//
// 1. TMU CONNECT
//
// ***************************************************************************** 
// ***************************************************************************** 
//  Connect
// *****************************************************************************

void UTL_TMU::Connect (const PinM& pin, const TMUConnectPathS& path)
{
  PinML pins = pin;
  Connect (pins, path); 
}

void UTL_TMU::Connect (const PinML& pins, const TMUConnectPathS& path)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_CONNECT_SETUP, pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_CONNECT_TASK, path));    
} 

void UTL_TMU::Disconnect(const PinM& pin)
{
  Disconnect((const PinML)pin, false); 
}

void UTL_TMU::Disconnect (const PinML& pins)
{
  UTL_TMU::Disconnect (pins, false);
} 

void UTL_TMU::Disconnect(const PinM& pin, bool instrToMatrixOnly)
{
  Disconnect((const PinML)pin, instrToMatrixOnly); 
}

void UTL_TMU::Disconnect (const PinML& pins, bool instrToMatrixOnly)
{
  IDRIVER_TRACE();
  TMUConnectPathS path(TMU_DISCONNECTED);
  tmuPropertyManager->WriteProperty(  TMU_PR_CONNECT_SETUP, pins, UTL_TMU_CONNECT_STRUCT (UTL_TMU_DISCONNECT_TASK, path, instrToMatrixOnly));
} 

TMUConnectPathM UTL_TMU::GetConnectPath(const PinM& pin)
{
  return(GetConnectPath ((const PinML)pin))[0]; 

}

TMUConnectPathM1D UTL_TMU::GetConnectPath(const PinML& pins) 
{
  IDRIVER_TRACE();
  TMUConnectPathM1D connectPathM1D  (pins.GetNumPins());
  tmuPropertyManager->GetProperty(TMU_PR_CONNECT_PATH,  pins,  connectPathM1D);
  return connectPathM1D;
}


void UTL_TMU::SetRange (const PinML& pins, const FloatM& Max,const FloatM& Min, const TMUMeasureModeS& Mode) 
{
  FloatM1D MaxM1D (pins.GetNumPins(), Max);
  FloatM1D MinM1D (pins.GetNumPins(), Min);
  SetRange(pins, MaxM1D, MinM1D, Mode ); 
}  


void  UTL_TMU::SetRange (const PinML& pins, const FloatM1D& Max,const FloatM1D& Min, const TMUMeasureModeS& Mode) 
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_RANGE_SETUP, pins, UTL_TMU_RANGE_STRUCT (UTL_SET_RANGE_TASK,Max, Min, Mode ));  
}   


FloatM UTL_TMU::GetRangeMax(const PinM&   pin, const TMUMeasureModeS& Mode)
{
  return GetRangeMax (((const PinML)pin), Mode)[0]; 
}

FloatM1D UTL_TMU::GetRangeMax(const PinML&  pins, const TMUMeasureModeS& Mode) 
{
  IDRIVER_TRACE();
  FloatM1D rangeMaxM1D  (pins.GetNumPins()); 
  if (Mode == TMU_MEASURE_VOLTAGE )
    tmuPropertyManager->GetProperty(TMU_PR_RANGE_VMAX,  pins,  rangeMaxM1D);
  else
    tmuPropertyManager->GetProperty(TMU_PR_RANGE_IMAX,  pins,  rangeMaxM1D);   

  return rangeMaxM1D;
}


FloatM UTL_TMU::GetRangeMin(const PinM&   pin, const TMUMeasureModeS& Mode)
{
  return GetRangeMin (((const PinML)pin), Mode)[0]; 
}

FloatM1D UTL_TMU::GetRangeMin(const PinML&  pins, const TMUMeasureModeS& Mode) 
{
  IDRIVER_TRACE();
  FloatM1D rangeMinM1D  (pins.GetNumPins()); 
  if (Mode == TMU_MEASURE_VOLTAGE)
    tmuPropertyManager->GetProperty(TMU_PR_RANGE_VMIN,  pins,  rangeMinM1D);
  else
    tmuPropertyManager->GetProperty(TMU_PR_RANGE_IMIN,  pins,  rangeMinM1D);    
  return rangeMinM1D;
}


void UTL_TMU::SetFilter (const PinML& pins, const TMUFilterTypeS& Type, const FloatM& Frequency)   
{
  FloatM1D FrequencyM1D (pins.GetNumPins(), Frequency);
  SetFilter(pins, Type, FrequencyM1D); 
}   

void UTL_TMU::SetFilter (const PinML& pins, const TMUFilterTypeS& Type,const  FloatM1D& Frequency)   
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_FILTER_SETUP, pins, UTL_TMU_FILTER_STRUCT (UTL_SET_FILTER_TASK, Type, Frequency ));
}

TMUFilterTypeM UTL_TMU::GetFilterType(const PinM&   pin)
{
  return GetFilterType (((const PinML)pin))[0]; 
}

TMUFilterTypeM1D UTL_TMU::GetFilterType(const PinML&  pins) 
{
  IDRIVER_TRACE();
  TMUFilterTypeM1D FilterTypeM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_FILTER_TYPE,  pins,  FilterTypeM1D);
  return FilterTypeM1D;;
} 

FloatM UTL_TMU::GetFilterFrequency(const PinM&   pin) 
{
  return GetFilterFrequency (((const PinML)pin))[0]; 
}

FloatM1D UTL_TMU::GetFilterFrequency(const PinML&  pins)    
{
  IDRIVER_TRACE();
  FloatM1D filterFreqM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_FILTER_FREQUENCY,  pins,  filterFreqM1D);
  return filterFreqM1D;
}     

FloatM UTL_TMU::GetPathDelay (const PinM& pin, const StringS& path)
{
    return GetPathDelay ((const PinML)pin, path)[0];
}

FloatM1D UTL_TMU::GetPathDelay (const PinML& pins, const StringS& path)
{
    IDRIVER_TRACE();
    FloatM1D pathDelayM1D (pins.GetNumPins());
    UTL_TMU_PATH_DELAY_STRUCT tmuPathDelayStruct(path, pathDelayM1D);
    tmuPropertyManager->GetProperty(TMU_PR_PATH_DELAY, pins, tmuPathDelayStruct);
    return pathDelayM1D;
}

// ***************************************************************************** 
//
// 2. TMU LEVELS
//
// ***************************************************************************** 
// ***************************************************************************** 
//  Set Voh
// *****************************************************************************
void UTL_TMU::SetVoh (const PinML& pins,const  FloatM&  Voh)  
{
  FloatM1D VohM1D (pins.GetNumPins(), Voh);
  SetVoh (pins, VohM1D); 
}
void UTL_TMU::SetVoh (const PinML& pins, const FloatM1D& Voh)   
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_VLEVELS_SETUP, pins, UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VOH_TASK, 
                                          Voh, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID,
                  (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID  ));
}

void UTL_TMU::SetVoh (const PinML& pins, const FloatM&  Voh, const FloatM& VohHyst)    
{
  FloatM1D VohM1D (pins.GetNumPins(), Voh);
  FloatM1D VohHystM1D (pins.GetNumPins(), VohHyst);
  SetVoh (pins, VohM1D,VohHystM1D); 
}
void UTL_TMU::SetVoh (const PinML& pins, const FloatM1D& Voh, const FloatM1D& VohHyst)   
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_VLEVELS_SETUP, pins, UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VOH_HYST_TASK, Voh, VohHyst, 
                  (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID,
                  (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID  ));
}     

// ***************************************************************************** 
//  Set Vol
// *****************************************************************************
void UTL_TMU::SetVol (const PinML& pins, const FloatM&  Vol)
{
  FloatM1D VolM1D (pins.GetNumPins(), Vol);
  SetVol (pins, VolM1D); 
} 
void UTL_TMU::SetVol (const PinML& pins, const FloatM1D& Vol)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_VLEVELS_SETUP, pins, UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VOL_TASK, (FloatM1D)UTL_VOID, 
                                         (FloatM1D)UTL_VOID, Vol, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID  ));    
}
void UTL_TMU::SetVol (const PinML& pins, const FloatM&  Vol, const FloatM& VolHyst)
{
  FloatM1D VolM1D (pins.GetNumPins(), Vol);
  FloatM1D VolHystM1D (pins.GetNumPins(), VolHyst);
  SetVol (pins, VolM1D,VolHystM1D); 
}    
void UTL_TMU::SetVol (const PinML& pins, const FloatM1D& Vol, const FloatM1D& VolHyst)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_VLEVELS_SETUP, pins, UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VOL_HYST_TASK, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID,
                    Vol, VolHyst,
                    (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID  ));     
}  


// ***************************************************************************** 
//  Set VohVol
// *****************************************************************************
void UTL_TMU::SetVohVol (const PinML& pins, const FloatM&  Voh, const FloatM&  Vol) 
{
  FloatM1D VohM1D (pins.GetNumPins(), Voh);
  FloatM1D VolM1D (pins.GetNumPins(), Vol);    
  SetVohVol (pins, VohM1D,  VolM1D); 
} 
void UTL_TMU::SetVohVol (const PinML& pins, const FloatM1D& Voh, const FloatM1D&  Vol) 
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_VLEVELS_SETUP, pins, UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VOHVOL_TASK, Voh, (FloatM1D)UTL_VOID, 
                      Vol, (FloatM1D)UTL_VOID,
                      (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID  )); 
}          
// ***************************************************************************** 
//  Set Vtrig
// *****************************************************************************
void UTL_TMU::SetVtrig (const PinML& pins, const FloatM&  Vtrig) 
{
  FloatM1D VtrigM1D (pins.GetNumPins(), Vtrig);
  SetVtrig (pins, VtrigM1D); 
}  
void UTL_TMU::SetVtrig (const PinML& pins, const FloatM1D& Vtrig)  
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_VLEVELS_SETUP, pins, UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VTRIG_TASK, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID, 
                  (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID,
                  Vtrig, (FloatM1D)UTL_VOID  ));    
}            

void UTL_TMU::SetVtrig (const PinML& pins, const FloatM&  Vtrig,const  FloatM& VtrigHyst) 
{
  FloatM1D VtrigM1D (pins.GetNumPins(), Vtrig);
  FloatM1D VtrigHystM1D (pins.GetNumPins(), VtrigHyst);    
  SetVtrig (pins, VtrigM1D, VtrigHystM1D); 
}    
void UTL_TMU::SetVtrig (const PinML& pins, const FloatM1D& Vtrig,const  FloatM1D& VtrigHyst)  
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_VLEVELS_SETUP, pins, UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VTRIG_HYST_TASK, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID, 
                    (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID,
                    Vtrig, VtrigHyst  ));      
} 

// ***************************************************************************** 
//  Set Ioh
// *****************************************************************************
void UTL_TMU::SetIoh (const PinML& pins, const FloatM&  Ioh)
{
  FloatM1D IohM1D (pins.GetNumPins(), Ioh);
  SetIoh (pins, IohM1D); 
}  
void UTL_TMU::SetIoh (const PinML& pins, const FloatM1D& Ioh) 
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_ILEVELS_SETUP, pins, UTL_TMU_ILEVELS_STRUCT (UTL_TMU_IOH_TASK, Ioh, (FloatM1D)UTL_VOID,
                  (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID  ));    
}   
// ***************************************************************************** 
//  Set Iol
// *****************************************************************************
void UTL_TMU::SetIol (const PinML& pins, const FloatM&  Iol) 
{
  FloatM1D IolM1D (pins.GetNumPins(), Iol);
  SetIol (pins, IolM1D); 
}   
void UTL_TMU::SetIol (const PinML& pins, const FloatM1D& Iol)  
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_ILEVELS_SETUP, pins, UTL_TMU_ILEVELS_STRUCT (UTL_TMU_IOL_TASK, (FloatM1D)UTL_VOID, (FloatM1D)UTL_VOID,
                          Iol, (FloatM1D)UTL_VOID  ));    
}   
// ***************************************************************************** 
//  Set IohIol
// *****************************************************************************      
void UTL_TMU::SetIohIol (const PinML& pins, const FloatM&  Ioh, const FloatM&  Iol) 
{
  FloatM1D IohM1D (pins.GetNumPins(), Ioh);
  FloatM1D IolM1D (pins.GetNumPins(), Iol);    
  SetIohIol (pins, IohM1D, IolM1D); 
}  
void UTL_TMU::SetIohIol (const PinML& pins, const FloatM1D& Ioh, const FloatM1D&  Iol)  
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_ILEVELS_SETUP, pins, UTL_TMU_ILEVELS_STRUCT (UTL_TMU_IOHIOL_TASK, Ioh, (FloatM1D)UTL_VOID,
                        Iol, (FloatM1D)UTL_VOID  )); 
}            
// ***************************************************************************** 
//  Get level setup
// *****************************************************************************
FloatM UTL_TMU::GetVoh(const PinM& pin)
{
  return(GetVoh ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetVoh(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D vohM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_VOH,  pins,  vohM1D);
  return vohM1D;
}

FloatM UTL_TMU::GetVohHysteresis(const PinM&   pin)
{
  return(GetVohHysteresis ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetVohHysteresis(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D vohHystM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_VOH_HYST,  pins,  vohHystM1D);
  return vohHystM1D;
} 

FloatM UTL_TMU::GetVol(const PinM&   pin)
{
  return(GetVol ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetVol(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D volM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_VOL,  pins,  volM1D);
  return volM1D;
}

FloatM UTL_TMU::GetVolHysteresis(const PinM&   pin)
{
  return(GetVolHysteresis ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetVolHysteresis(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D volHystM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_VOL_HYST,  pins,  volHystM1D);
  return volHystM1D;
}


FloatM UTL_TMU::GetVtrig(const PinM&   pin)
{
  return(GetVtrig ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetVtrig(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D vtrigM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_VTRIG,  pins,  vtrigM1D);
  return vtrigM1D;
}

FloatM UTL_TMU::GetVtrigHysteresis(const PinM&   pin)
{
  return(GetVtrigHysteresis ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetVtrigHysteresis(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D vtrigHystM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_VTRIG_HYST,  pins,  vtrigHystM1D);
  return vtrigHystM1D;
}

FloatM UTL_TMU::GetIoh(const PinM&   pin)
{
  return(GetIoh ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetIoh(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D iohM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_IOH,  pins,  iohM1D);
  return iohM1D;
}
FloatM UTL_TMU::GetIol(const PinM&   pin)
{
  return(GetIol ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetIol(const PinML&  pins)
{
  IDRIVER_TRACE();
  FloatM1D iolM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_IOL,  pins,  iolM1D);
  return iolM1D;
}
void UTL_TMU::ReadCompareState (const PinM&  pin, const TMUCMPTypeS& Type, TMUCMPStateM& Result, const TMUCMPStateM& SimulatedValues)
{
  TMUCMPStateM1D    ResultsM1D        (1, Result);   
  TMUCMPStateM1D    SimulatedValuesM1D (1, SimulatedValues);         
  ReadCompareState ((const PinML)pin, Type, ResultsM1D, SimulatedValuesM1D);
  Result = ResultsM1D[0];
}

void UTL_TMU::ReadCompareState (const PinML&  pins, const TMUCMPTypeS& Type, TMUCMPStateM1D& Result, const TMUCMPStateM& SimulatedValues)
{
  TMUCMPStateM1D SimulatedValuesM1D (pins.GetNumPins(), SimulatedValues);          
  ReadCompareState (pins, Type, Result, SimulatedValuesM1D);

}

void UTL_TMU::ReadCompareState (const PinML& pins, const TMUCMPTypeS& Type, TMUCMPStateM1D& Result, const TMUCMPStateM1D& SimulatedValues)
{
  IDRIVER_TRACE();
  if (0 == Result.GetSize(1))
  {
    Result.Resize(pins.GetNumPins());
  }
  if (Type == TMU_CMP_VOLTAGE )
    tmuPropertyManager->ReadProperty(TMU_PR_CMP_VSTATE,  pins,  Result, SimulatedValues);
  else
    tmuPropertyManager->ReadProperty(TMU_PR_CMP_ISTATE,  pins,  Result, SimulatedValues);          
}



void UTL_TMU::TestCompareState (const PinM& pin, const TMUCMPStateS& State, const TMUCMPTypeS& Type, TMResultM& Result)
    {
    TestCompareState ((const PinML)pin, State, Type, Result);
    } 

void UTL_TMU::TestCompareState (const PinML& pins, const TMUCMPStateS& State, const TMUCMPTypeS& Type, TMResultM& Result)
{
  IDRIVER_TRACE();
  Result = TM_PASS; 

//This is how the digital driver handles it.
  int count_sites = 0; 
  int content_value = -2;
  TMResultM1D ResultM1D(pins.GetNumPins(), TM_PASS);

  tmuPropertyManager->WriteProperty(TMU_PR_TEST_CMP_SETUP, pins, UTL_TMU_TEST_CMP_STRUCT (UTL_TMU_TEST_CMP_STATE_TASK, State, Type)); 
  tmuPropertyManager->GetProperty(TMU_PR_TEST_STATE, pins, ResultM1D);

  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
  {
    count_sites = (*iter);

    if (ResultM1D[*iter].AnyEqual(TM_FAIL))
    {
      Result[*iter] = TM_FAIL;
      content_value = Result[*iter];

    }
  }
} 


// ***************************************************************************** 
//
// 3. TMU TRIGGER MANAGEMENT
//
// ***************************************************************************** 
// ***************************************************************************** 
//  Connect  Trigger
// *****************************************************************************

void  UTL_TMU::SetTrigger (const PinML&  pins, const PinML& TriggerPins, const TMUTriggerTypeS& Type)    
{
  IDRIVER_TRACE();
//        if (!CurrentTmuPinsFromGDT)
         //   {
        CurrentTmuTestPins = pins;
            CurrentTmuTrigPins = TriggerPins;
   //         }

  if ((TMU_TRIGGER_ON_PIN == Type) && (0 == TriggerPins.GetNumPins()))  // SPR147582
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Trigger Pins", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }


  if (TMU_TRIGGER_ON_PIN != Type && TMU_TRIGGER_IMMEDIATE != Type)
  {
    std::stringstream msg;
    msg << "Invalid trigger type \"" << Type << "\" used by the TMU.SetTrigger() API with a TriggerPin as a parameter.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
    return;
  }

  tmuPropertyManager->WriteProperty(  TMU_PR_TRIGGER_SETUP, pins, UTL_TMU_TRIGGER_STRUCT (UTL_TMU_TRIGGER_TASK, Type, TriggerPins, TMU_RISING_EDGE));
}

void  UTL_TMU::SetTrigger (const PinML&  pins, const PinML& TriggerPins, const TMUTriggerTypeS& Type,  const TMUEdgeTypeS& Edge)
{
  IDRIVER_TRACE();
 //       if (!CurrentTmuPinsFromGDT)
       //     {
    CurrentTmuTestPins = pins;        
  CurrentTmuTrigPins = TriggerPins;
   //         }

  if ((TMU_TRIGGER_ON_PIN == Type) && (0 == TriggerPins.GetNumPins()))  // SPR147582
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Trigger Pins", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }


  if (TMU_TRIGGER_ON_PIN != Type && TMU_TRIGGER_IMMEDIATE != Type)
  {
    std::stringstream msg;
    msg << "Invalid trigger type \"" << Type << "\" used by the TMU.SetTrigger() API with a TriggerPin as a parameter.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
    return;
  }

  tmuPropertyManager->WriteProperty(  TMU_PR_TRIGGER_SETUP, pins, UTL_TMU_TRIGGER_STRUCT (UTL_TMU_TRIGGER_TASK, Type, TriggerPins, Edge));
}  

void  UTL_TMU::SetTrigger (const PinML&  pins, const TMUTriggerTypeS& Type, const StringS& SyncRef)    
{
  IDRIVER_TRACE();
 //       if (!CurrentTmuPinsFromGDT)
   //         {
    CurrentTmuTestPins = pins;       
    CurrentTmuTrigPins = pins;
     //       }

  if (TMU_TRIGGER_ON_SYNCREF != Type)
  {
    std::stringstream msg;
    msg << "Invalid trigger type \"" << Type << "\" used by the TMU.SetTrigger() API with a SyncRef as a parameter.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
    return;
  }

  IntM1D line(pins.GetNumPins());
  bool status = UTL_GetSyncRefDestinationLine(SyncRef, pins, line);
  if (!status)
  {
    UTL_ErrorValueList errors;
    errors.push_back(UTL_ErrorValueInfo("SyncRef", SyncRef));
    errors.push_back(UTL_ErrorValueInfo("Pins", pins));
    std::stringstream msg;
    msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the TMU.SetTrigger() API." << std::endl
        << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
    //return;
  }
  tmuPropertyManager->WriteProperty(  TMU_PR_TRIGGER_SETUP, pins, UTL_TMU_TRIGGER_STRUCT (UTL_TMU_TRIGGER_ON_SYNC_TASK, Type, SyncRef, line));
}

// ***************************************************************************** 
//  Get Trigger options
// *****************************************************************************
TMUTriggerTypeM UTL_TMU::GetTriggerType (const PinM& pin)
{
  return(GetTriggerType ((const PinML) pin))[0];
}

TMUTriggerTypeM1D UTL_TMU::GetTriggerType (const PinML& pins)
{
  //Region_Timer rt ("UTL_TMU::GetTriggerType", __FILE__, __LINE__, "M1D");
  IDRIVER_TRACE();
  TMUTriggerTypeM1D triggerTypeM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_TRIGGER_TYPE,  pins,  triggerTypeM1D);
  return triggerTypeM1D;
}

TMUEdgeTypeM UTL_TMU::GetTriggerEdge (const PinM& pin)
{
  return(GetTriggerEdge ((const PinML) pin))[0];
}

TMUEdgeTypeM1D UTL_TMU::GetTriggerEdge (const PinML& pins)
{
  IDRIVER_TRACE();
  TMUEdgeTypeM1D TMUEdgeTypeM1D  (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_TRIGGER_EDGE,  pins,  TMUEdgeTypeM1D);
  return TMUEdgeTypeM1D;    
}

StringS UTL_TMU::GetTriggerSyncRef (const PinM& pin)
{
  return(GetTriggerSyncRef ((const PinML) pin))[0];
}

StringS1D UTL_TMU::GetTriggerSyncRef (const PinML& pins)
{
  IDRIVER_TRACE();
  int numPins = pins.GetNumPins();
  StringM1D syncRefM1D (numPins, "");

  tmuPropertyManager->GetProperty(TMU_PR_TRIGGER_SYNC, pins, syncRefM1D);

  StringS1D syncRefS1D;
  for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr)
  {
    const SITE site(*siteItr);
    syncRefS1D = syncRefM1D[site];
    break;
  }
  return syncRefS1D;
}


// ***************************************************************************** 
//  Set TMU Trigger Delay 
// *****************************************************************************
void UTL_TMU::SetTriggerTimeDelay (const PinML& pins,const  FloatM&   TimeDelay)
{
  FloatM1D TimeDelayM1D (pins.GetNumPins(), TimeDelay);  
  SetTriggerTimeDelay (pins, TimeDelayM1D);
}

void UTL_TMU::SetTriggerTimeDelay (const PinML& pins,const  FloatM1D&   TimeDelay)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_TRIGGER_DELAY_SETUP, pins, UTL_TMU_TRIGGER_DELAY_STRUCT (UTL_TMU_TIME_DELAY_TASK, TimeDelay ));     
}

void UTL_TMU::SetTriggerEventDelay (const PinML& pins, const UnsignedM&   EventDelay)
{
  UnsignedM1D EventDelayM1D (pins.GetNumPins(), EventDelay);    
  SetTriggerEventDelay (pins, EventDelayM1D);
}

void UTL_TMU::SetTriggerEventDelay (const PinML& pins, const UnsignedM1D&   EventDelay)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_TRIGGER_DELAY_SETUP, pins, UTL_TMU_TRIGGER_DELAY_STRUCT (UTL_TMU_EVENT_DELAY_TASK, EventDelay ));     
}

// ***************************************************************************** 
//  Get TMU Trigger Delay 
// **************************************************************************
FloatM UTL_TMU::GetTriggerTimeDelay (const PinM& pin)
{    
  return(GetTriggerTimeDelay ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetTriggerTimeDelay (const PinML& pins)
{
  IDRIVER_TRACE();
  FloatM1D TimeDelay (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_TRIGGER_TIME_DELAY,  pins,  TimeDelay);
  return TimeDelay;        
}

UnsignedM UTL_TMU::GetTriggerEventDelay (const PinM& pin)
{
  return(GetTriggerEventDelay ((const PinML) pin))[0];
}

UnsignedM1D UTL_TMU::GetTriggerEventDelay (const PinML& pins)
{
  IDRIVER_TRACE();
  UnsignedM1D EventDelay (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_TRIGGER_EVENT_DELAY,  pins,  EventDelay);
  return EventDelay;  
}


// ***************************************************************************** 
//
// 4. TMU MEASURE SETUP
//
// ***************************************************************************** 
// ***************************************************************************** 
//   Set Invalid Value
// ***************************************************************************** 
void UTL_TMU::SetInvalidMeasureValue (const PinML& pins, const FloatM& Value)
{
  FloatM1D ValueM1D (pins.GetNumPins(), Value);
  SetInvalidMeasureValue (pins, ValueM1D);
}

void UTL_TMU::SetInvalidMeasureValue (const PinML& pins, const FloatM1D& Value)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_INVALID_MEASURE_VALUE, pins, Value );
}

void UTL_TMU::SetMeasureMode (const PinML& pins, const TMUMeasureModeS& Mode)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_MODE, pins, TMUMeasureModeM1D (pins.GetNumPins(),static_cast <TMU_MEASURE_MODE>(Mode)));
}


// ***************************************************************************** 
//   Get Functions
// *****************************************************************************
FloatM UTL_TMU::GetInvalidMeasureValue (const PinM& pin)
{
  return(GetInvalidMeasureValue ((const PinML) pin))[0];
}

FloatM1D UTL_TMU::GetInvalidMeasureValue (const PinML& pins)
{
  IDRIVER_TRACE();
  FloatM1D InvalidValue (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_INVALID_MEASURE_VALUE,  pins,  InvalidValue);
  return InvalidValue;    
}

UnsignedM UTL_TMU::GetMeasureSamples (const PinM& pin)
{
  return(GetMeasureSamples ((const PinML) pin))[0];
}

UnsignedM1D UTL_TMU::GetMeasureSamples (const PinML& pins)
{
  IDRIVER_TRACE();
  UnsignedM1D Samples (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_SAMPLES,  pins,  Samples);
  return Samples;    
}

TMUMeasureModeM UTL_TMU::GetMeasureMode (const PinM& pin)
{
  return(GetMeasureMode ((const PinML) pin))[0];
}

TMUMeasureModeM1D UTL_TMU::GetMeasureMode (const PinML& pins)
{
  IDRIVER_TRACE();
  TMUMeasureModeM1D Mode (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_MEASURE_MODE,  pins,  Mode);
  return Mode;    
}

// ***************************************************************************** 
//   Rise/Fall Time Measure
// *****************************************************************************
void UTL_TMU::SetRiseTimeMeasure(const PinML& pins)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK, TMU_MEASURE_RISE_TIME, UTL_VOID ));
}

void UTL_TMU::SetRiseTimeMeasure(const PinML& pins, const UnsignedM&   Samples)
{    
  UnsignedM1D SamplesM1D (pins.GetNumPins(), Samples);
  SetRiseTimeMeasure(pins, SamplesM1D);
}    

void UTL_TMU::SetRiseTimeMeasure(const PinML& pins, const UnsignedM1D&   Samples)
{   
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK, TMU_MEASURE_RISE_TIME, Samples ));
}

void UTL_TMU::SetFallTimeMeasure(const PinML& pins)
{   
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK, TMU_MEASURE_FALL_TIME, UTL_VOID ));
}  

void UTL_TMU::SetFallTimeMeasure(const PinML& pins, const UnsignedM&   Samples)
{    
  UnsignedM1D SamplesM1D (pins.GetNumPins(), Samples);    
  SetFallTimeMeasure(pins, SamplesM1D);
}   

void UTL_TMU::SetFallTimeMeasure(const PinML& pins, const UnsignedM1D&   Samples)
{   
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK, TMU_MEASURE_FALL_TIME, Samples ));
}  


// ***************************************************************************** 
//   Pulsewidth Measure
// *****************************************************************************
void UTL_TMU::SetPulseWidthMeasure(const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                   const TMUComparatorS& StopComparator)
{   

  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK, TMU_MEASURE_PULSE_WIDTH, StartComparator,
                        StopComparator, StartEdge, UTL_VOID  ));
}     

void UTL_TMU::SetPulseWidthMeasure(const PinML&  pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                   const TMUComparatorS& StopComparator, const UnsignedM& Samples)
{    
  UnsignedM1D SamplesM1D (pins.GetNumPins(), Samples); 
  SetPulseWidthMeasure(pins, StartEdge, StartComparator, StopComparator, SamplesM1D );
}    

void UTL_TMU::SetPulseWidthMeasure(const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                   const TMUComparatorS& StopComparator, const UnsignedM1D& Samples)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK, TMU_MEASURE_PULSE_WIDTH, StartComparator,
                                              StopComparator, StartEdge, Samples));
}       

// ***************************************************************************** 
//   Delay Measure
// *****************************************************************************                              
void UTL_TMU::SetDelayMeasure(const PinML& pins, const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator)
{   
  IDRIVER_TRACE();
  // SPR 143581: driver will be able to receive refPins from the GDT for DelayMeasure
  //        if (!CurrentTmuPinsFromGDT)
//            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = refpins;
//            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DELAY_TASK, TMU_MEASURE_DELAY, refpins, StartComparator,
                    StopComparator, StartEdge, StopEdge, (UnsignedM1D)UTL_VOID ));    
}   

void UTL_TMU::SetDelayMeasure(const PinML& pins, const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction)
{   
  IDRIVER_TRACE();
  // SPR 143581: driver will be able to receive refPins from the GDT for DelayMeasure
  //        if (!CurrentTmuPinsFromGDT)
//            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = refpins;
//            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DELAY_TASK, TMU_MEASURE_DELAY, refpins, StartComparator,
                  StopComparator, StartEdge, StopEdge, Direction, (UnsignedM1D)UTL_VOID ));     
}       

void UTL_TMU::SetDelayMeasure(const PinML&  pins, const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const UnsignedM& Samples)
{    
  UnsignedM1D SamplesM1D (pins.GetNumPins(), Samples); 
  SetDelayMeasure(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, SamplesM1D);
} 

void UTL_TMU::SetDelayMeasure(const PinML& pins, const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const UnsignedM1D& Samples)
{   
  IDRIVER_TRACE();
  // SPR 143581: driver will be able to receive refPins from the GDT for DelayMeasure
  //        if (!CurrentTmuPinsFromGDT)
//            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = refpins;
//            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DELAY_TASK, TMU_MEASURE_DELAY, refpins, StartComparator,
                        StopComparator, StartEdge, StopEdge, Samples ));    
}   

void UTL_TMU::SetDelayMeasure(const PinML&  pins, const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM& Samples)
{       
  UnsignedM1D SamplesM1D (pins.GetNumPins(), Samples); 
  SetDelayMeasure(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, SamplesM1D);
}  

void UTL_TMU::SetDelayMeasure(const PinML& pins, const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
                const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples)
{   
  IDRIVER_TRACE();
  // SPR 143581: driver will be able to receive refPins from the GDT for DelayMeasure
  //        if (!CurrentTmuPinsFromGDT)
//            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = refpins;
//            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DELAY_TASK, TMU_MEASURE_DELAY, refpins, StartComparator,
                      StopComparator, StartEdge, StopEdge, Direction, Samples ));     
}                             

// ***************************************************************************** 
//   Frequency/Period Measure
// *****************************************************************************                
void UTL_TMU::SetFrequencyMeasure(const PinML& pins, const FloatM& ExpectedFrequency)
{   
  FloatM1D ExpectedFrequencyM1D (pins.GetNumPins(), ExpectedFrequency);  
  SetFrequencyMeasure(pins, ExpectedFrequencyM1D ); 
}

void UTL_TMU::SetFrequencyMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK, TMU_MEASURE_FREQUENCY, UTL_VOID, UTL_VOID, ExpectedFrequency ));    
}

void UTL_TMU::SetFrequencyMeasure(const PinML& pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge)
{   
  FloatM1D ExpectedFrequencyM1D (pins.GetNumPins(), ExpectedFrequency);  
  SetFrequencyMeasure(pins, ExpectedFrequencyM1D, Edge ); 
}

void UTL_TMU::SetFrequencyMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK, TMU_MEASURE_FREQUENCY, Edge, UTL_VOID, ExpectedFrequency ));    
}

void UTL_TMU::SetFrequencyMeasure(const PinML&  pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& StartEdge, const UnsignedM& SamplesToAverage )
{    
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), SamplesToAverage);
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);     
  SetFrequencyMeasure(pins, ExpectedFreqM1D, StartEdge, SamplesM1D );
} 

void UTL_TMU::SetFrequencyMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& StartEdge, const UnsignedM1D& SamplesToAverage)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK, TMU_MEASURE_FREQUENCY, StartEdge, SamplesToAverage, ExpectedFrequency ));    
}

void UTL_TMU::SetPeriodMeasure(const PinML&  pins, const FloatM& ExpectedFrequency)
{    
  FloatM1D ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);    
  SetPeriodMeasure(pins, ExpectedFreqM1D );
}

void UTL_TMU::SetPeriodMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK, TMU_MEASURE_PERIOD, UTL_VOID, UTL_VOID, ExpectedFrequency ));
} 

void UTL_TMU::SetPeriodMeasure(const PinML&  pins, const FloatM& ExpectedFrequency,  const TMUEdgeTypeS& StartEdge)
{    
  FloatM1D ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);    
  SetPeriodMeasure(pins, ExpectedFreqM1D, StartEdge );
} 

void UTL_TMU::SetPeriodMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency,  const TMUEdgeTypeS& StartEdge)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK, TMU_MEASURE_PERIOD, StartEdge, UTL_VOID, ExpectedFrequency ));
} 

void UTL_TMU::SetPeriodMeasure(const PinML&  pins, const FloatM& ExpectedFrequency,  const TMUEdgeTypeS& StartEdge, const UnsignedM& SamplesToAverage)
{   
  UnsignedM1D SamplesM1D (pins.GetNumPins(), SamplesToAverage); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);    
  SetPeriodMeasure(pins, ExpectedFreqM1D,StartEdge, SamplesM1D );
} 

void UTL_TMU::SetPeriodMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency,  const TMUEdgeTypeS& StartEdge, const UnsignedM1D& SamplesToAverage)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK, TMU_MEASURE_PERIOD, StartEdge, SamplesToAverage, ExpectedFrequency ));
} 

// ***************************************************************************** 
//   DutyCycle Measure
// *****************************************************************************
void UTL_TMU::SetDutyCycleMeasure(const PinML&  pins, const FloatM& ExpectedFrequency)
{    
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);    
  SetDutyCycleMeasure(pins, ExpectedFreqM1D );
}

void UTL_TMU::SetDutyCycleMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK, TMU_MEASURE_DUTY_CYCLE, UTL_VOID, UTL_VOID, ExpectedFrequency ));
} 

void UTL_TMU::SetDutyCycleMeasure(const PinML&  pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& StartEdge)
{    
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency); 
  SetDutyCycleMeasure(pins, ExpectedFreqM1D,  StartEdge );
}

void UTL_TMU::SetDutyCycleMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& StartEdge)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK, TMU_MEASURE_DUTY_CYCLE, StartEdge, UTL_VOID, ExpectedFrequency ));
}  

void UTL_TMU::SetDutyCycleMeasure(const PinML&  pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& StartEdge, const UnsignedM& SamplesToAverage)
{    
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), SamplesToAverage); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);          
  SetDutyCycleMeasure(pins, ExpectedFreqM1D, StartEdge, SamplesM1D );
}

void UTL_TMU::SetDutyCycleMeasure(const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& StartEdge, const UnsignedM1D& SamplesToAverage)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK, TMU_MEASURE_DUTY_CYCLE, StartEdge, SamplesToAverage, ExpectedFrequency ));
}  


// ***************************************************************************** 
//   Digitize Measure
// *****************************************************************************
void UTL_TMU::SetDigitizeMeasure(const PinML&  pins, const FloatM& ExpectedFrequency, const TMUDigitizeModeS&  Mode)
{  
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);     
  SetDigitizeMeasure(pins, ExpectedFreqM1D, Mode );
} 

void UTL_TMU::SetDigitizeMeasure (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUDigitizeModeS&  Mode)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK, TMU_MEASURE_DIGITIZED, UTL_VOID, Mode, UTL_VOID, ExpectedFrequency ));
} 

void UTL_TMU::SetDigitizeMeasure(const PinML&  pins, const FloatM& ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUDigitizeModeS&  Mode)
{  
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), SamplesToCapture); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);     
  SetDigitizeMeasure(pins, ExpectedFreqM1D, SamplesM1D, Mode );
} 

void UTL_TMU::SetDigitizeMeasure (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D&   SamplesToCapture, const TMUDigitizeModeS&  Mode)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK, TMU_MEASURE_DIGITIZED, UTL_VOID, Mode, SamplesToCapture, ExpectedFrequency ));
} 

void UTL_TMU::SetDigitizeMeasure(const PinML&  pins, const FloatM& ExpectedFrequency, const UnsignedM& SamplesToCapture, const TMUEdgeTypeS& StartEdge, const TMUDigitizeModeS&  Mode)
{    
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), SamplesToCapture); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);   
  SetDigitizeMeasure(pins, ExpectedFreqM1D, SamplesM1D, StartEdge, Mode );
} 

void UTL_TMU::SetDigitizeMeasure (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& StartEdge, const TMUDigitizeModeS&  Mode)
{   
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK, TMU_MEASURE_DIGITIZED, StartEdge, Mode, SamplesToCapture, ExpectedFrequency ));
} 

// ***************************************************************************** 
//   Setup for waveform measure
// *****************************************************************************
void UTL_TMU::SetupWaveformMeasure(const PinML& Pins, const TMUMeasureModeS& Mode, const TMULevelStruct& RiseLevel, const TMULevelStruct& FallLevel, const FloatS& DUTWaveformPeriod, const FloatS& WaveformResolution, const TMUWaveformTypeS& WaveformType, const UnsignedS& Samples)
{
    IDRIVER_TRACE();
    tmuPropertyManager->WriteProperty(TMU_PR_SETUP_WAVEFORM_MEASURE, Pins, UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT(UTL_TMU_SET_WAVEFORM_MEASURE_TASK, Mode, RiseLevel, FallLevel, DUTWaveformPeriod, WaveformResolution, WaveformType, Samples));
}

// ***************************************************************************** 
//   Reading of average rise time waveform measurement
// *****************************************************************************
void UTL_TMU::ReadMeasureRiseTimeAverage (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue)
{
    FloatM1D ResultsM1D (1, Results);
    FloatM1D SimulatedValueM1D (1, SimulatedValue);
    ReadMeasureRiseTimeAverage ((const PinML)Pin, StartComparator, StopComparator, ResultsM1D, SimulatedValueM1D);
    Results = ResultsM1D[0];
}

void UTL_TMU::ReadMeasureRiseTimeAverage(const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (0 == Results.GetSize(1))
    {
        Results.Resize(Pins.GetNumPins());
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT paramsStruct(UTL_TMU_READ_RISETIME_MEASURE_TASK, UTL_VOID, StartComparator, UTL_VOID, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of average fall time waveform measurement
// *****************************************************************************
void UTL_TMU::ReadMeasureFallTimeAverage (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue)
{
    FloatM1D ResultsM1D (1, Results);
    FloatM1D SimulatedValueM1D (1, SimulatedValue);
    ReadMeasureFallTimeAverage ((const PinML)Pin, StartComparator, StopComparator, ResultsM1D, SimulatedValueM1D);
    Results = ResultsM1D[0];
}

void UTL_TMU::ReadMeasureFallTimeAverage(const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (0 == Results.GetSize(1))
    {
        Results.Resize(Pins.GetNumPins());
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT paramsStruct(UTL_TMU_READ_FALLTIME_MEASURE_TASK, UTL_VOID, StartComparator, UTL_VOID, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of average duty cycle waveform measurement
// *****************************************************************************
void UTL_TMU::ReadMeasureDutyCycleAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue)
{
    FloatM1D ResultsM1D (1, Results);
    FloatM1D SimulatedValueM1D (1, SimulatedValue);
    ReadMeasureDutyCycleAverage ((const PinML)Pin, StartEdge, StartComparator, StopEdge, StopComparator, ResultsM1D, SimulatedValueM1D);
    Results = ResultsM1D[0];
}

void UTL_TMU::ReadMeasureDutyCycleAverage(const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (0 == Results.GetSize(1))
    {
        Results.Resize(Pins.GetNumPins());
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT paramsStruct(UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK, StartEdge, StartComparator, StopEdge, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of average pulse width waveform measurement
// *****************************************************************************
void UTL_TMU::ReadMeasurePulseWidthAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue)
{
    FloatM1D ResultsM1D (1, Results);
    FloatM1D SimulatedValueM1D (1, SimulatedValue);
    ReadMeasurePulseWidthAverage ((const PinML)Pin, StartEdge, StartComparator, StopComparator, ResultsM1D, SimulatedValueM1D);
    Results = ResultsM1D[0];
}

void UTL_TMU::ReadMeasurePulseWidthAverage(const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (0 == Results.GetSize(1))
    {
        Results.Resize(Pins.GetNumPins());
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT paramsStruct(UTL_TMU_READ_PULSEWIDTH_MEASURE_TASK, StartEdge, StartComparator, UTL_VOID, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// *****************************************************************************
//   Reading of average propagation delay waveform measurement
// *****************************************************************************
void UTL_TMU::ReadMeasureDelayAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM& Results, const FloatM& SimulatedValue)
{
    FloatM1D ResultsM1D (1, Results);
    FloatM1D SimulatedValueM1D (1, SimulatedValue);
    ReadMeasureDelayAverage ((const PinML)Pin, StartEdge, StartComparator, StopEdge, StopComparator, Direction, ResultsM1D, SimulatedValueM1D);
    Results = ResultsM1D[0];
}

void UTL_TMU::ReadMeasureDelayAverage(const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (0 == Results.GetSize(1))
    {
        Results.Resize(Pins.GetNumPins());
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT paramsStruct(UTL_TMU_READ_DELAY_MEASURE_TASK, StartEdge, StartComparator, StopEdge, StopComparator, Direction, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

//-------------------------------------------------------------------------------------------------
// this function is used by MeasureSamples to create a 2-D array to be passed back
//-------------------------------------------------------------------------------------------------
static int GetMaxM2DSize (const PinML& pins)
{
  unsigned int maxSamples = 0;
  UnsignedM1D samplesM1D = UTL_TMU::GetMeasureSamples (pins);

  for (int i = 0; i < pins.GetNumPins(); i++)
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      unsigned int sample = samplesM1D[*siter][i];
      if (sample > maxSamples)
        maxSamples = sample;
    }
  return(int) maxSamples;
}

//-------------------------------------------------------------------------------------------------
// This function is used by MeasurePulseWidth to create a 2-D array to be passed back
// Returns largest value for UnsignedM
//-------------------------------------------------------------------------------------------------
static int GetLargestUnsignedMSamples (const UnsignedM& Samples)
{
  unsigned int maxSamples = 0;
  if (Samples.GetDataConfig() == SV_SCALAR_S) {
    maxSamples = Samples.GetScalarValue();
  }
  else
  {
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      unsigned int sample = Samples[*siter];
      if (sample > maxSamples)
        maxSamples = sample;
    }
  }
  return (int) maxSamples;
}

//-------------------------------------------------------------------------------------------------
// this function is used by MeasureSamples to create a 2-D array to be passed back
//-------------------------------------------------------------------------------------------------
static int GetMaxWaveformSamples(const PinML& pins)
{
    unsigned int maxSamples = 0;
    unsigned int numPins = pins.GetNumPins();
    UnsignedM1D samplesM1D(numPins, 0);

    UTL_TMU::ReadMeasureWaveformCount (pins, samplesM1D, (UnsignedM1D) UTL_VOID);

    for (int i = 0; i < numPins; i++) {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            unsigned int sample = samplesM1D[*siter][i];
            if (sample > maxSamples)
                maxSamples = sample;
        }
    }
    return (int) maxSamples;
}

//-------------------------------------------------------------------------------------------------
// this function is used by Reference Waveform to create a 2-D array to be passed back
//-------------------------------------------------------------------------------------------------
static int GetMaxReferenceSamples (const PinML& pins)
{
    unsigned int maxSamples = 0;
    unsigned int numPins = pins.GetNumPins();
    UnsignedM1D samplesM1D(numPins, 0);

    UTL_TMU::ReadReferenceWaveformCount (pins, samplesM1D, (UnsignedM1D) UTL_VOID);

    for (int i = 0; i < numPins; i++) {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            unsigned int sample = samplesM1D[*siter][i];
            if (sample > maxSamples)
                maxSamples = sample;
        }
    }
    return (int) maxSamples;
}

// ***************************************************************************** 
//   Reading of rise time waveform measurement samples
// *****************************************************************************
void UTL_TMU::ReadMeasureRiseTimeSamples(const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    FloatM2D ResultsM2D(Results);
    FloatM2D SimulatedValuesM2D(SimulatedValue);

    ReadMeasureRiseTimeSamples((const PinML) Pin, StartComparator, StopComparator, ResultsM2D, SimulatedValuesM2D);
    Results = ResultsM2D[0];
}

void UTL_TMU::ReadMeasureRiseTimeSamples(const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue)
{
    IDRIVER_TRACE();

    int numPins = Pins.GetNumPins();
    int arraySize = Results.GetSize(1);
    // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
    // physical driver.
    if (0 == arraySize)
    {
        arraySize = GetMaxM2DSize(Pins);
        Results.Resize(numPins, arraySize);
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT paramsStruct(UTL_TMU_READ_RISETIME_MEASURE_TASK, UTL_VOID, StartComparator, UTL_VOID, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of fall time waveform measurement samples
// *****************************************************************************
void UTL_TMU::ReadMeasureFallTimeSamples(const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    FloatM2D ResultsM2D(Results);
    FloatM2D SimulatedValuesM2D(SimulatedValue);
    ReadMeasureFallTimeSamples((const PinML) Pin, StartComparator, StopComparator, ResultsM2D, SimulatedValuesM2D);
    Results = ResultsM2D[0];
}

void UTL_TMU::ReadMeasureFallTimeSamples(const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue)
{
    IDRIVER_TRACE();

    int numPins = Pins.GetNumPins();
    int arraySize = Results.GetSize(1);
    // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
    // physical driver.
    if (0 == arraySize)
    {
        arraySize = GetMaxM2DSize(Pins);
        Results.Resize(numPins, arraySize);
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT paramsStruct(UTL_TMU_READ_FALLTIME_MEASURE_TASK, UTL_VOID, StartComparator, UTL_VOID, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of duty cycle waveform measurement samples
// *****************************************************************************
void UTL_TMU::ReadMeasureDutyCycleSamples(const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    FloatM2D ResultsM2D(Results);
    FloatM2D SimulatedValuesM2D(SimulatedValue);
    ReadMeasureDutyCycleSamples((const PinML) Pin, StartEdge, StartComparator, StopEdge, StopComparator, ResultsM2D, SimulatedValuesM2D);
    Results = ResultsM2D[0];
}

void UTL_TMU::ReadMeasureDutyCycleSamples (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue)
{
    IDRIVER_TRACE();

    int numPins = Pins.GetNumPins();
    int arraySize = Results.GetSize(1);
    // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
    // physical driver.
    if (0 == arraySize)
    {
        arraySize = GetMaxM2DSize(Pins);
        Results.Resize(numPins, arraySize);
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT paramsStruct(UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK, StartEdge, StartComparator, StopEdge, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of pulse width waveform measurement samples
// *****************************************************************************
void UTL_TMU::ReadMeasurePulseWidthSamples(const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    FloatM2D ResultsM2D(Results);
    FloatM2D SimulatedValuesM2D(SimulatedValue);
    ReadMeasurePulseWidthSamples((const PinML) Pin, StartEdge, StartComparator, StopComparator, ResultsM2D, SimulatedValuesM2D);
    Results = ResultsM2D[0];
}

void UTL_TMU::ReadMeasurePulseWidthSamples(const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue)
{
    IDRIVER_TRACE();

    int numPins = Pins.GetNumPins();
    int arraySize = Results.GetSize(1);
    // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
    // physical driver.
    if (0 == arraySize)
    {
        arraySize = GetMaxM2DSize(Pins);
        Results.Resize(numPins, arraySize);
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT paramsStruct(UTL_TMU_READ_PULSEWIDTH_MEASURE_TASK, StartEdge, StartComparator, UTL_VOID, StopComparator, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of propagation delay waveform measurement samples
// *****************************************************************************
void UTL_TMU::ReadMeasureDelaySamples(const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    FloatM2D ResultsM2D(Results);
    FloatM2D SimulatedValuesM2D(SimulatedValue);
    ReadMeasureDelaySamples((const PinML) Pin, StartEdge, StartComparator, StopEdge, StopComparator, Direction, ResultsM2D, SimulatedValuesM2D);
    Results = ResultsM2D[0];
}

void UTL_TMU::ReadMeasureDelaySamples (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM2D& Results, const FloatM2D& SimulatedValue)
{
    IDRIVER_TRACE();

    int numPins = Pins.GetNumPins();
    int arraySize = Results.GetSize(1);
    // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
    // physical driver.
    if (0 == arraySize)
    {
        arraySize = GetMaxM2DSize(Pins);
        Results.Resize(numPins, arraySize);
    }

    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT paramsStruct(UTL_TMU_READ_DELAY_MEASURE_TASK, StartEdge, StartComparator, StopEdge, StopComparator, Direction, Results);
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES_FOR_TYPE, Pins, paramsStruct);

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID)
    {
        Results = SimulatedValue;
    }
}

// ***************************************************************************** 
//   Reading of time sampled raw waveform
// *****************************************************************************
void UTL_TMU::ReadMeasureWaveform(const PinM& Pin, FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedValue)
{
    FloatM2D ResultsM2D(Waveform);
    FloatM2D SimulatedValuesM2D(SimulatedValue);
    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID) {
        Waveform = SimulatedValue;
    }
    else {
        ReadMeasureWaveform((const PinML) Pin, DataSampleRate, ResultsM2D, SimulatedValuesM2D);
        Waveform = ResultsM2D[0];
    }
}

void UTL_TMU::ReadMeasureWaveform (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedValue)
{
    IDRIVER_TRACE();


    int numPins = Pins.GetNumPins();
    int arraySize = Waveform.GetSize(1);
    // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
    // physical driver.
    if (0 == arraySize) {
        // wait for measurement to finish before getting real number of samples
        BoolM1D statusM1D(numPins);
        tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, Pins, statusM1D, UTL_VOID);

        arraySize = GetMaxWaveformSamples(Pins);
        Waveform.Resize(numPins, arraySize);
    }

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID) {
        Waveform = SimulatedValue;
    }
    else {
        UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT paramsStruct(UTL_TMU_READ_WAVEFORM_MEASURE_TASK, DataSampleRate, Waveform);
        tmuPropertyManager->ReadProperty(TMU_PR_READ_MEASURE_WAVEFORM, Pins, paramsStruct);
    }
}

// ***************************************************************************** 
//   Reading of time sampled raw waveform count
// *****************************************************************************
void UTL_TMU::ReadMeasureWaveformCount(const PinM& Pin, UnsignedM& Result, const UnsignedM& SimulatedValue)
{
    UnsignedM1D ResultsM1D (1, Result);
    ReadMeasureWaveformCount ((const PinML) Pin, ResultsM1D, SimulatedValue);
    Result = ResultsM1D[0];
}

void UTL_TMU::ReadMeasureWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM& SimulatedValue)
{
    UnsignedM1D SimulatedValuesM1D(Pins.GetNumPins(), SimulatedValue);
    ReadMeasureWaveformCount(Pins, Result, SimulatedValuesM1D);
}

void UTL_TMU::ReadMeasureWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (0 == Result.GetSize(1)) {
        Result.Resize(Pins.GetNumPins());
    }
    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID) {
        Result = SimulatedValue;
    }
    else {
        tmuPropertyManager->GetProperty(TMU_PR_READ_MEASURE_WAVEFORM_COUNT, Pins, Result);
    }
}

// ***************************************************************************** 
//   Reading of time sampled raw reference waveform
// *****************************************************************************
void UTL_TMU::ReadReferenceWaveform (const PinM& Pin, FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedValue)
{
    FloatM2D ResultsM2D(Waveform);
    FloatM2D SimulatedValuesM2D(SimulatedValue);
    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID) {
        Waveform = SimulatedValue;
    }
    else {
        ReadReferenceWaveform((const PinML) Pin, DataSampleRate, ResultsM2D, SimulatedValuesM2D);
        Waveform = ResultsM2D[0];
    }
}

void UTL_TMU::ReadReferenceWaveform (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedValue)
{
    IDRIVER_TRACE();

    int numPins = Pins.GetNumPins();
    int arraySize = Waveform.GetSize(1);
    // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
    // physical driver.
    if (0 == arraySize) {
        // wait for measurement to finish before getting real number of samples
        BoolM1D statusM1D(numPins);
        tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, Pins, statusM1D, UTL_VOID);

        arraySize = GetMaxReferenceSamples(Pins);
        Waveform.Resize(numPins, arraySize);
    }

    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID) {
        Waveform = SimulatedValue;
    }
    else {
        UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT paramsStruct(UTL_TMU_READ_REFERENCE_WAVEFORM_TASK, DataSampleRate, Waveform);
        tmuPropertyManager->ReadProperty(TMU_PR_READ_REFERENCE_WAVEFORM, Pins, paramsStruct);
    }
}

// ***************************************************************************** 
//   Reading of time sampled raw reference waveform count
// *****************************************************************************
void UTL_TMU::ReadReferenceWaveformCount (const PinM& Pin, UnsignedM& Result, const UnsignedM& SimulatedValue)
{
    UnsignedM1D ResultsM1D (1, Result);
    ReadReferenceWaveformCount ((const PinML) Pin, ResultsM1D, SimulatedValue);
    Result = ResultsM1D[0];
}

void UTL_TMU::ReadReferenceWaveformCount (const PinML& Pins, UnsignedM1D& Result, const UnsignedM& SimulatedValue)
{
    UnsignedM1D SimulatedValuesM1D(Pins.GetNumPins(), SimulatedValue);
    ReadReferenceWaveformCount (Pins, Result, SimulatedValuesM1D);
}

void UTL_TMU::ReadReferenceWaveformCount (const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (0 == Result.GetSize(1)) {
        Result.Resize(Pins.GetNumPins());
    }
    if (tmuPropertyManager->GetSimulation() && SimulatedValue != UTL_VOID) {
        Result = SimulatedValue;
    }
    else {
        tmuPropertyManager->GetProperty(TMU_PR_READ_REFERENCE_WAVEFORM_COUNT, Pins, Result);
    }
}

// *****************************************************************************************  
//   MeasureRiseTime   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************
void UTL_TMU::MeasureRiseTime (const PinM&  pin ,  FloatM&   Results,  const FloatM&   SimulatedValues )
{
  FloatM1D    SimValueM1D (1, SimulatedValues);    
  FloatM1D    ResultsM1D     (1, Results);          
  MeasureRiseTime((const PinML)pin, ResultsM1D, SimValueM1D ); 
  Results = ResultsM1D[0];
} 

void  UTL_TMU::MeasureRiseTime (const PinML& pins,  FloatM1D& Results, const FloatM& SimulatedValues ) 
{   
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureRiseTime(pins, Results, SimValueM1D  );  
} 


void  UTL_TMU::MeasureRiseTime (const PinML& pins, FloatM1D& Results,  const FloatM1D& SimulatedValues ) 
{
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_RISETIME_TASK, TMU_MEASURE_RISE_TIME, UTL_VOID ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);   
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
} 

void UTL_TMU::MeasureRiseTime (const PinM&  pin , const UnsignedM&   Samples,  FloatM1D&   Results,  const FloatM&   SimulatedValues )
{
  UnsignedM1D SamplesM1D  (1, Samples); 
  FloatM1D    SimValueM1D (1, SimulatedValues);
  FloatM2D    ResultsM2D(Results);
  MeasureRiseTime((const PinML)pin, SamplesM1D, ResultsM2D, SimValueM1D ); 
  Results = ResultsM2D[0];
} 

void  UTL_TMU::MeasureRiseTime (const PinML& pins, const UnsignedM& Samples,  FloatM2D& Results, const FloatM& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);   
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureRiseTime(pins, SamplesM1D, Results, SimValueM1D  );  
} 

void  UTL_TMU::MeasureRiseTime (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results, const FloatM& SimulatedValues ) 
{  
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureRiseTime(pins, Samples, Results, SimValueM1D  );  
} 

void  UTL_TMU::MeasureRiseTime (const PinML& pins, const UnsignedM1D& Samples, FloatM2D& Results,  const FloatM2D& SimulatedValues ) 
{
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_RISETIME_TASK, TMU_MEASURE_RISE_TIME, Samples ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);   
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    int arraySize = GetMaxM2DSize (pins);
    Results.Resize(pins.GetNumPins(), arraySize);
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, SimulatedValues);
}   

// *****************************************************************************************  
//   MeasureFallTime   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************     
void UTL_TMU::MeasureFallTime (const PinM&  pin , FloatM&   Results,  const FloatM&   SimulatedValues )
{
  FloatM1D    SimValueM1D (1, SimulatedValues);    
  FloatM1D    ResultsM1D     (1, Results);          
  MeasureFallTime((const PinML)pin, ResultsM1D, SimValueM1D ); 
  Results = ResultsM1D[0];
} 

void  UTL_TMU::MeasureFallTime (const PinML& pins, FloatM1D& Results, const FloatM& SimulatedValues ) 
{  
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureFallTime(pins, Results, SimValueM1D  );  
} 


void  UTL_TMU::MeasureFallTime (const PinML& pins, FloatM1D& Results,  const FloatM1D& SimulatedValues ) 
{
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_FALLTIME_TASK, TMU_MEASURE_FALL_TIME, UTL_VOID));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);   
  //wait
  BoolM1D statusM1D (pins.GetNumPins());

  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
} 

void UTL_TMU::MeasureFallTime (const PinM&  pin , const UnsignedM&   Samples,  FloatM1D&   Results,  const FloatM&   SimulatedValues )
{
  UnsignedM1D SamplesM1D  (1, Samples); 
  FloatM1D    SimValueM1D (1, SimulatedValues);    
  FloatM2D    ResultsM2D  (Results);          
  MeasureFallTime((const PinML)pin, SamplesM1D, ResultsM2D, SimulatedValues ); 
  Results = ResultsM2D[0];
} 

void  UTL_TMU::MeasureFallTime (const PinML& pins, const UnsignedM& Samples,  FloatM2D& Results, const FloatM& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);   
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureFallTime(pins, SamplesM1D, Results, SimValueM1D  );  
} 

void  UTL_TMU::MeasureFallTime (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results, const FloatM& SimulatedValues ) 
{  
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureFallTime(pins, Samples, Results, SimValueM1D  );  
}  

void  UTL_TMU::MeasureFallTime (const PinML& pins, const UnsignedM1D& Samples, FloatM2D& Results,  const FloatM2D& SimulatedValues ) 
{
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_FALLTIME_TASK, TMU_MEASURE_FALL_TIME, Samples ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);   
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s");
  if (0 == Results.GetSize(1))
  {
    int arraySize = GetMaxM2DSize (pins);
    Results.Resize(pins.GetNumPins(), arraySize);
  } 

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, SimulatedValues);
} 


// *****************************************************************************************  
//   MeasurePulseWidth   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************    
void UTL_TMU::MeasurePulseWidth (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator, 
                 FloatM&   Results,  const FloatM&   SimulatedValues )
{
  FloatM1D    SimValueM1D (1, SimulatedValues);    
  FloatM1D    ResultsM1D     (1, Results);          
  MeasurePulseWidth((const PinML)pin, StartEdge, StartComparator, StopComparator,  ResultsM1D, SimValueM1D ); 
  Results = ResultsM1D[0];
} 

void UTL_TMU::MeasurePulseWidth (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator, 
                 FloatM1D& Results, const FloatM& SimulatedValues ) 
{  
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasurePulseWidth(pins, StartEdge, StartComparator, StopComparator, Results, SimValueM1D  );  
} 


void UTL_TMU::MeasurePulseWidth (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator, 
                 FloatM1D& Results,  const FloatM1D& SimulatedValues ) 
{
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_PULSEWIDTH_TASK, TMU_MEASURE_PULSE_WIDTH, StartComparator, StopComparator, StartEdge, UTL_VOID ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);   
  //wait
  BoolM1D statusM1D (pins.GetNumPins());

  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
}   



void UTL_TMU::MeasurePulseWidth (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator, 
                 const UnsignedM&   Samples,  FloatM1D&   Results,  const FloatM&   SimulatedValues )
{
    int arraySize = GetLargestUnsignedMSamples(Samples);
    UnsignedM1D SamplesM1D(1, Samples);
    FloatM2D SimValueM2D(1, arraySize, SimulatedValues);
    FloatM2D ResultsM2D(1, arraySize);
    MeasurePulseWidth((const PinML) pin, StartEdge, StartComparator, StopComparator, SamplesM1D, ResultsM2D, SimValueM2D);
    Results = ResultsM2D[0];
} 

void UTL_TMU::MeasurePulseWidth (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator, 
                 const UnsignedM& Samples,  FloatM2D& Results, const FloatM& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);   
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasurePulseWidth(pins, StartEdge, StartComparator, StopComparator, SamplesM1D, Results, SimValueM1D  );  
} 

void UTL_TMU::MeasurePulseWidth (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator, 
                 const UnsignedM1D& Samples,  FloatM2D& Results, const FloatM& SimulatedValues ) 
{  
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasurePulseWidth(pins, StartEdge, StartComparator, StopComparator, Samples, Results, SimValueM1D  );  
} 

void UTL_TMU::MeasurePulseWidth (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator, 
                 const UnsignedM& Samples,  FloatM2D& Results, const FloatM2D& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);          
  MeasurePulseWidth(pins, StartEdge, StartComparator, StopComparator, SamplesM1D, Results, SimulatedValues  );  
} 

void UTL_TMU::MeasurePulseWidth (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator, 
                 const UnsignedM1D& Samples, FloatM2D& Results,  const FloatM2D& SimulatedValues ) 
{
  IDRIVER_TRACE();
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_PULSEWIDTH_TASK, TMU_MEASURE_PULSE_WIDTH, StartComparator, StopComparator, StartEdge, Samples ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);   
  //wait
  BoolM1D statusM1D (pins.GetNumPins());

  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    int arraySize = GetMaxM2DSize (pins);
    Results.Resize(pins.GetNumPins(), arraySize);
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, SimulatedValues);
}   


// *****************************************************************************************  
//   MeasureDelay   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************                          
void UTL_TMU::MeasureDelay (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
            const TMUComparatorS& StopComparator, FloatM&   Results, const FloatM& SimulatedValue)
{
  FloatM1D    SimValueM1D (1, SimulatedValue);
  FloatM1D    ResultsM1D  (1, Results);
  MeasureDelay((const PinML)pin, (const PinML)refpin, StartEdge, StartComparator, StopEdge, StopComparator, ResultsM1D, SimValueM1D  );
}

void UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
            const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM& SimulatedValue)
{
  FloatM1D    SimValueM1D (1, SimulatedValue);
  MeasureDelay(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, Results, SimValueM1D  );
}

void UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
            const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
  IDRIVER_TRACE();
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_DELAY_TASK, TMU_MEASURE_DELAY,  refpins, StartComparator, StopComparator, StartEdge, StopEdge, UTL_VOID ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);
  // SPR 143581: driver will be able to receive refPins from the GDT for DelayMeasure
  //        if (!CurrentTmuPinsFromGDT)
//            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = refpins;
//            }
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);
  //get results
  //Results.SetUnits("s");
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValue);
}

void   UTL_TMU::MeasureDelay (const PinM&  pin ,  const PinM&  refpin ,  const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
                const UnsignedM&  Samples, FloatM1D& Results, const FloatM& SimulatedValues)
{
  UnsignedM1D SamplesM1D  (1, Samples); 
  FloatM1D    SimValueM1D (1, SimulatedValues);    
  FloatM2D    ResultsM2D  (Results);          
  MeasureDelay((const PinML)pin, (const PinML)refpin, StartEdge, StartComparator, StopEdge, StopComparator, SamplesM1D, ResultsM2D, SimValueM1D ); 
  Results = ResultsM2D[0];
}                       

void  UTL_TMU::MeasureDelay (const PinML& pins, const PinML& refpins,  const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const UnsignedM&  Samples, FloatM2D& Results, const FloatM& SimulatedValues)
{  
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);     
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureDelay(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, SamplesM1D, Results, SimValueM1D  );  
}

void  UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const UnsignedM1D&  Samples, FloatM2D& Results, const FloatM& SimulatedValues)

{   
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);         
  MeasureDelay(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, Samples, Results, SimValueM1D  );

}

void  UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const UnsignedM&  Samples, FloatM2D& Results, const FloatM2D& SimulatedValues)

{  
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);             
  MeasureDelay(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, SamplesM1D, Results, SimulatedValues  );  
}                                                                                 
void UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
              const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValues)
{
  IDRIVER_TRACE();
  
  //setup measurement
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_DELAY_TASK, TMU_MEASURE_DELAY,  refpins, StartComparator, StopComparator, StartEdge, StopEdge, Samples ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE); 
  // SPR 143581: driver will be able to receive refPins from the GDT for DelayMeasure
  //        if (!CurrentTmuPinsFromGDT)
//            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = refpins;
//            }
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    int arraySize = GetMaxM2DSize (pins);
    Results.Resize(pins.GetNumPins(), arraySize);
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, SimulatedValues);
}                     
void  UTL_TMU::MeasureDelay (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const TMUDelayDirectionS& Direction, const UnsignedM&  Samples, FloatM1D& Results, const FloatM& SimulatedValues) 
{  
  FloatM1D    SimValueM1D (1, SimulatedValues);
  UnsignedM1D SamplesM1D  (1, Samples);        
  FloatM2D    ResultsM2D  ( Results);          
  MeasureDelay((const PinML)pin, (const PinML)refpin, StartEdge, StartComparator, StopEdge, StopComparator, Direction, SamplesM1D, ResultsM2D, SimValueM1D  );      
  Results = ResultsM2D[0];
} 
void  UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const TMUDelayDirectionS& Direction, const UnsignedM&  Samples, FloatM2D& Results, const FloatM& SimulatedValues)
{
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);  
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);           
  MeasureDelay(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, SamplesM1D, Results, SimValueM1D  );  
} 

void  UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const TMUDelayDirectionS& Direction, const UnsignedM1D&  Samples, FloatM2D& Results, const FloatM& SimulatedValues)
{
  FloatM1D    SimValueM1D (pins.GetNumPins(), SimulatedValues);           
  MeasureDelay(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, Samples, Results, SimValueM1D  );  
}                     

void  UTL_TMU::MeasureDelay (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const TMUDelayDirectionS& Direction, const UnsignedM&  Samples, FloatM2D& Results, const FloatM2D& SimulatedValues)
{
  UnsignedM1D SamplesM1D  (pins.GetNumPins(), Samples);          
  MeasureDelay(pins, refpins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, SamplesM1D, Results, SimulatedValues  );  
}                                                    
void  UTL_TMU::MeasureDelay (const PinML& pins, const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,  const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, 
               const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValues)
{
  //setup measurement
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_DELAY_TASK, TMU_MEASURE_DELAY,  refpins, StartComparator, StopComparator, StartEdge, StopEdge, Direction, Samples ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);   
  // SPR 143581: driver will be able to receive refPins from the GDT for DelayMeasure
  //        if (!CurrentTmuPinsFromGDT)
//            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = refpins;
//            }
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    int arraySize = GetMaxM2DSize (pins);
    Results.Resize(pins.GetNumPins(), arraySize);
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, SimulatedValues);
}                     

// *****************************************************************************************  
//   MeasureFrequency   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************
void UTL_TMU::MeasureFrequency (const PinM&  pin , const FloatM&   ExpectedFrequency,  const TMUEdgeTypeS& Edge, FloatM&   Results,  const FloatM&   SimulatedValues )
{
  FloatM1D    ExpectedFreqM1D (1, ExpectedFrequency);
  FloatM1D    SimValueM1D     (1, SimulatedValues);
  FloatM1D    ResultsM1D      (1, Results);
  MeasureFrequency((const PinML)pin, ExpectedFreqM1D, Edge, ResultsM1D, SimValueM1D );
  Results = ResultsM1D[0];
}

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues )
{
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);
  MeasureFrequency(pins, ExpectedFreqM1D, Edge, Results, SimValueM1D  );
}

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM1D& SimulatedValues )
{
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);
  MeasureFrequency(pins, ExpectedFreqM1D, Edge, Results, SimulatedValues  );
}

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM1D&   ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues )
{
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);
  MeasureFrequency(pins, ExpectedFrequency, Edge, Results, SimValueM1D );
}

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results,  const FloatM1D& SimulatedValues )
{
  //setup measurement
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_FREQUENCY_TASK, TMU_MEASURE_FREQUENCY, Edge, UTL_VOID, ExpectedFrequency  ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);
  //get results
  //Results.SetUnits("s");
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
}

void UTL_TMU::MeasureFrequency (const PinM&  pin , const FloatM&   ExpectedFrequency,  const TMUEdgeTypeS& Edge, const UnsignedM&   Samples,  FloatM&   Results,  const FloatM&   SimulatedValues )
{
  UnsignedM1D SamplesM1D      (1, Samples); 
  FloatM1D    ExpectedFreqM1D (1, ExpectedFrequency);    
  FloatM1D    SimValueM1D     (1, SimulatedValues);    
  FloatM1D    ResultsM1D      (1, Results);          
  MeasureFrequency((const PinML)pin, ExpectedFreqM1D, Edge, SamplesM1D, ResultsM1D, SimValueM1D ); 
  Results = ResultsM1D[0];
} 

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM& Samples,  FloatM1D& Results, const FloatM& SimulatedValues )
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), Samples);
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);
  MeasureFrequency(pins, ExpectedFreqM1D, Edge, SamplesM1D, Results, SimValueM1D  );
}

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM& Samples,  FloatM1D& Results, const FloatM1D& SimulatedValues )
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), Samples);
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);
  MeasureFrequency(pins, ExpectedFreqM1D, Edge, SamplesM1D, Results, SimulatedValues  );
}

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM1D&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& Samples,  FloatM1D& Results, const FloatM& SimulatedValues )
{
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);
  MeasureFrequency(pins, ExpectedFrequency, Edge, Samples, Results, SimValueM1D );
}

void  UTL_TMU::MeasureFrequency (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& Samples, FloatM1D& Results,  const FloatM1D& SimulatedValues )
{
  //setup measurement
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_FREQUENCY_TASK, TMU_MEASURE_FREQUENCY, Edge, Samples, ExpectedFrequency  ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);
  //get results
  //Results.SetUnits("s");
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
           {
           tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
           }
}



// *****************************************************************************************
//   MeasurePeriod   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************
void UTL_TMU::MeasurePeriod (const PinM&  pin , const FloatM&   ExpectedFrequency,  const TMUEdgeTypeS& Edge, FloatM&   Results,  const FloatM&   SimulatedValues )
{
  FloatM1D    ExpectedFreqM1D (1, ExpectedFrequency);
  FloatM1D    SimValueM1D     (1, SimulatedValues);
  FloatM1D    ResultsM1D      (1, Results);
  MeasurePeriod((const PinML)pin, ExpectedFreqM1D, Edge, ResultsM1D, SimValueM1D );
  Results = ResultsM1D[0];
}

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues )
{
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);
  MeasurePeriod(pins, ExpectedFreqM1D, Edge, Results, SimValueM1D  );
}

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM1D& SimulatedValues )
{
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);
  MeasurePeriod(pins, ExpectedFreqM1D, Edge, Results, SimulatedValues  );
}

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM1D&   ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues )
{
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);
  MeasurePeriod(pins, ExpectedFrequency, Edge, Results, SimValueM1D );
}

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, FloatM1D& Results,  const FloatM1D& SimulatedValues )
{
  //setup measurement
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_PERIOD_TASK, TMU_MEASURE_PERIOD, Edge, UTL_VOID, ExpectedFrequency  ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);
  //get results
  //Results.SetUnits("s");
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
}


void UTL_TMU::MeasurePeriod (const PinM&  pin , const FloatM&   ExpectedFrequency,  const TMUEdgeTypeS& Edge, const UnsignedM&   Samples,  FloatM&   Results,  const FloatM&   SimulatedValues )
{
  UnsignedM1D SamplesM1D      (1, Samples); 
  FloatM1D    ExpectedFreqM1D (1, ExpectedFrequency);    
  FloatM1D    SimValueM1D     (1, SimulatedValues);    
  FloatM1D    ResultsM1D      (1, Results);          
  MeasurePeriod((const PinML)pin, ExpectedFreqM1D, Edge, SamplesM1D, ResultsM1D, SimValueM1D ); 
  Results = ResultsM1D[0];
} 

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM& Samples,  FloatM1D& Results, const FloatM& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), Samples); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);    
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);             
  MeasurePeriod(pins, ExpectedFreqM1D, Edge, SamplesM1D, Results, SimValueM1D  );  
} 

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM& Samples,  FloatM1D& Results, const FloatM1D& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), Samples); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);           
  MeasurePeriod(pins, ExpectedFreqM1D, Edge, SamplesM1D, Results, SimulatedValues  );  
} 

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM1D&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& Samples,  FloatM1D& Results, const FloatM& SimulatedValues ) 
{ 
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);         
  MeasurePeriod(pins, ExpectedFrequency, Edge, Samples, Results, SimValueM1D );  
} 

void  UTL_TMU::MeasurePeriod (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& Samples, FloatM1D& Results,  const FloatM1D& SimulatedValues ) 
{
  //setup measurement
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_PERIOD_TASK, TMU_MEASURE_PERIOD, Edge, Samples, ExpectedFrequency  ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE); 
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }
  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s");
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  } 

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
} 


// *****************************************************************************************  
//   MeasureDutyCycle   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************
void UTL_TMU::MeasureDutyCycle (const PinM&  pin , const FloatM&   ExpectedFrequency,  const TMUEdgeTypeS& Edge, const UnsignedM&   Samples,  FloatM&   Results,  const FloatM&   SimulatedValues )
{
  UnsignedM1D SamplesM1D      (1, Samples); 
  FloatM1D    ExpectedFreqM1D (1, ExpectedFrequency);    
  FloatM1D    SimValueM1D     (1, SimulatedValues);    
  FloatM1D    ResultsM1D      (1, Results);          
  MeasureDutyCycle((const PinML)pin, ExpectedFreqM1D, Edge, SamplesM1D, ResultsM1D, SimValueM1D ); 
  Results = ResultsM1D[0];
} 

void  UTL_TMU::MeasureDutyCycle (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM& Samples,  FloatM1D& Results, const FloatM& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), Samples); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);    
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);             
  MeasureDutyCycle(pins, ExpectedFreqM1D, Edge, SamplesM1D, Results, SimValueM1D  );  
} 

void  UTL_TMU::MeasureDutyCycle (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM& Samples,  FloatM1D& Results, const FloatM1D& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), Samples); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);           
  MeasureDutyCycle(pins, ExpectedFreqM1D, Edge, SamplesM1D, Results, SimulatedValues  );  
} 

void  UTL_TMU::MeasureDutyCycle (const PinML& pins, const FloatM1D&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& Samples,  FloatM1D& Results, const FloatM& SimulatedValues ) 
{ 
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);         
  MeasureDutyCycle(pins, ExpectedFrequency, Edge, Samples, Results, SimValueM1D );  
} 

void  UTL_TMU::MeasureDutyCycle (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& Samples, FloatM1D& Results,  const FloatM1D& SimulatedValues ) 
{
  //setup measurement
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_DUTYCYCLE_TASK, TMU_MEASURE_DUTY_CYCLE, Edge, Samples, ExpectedFrequency  ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE); 
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }

  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
} 

// *****************************************************************************************  
//   MeasureDigitize   This stmt does the setup starts the measurement and returns results
// *****************************************************************************************
void UTL_TMU::MeasureDigitize (const PinM&  pin , const FloatM&  ExpectedFrequency, const UnsignedM& SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode, FloatM1D&  Results, const FloatM& SimulatedValues )
{
  UnsignedM1D SamplesM1D      (1, SamplesToCapture); 
  FloatM1D    ExpectedFreqM1D (1, ExpectedFrequency);    
  FloatM1D    SimValueM1D     (1, SimulatedValues);   
  FloatM2D    ResultsM2D      (Results);
  MeasureDigitize((const PinML)pin, ExpectedFreqM1D, SamplesM1D, Edge, Mode, ResultsM2D, SimValueM1D ); 
  Results = ResultsM2D[0];
} 

void  UTL_TMU::MeasureDigitize (const PinML& pins, const FloatM&  ExpectedFrequency, const UnsignedM& SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), SamplesToCapture); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);    
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);             
  MeasureDigitize(pins, ExpectedFreqM1D, SamplesM1D, Edge,  Mode, Results, SimValueM1D  );  
} 

void  UTL_TMU::MeasureDigitize (const PinML& pins, const FloatM&  ExpectedFrequency, const UnsignedM& SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM2D& SimulatedValues ) 
{
  UnsignedM1D SamplesM1D      (pins.GetNumPins(), SamplesToCapture); 
  FloatM1D    ExpectedFreqM1D (pins.GetNumPins(), ExpectedFrequency);           
  MeasureDigitize(pins, ExpectedFreqM1D, SamplesM1D, Edge,  Mode, Results, SimulatedValues  );  
} 

void  UTL_TMU::MeasureDigitize (const PinML& pins, const FloatM1D&  ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM& SimulatedValues ) 
{ 
  FloatM1D    SimValueM1D     (pins.GetNumPins(), SimulatedValues);         
  MeasureDigitize(pins, ExpectedFrequency, SamplesToCapture, Edge,  Mode, Results, SimValueM1D );  
} 

void  UTL_TMU::MeasureDigitize (const PinML& pins, const FloatM1D&  ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM2D& SimulatedValues ) 
{
  //setup measurement
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(  TMU_PR_MEASURE_SETUP, pins, UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_DIGITIZE_TASK, TMU_MEASURE_DIGITIZED, Edge, Mode, SamplesToCapture, ExpectedFrequency  ));
    DelayManager->WaitForSystem();
  //start measurement
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_MEASURE);  
        if (!CurrentTmuPinsFromGDT)
            {
            CurrentTmuTestPins = pins;
            CurrentTmuRefPins = pins;
            }

  //wait
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);     
  //get results
  //Results.SetUnits("s"); 
  if (0 == Results.GetSize(1))
  {
    int arraySize = GetMaxM2DSize (pins);
    Results.Resize(pins.GetNumPins(), arraySize);
  }

  if (statusM1D.AnyEqual(false)) 
    tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, SimulatedValues);
} 


// ***************************************************************************** 
//   Get functions
// *****************************************************************************
TMUMeasureTypeM UTL_TMU::GetMeasurementType(const PinM& pin)
{
  return(GetMeasurementType ((const PinML) pin))[0];
}

TMUMeasureTypeM1D UTL_TMU::GetMeasurementType(const PinML& pins)
{
  IDRIVER_TRACE();
  TMUMeasureTypeM1D MeasType (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_MEASURE_TYPE,  pins,  MeasType);
  return MeasType;    
}              

TMUComparatorM UTL_TMU::GetStartComparator(const PinM& pin)
{
  return(GetStartComparator ((const PinML) pin))[0];
}

TMUComparatorM1D UTL_TMU::GetStartComparator(const PinML& pins)
{
  IDRIVER_TRACE();
  TMUComparatorM1D Comparator (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_START_COMPARATOR,  pins,  Comparator);
  return Comparator;     
} 

TMUComparatorM UTL_TMU::GetStopComparator(const PinM& pin)
{
  return(GetStopComparator ((const PinML) pin))[0];
}

TMUComparatorM1D  UTL_TMU::GetStopComparator(const PinML& pins)
{
  IDRIVER_TRACE();
  TMUComparatorM1D Comparator (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_STOP_COMPARATOR,  pins,  Comparator);
  return Comparator; 
} 

TMUEdgeTypeM UTL_TMU::GetStartEdge(const PinM& pin)
{
  return(GetStartEdge ((const PinML) pin))[0];
}

TMUEdgeTypeM1D UTL_TMU::GetStartEdge(const PinML& pins)
{
  IDRIVER_TRACE();
  TMUEdgeTypeM1D Edge (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_START_EDGE,  pins,  Edge);
  return Edge;     
} 

TMUEdgeTypeM UTL_TMU::GetStopEdge(const PinM& pin)
{
  return(GetStopEdge ((const PinML) pin))[0];
}

TMUEdgeTypeM1D UTL_TMU::GetStopEdge(const PinML& pins)
{
  IDRIVER_TRACE();
  TMUEdgeTypeM1D Edge (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_STOP_EDGE,  pins,  Edge);
  return Edge;   
} 

TMUDigitizeModeM UTL_TMU::GetDigitizeMode(const PinM& pin)
{
  return(GetDigitizeMode ((const PinML) pin))[0];
}

TMUDigitizeModeM1D UTL_TMU::GetDigitizeMode(const PinML& pins)
{
  IDRIVER_TRACE();
  TMUDigitizeModeM1D Mode (pins.GetNumPins());    
  tmuPropertyManager->GetProperty(TMU_PR_DIGITIZE_MODE,  pins,  Mode);
  return Mode;    
} 

// ***************************************************************************** 
// returns the reference pins used in the last differential measurement.
// ***************************************************************************** 
PinML UTL_TMU::GetMeasureRefPins   (void)
{
  //we do not have a property here we just take the refPin from a stored variable
  IDRIVER_TRACE();
  PinML refPin = CurrentTmuRefPins;
  return refPin;
}

PinM UTL_TMU::GetMeasureRefPin   (const PinM&  pin)
{
  //we do not have a property here we just take the refPin from a stored variable
  IDRIVER_TRACE();
  PinM refPin = UTL_VOID;
  if( CurrentTmuTestPins != UTL_VOID && CurrentTmuRefPins != UTL_VOID
      && CurrentTmuTestPins.GetNumPins() == CurrentTmuRefPins.GetNumPins() )
  {
    int npins = CurrentTmuTestPins.GetNumPins();
    for (int pIdx = 0; pIdx < npins; pIdx++)
      if( CurrentTmuTestPins[pIdx] == pin )
      {
        refPin = CurrentTmuRefPins[pIdx];
        break;
      }
  }

  return refPin;
}

// ***************************************************************************** 
// returns the reference pins used in the last differential measurement.
// ***************************************************************************** 
PinML UTL_TMU::GetMeasureTriggerPins   (void)
{
  //we do not have a property here we just take the refPin from a stored variable
  IDRIVER_TRACE();
  PinML trigPin = CurrentTmuTrigPins;
  return trigPin;
}
PinM UTL_TMU::GetMeasureTriggerPin (const PinM&  pin)
{
  //we do not have a property here we just take the trigPin from a stored variable
  IDRIVER_TRACE();
  PinM trigPin = UTL_VOID;
  if( CurrentTmuTestPins != UTL_VOID && CurrentTmuTrigPins != UTL_VOID)
  {
    int npins = CurrentTmuTestPins.GetNumPins();
    for (int pIdx = 0; pIdx < npins; pIdx++)
      if( CurrentTmuTestPins[pIdx] == pin )
      {
        trigPin = CurrentTmuTrigPins[pIdx];
        break;
      }
  }

  return trigPin;

}

// ***************************************************************************** 
//   Start
// *****************************************************************************
void UTL_TMU::Start(const PinM&  pin)
{    
  PinML pins = pin;
  Start(pins);
}  

void UTL_TMU::Start    (const PinML& pins)
{   
  IDRIVER_TRACE();
    DelayManager->WaitForSystem();
  tmuPropertyManager->WriteProperty(TMU_PR_START, pins, (int)UTL_TMU_START_USER);     
} 

// ***************************************************************************** 
//   Wait
// *****************************************************************************     
BoolM UTL_TMU::Wait (const PinM& pin)
{
  return(Wait((const PinML) pin))[0];
}

BoolM1D UTL_TMU::Wait (const PinML& pins)
{
  IDRIVER_TRACE();
        UTL_MEASURE_WAIT_TIME();
  BoolM1D statusM1D (pins.GetNumPins());
  tmuPropertyManager->ReadProperty(TMU_PR_TIMEOUT_BOOL, pins, statusM1D, UTL_VOID);    
  return statusM1D;
}

// ***************************************************************************** 
//   Read Status
// ***************************************************************************** 
void UTL_TMU::ReadStatus(const PinM&  pin,  TMUStatusM &Result, const TMUStatusM& SimulatedValues)
{
  PinML pins = pin;
  TMUStatusM1D ResultsM1D (1);
  TMUStatusM1D SimulatedValuesM1D (1, SimulatedValues);
  ReadStatus (pins, ResultsM1D, SimulatedValuesM1D);
  Result = ResultsM1D[0];
}

void UTL_TMU::ReadStatus(const PinML& pins, TMUStatusM1D &Result, const TMUStatusM& SimulatedValues)
{
  TMUStatusM1D SimulatedValuesM1D (pins.GetNumPins(), SimulatedValues);
  ReadStatus (pins, Result, SimulatedValuesM1D);
}

void UTL_TMU::ReadStatus(const PinML& pins, TMUStatusM1D &Result, const TMUStatusM1D& SimulatedValues)
{
  IDRIVER_TRACE();
  if (0 == Result.GetSize(1))
  {
    Result.Resize(pins.GetNumPins());
  }
  tmuPropertyManager->ReadProperty(TMU_PR_READ_STATUS, pins, Result, SimulatedValues);
}



// ***************************************************************************** 
//   Read Samples
// *****************************************************************************      
void  UTL_TMU::ReadMeasureSamples(const PinM&  pin, FloatM& Results, const FloatM& SimulatedValues)  
{
  FloatM1D ResultsM1D (1, Results);
  FloatM1D SimulatedValuesM1D (1, SimulatedValues);    
  ReadMeasureSamples ((const PinML)pin, ResultsM1D, SimulatedValuesM1D);
  Results = ResultsM1D[0];
}

void  UTL_TMU::ReadMeasureSamples(const PinML&  pins, FloatM1D& Results, const FloatM& SimulatedValues)  
{
  FloatM2D ResultsM2D( Results);   
  ReadMeasureSamples (pins, ResultsM2D, SimulatedValues);
  Results = ResultsM2D[0];
}

void  UTL_TMU::ReadMeasureSamples(const PinML&  pins, FloatM1D& Results, const FloatM1D& SimulatedValues)  
{
  FloatM2D ResultsM2D (Results);
  ReadMeasureSamples (pins, ResultsM2D, SimulatedValues);
  Results = ResultsM2D[0];
}

void  UTL_TMU::ReadMeasureSamples(const PinML& pins,  FloatM2D&   Results, const FloatM& SimulatedValues)
{
  IDRIVER_TRACE();
  int arraySize = Results.GetSize(1);
  int numPins = pins.GetNumPins();
  // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
  // physical driver.
  if (0 == Results.GetSize(1) )
  {
    arraySize = GetMaxM2DSize (pins);
    Results.Resize(numPins, arraySize);
  }
  FloatM2D simValueM2D (numPins, arraySize, SimulatedValues); 
  tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, simValueM2D);
}
void  UTL_TMU::ReadMeasureSamples(const PinML& pins,  FloatM2D&   Results, const FloatM2D& SimulatedValues) 
{
  IDRIVER_TRACE();
  int numPins = pins.GetNumPins();
  int arraySize = Results.GetSize(1);
  // if the user passes in a unsized results lets size it here, otherwise we will check the size in the
  // physical driver.
  if (0 == arraySize)
  {
    arraySize = GetMaxM2DSize (pins);
    Results.Resize(numPins, arraySize);
  }
  tmuPropertyManager->ReadProperty(TMU_PR_READ_SAMPLES, pins, Results, SimulatedValues);
}

// ***************************************************************************** 
//   Read Average
// *****************************************************************************           
void  UTL_TMU::ReadMeasureAverage(const PinM&  pin, FloatM& Results, const FloatM& SimulatedValues)  
{
  //for performance reasons we call the floatM1D version
  FloatM1D ResultsM1D (1, Results);
  FloatM1D SimulatedValuesM1D (1, SimulatedValues);    
  ReadMeasureAverage ((const PinML)pin, ResultsM1D, SimulatedValuesM1D);
  Results = ResultsM1D[0];
}

void  UTL_TMU::ReadMeasureAverage(const PinML& pins, FloatM1D& Results, const FloatM& SimulatedValues)
{
  //for performance reasons we call the floatM1D version
  FloatM1D SimulatedValuesM1D (pins.GetNumPins(), SimulatedValues);
  ReadMeasureAverage (pins, Results, SimulatedValuesM1D);
}

void  UTL_TMU::ReadMeasureAverage(const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValues)  
{
  IDRIVER_TRACE();
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }
  tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);
}

// ***************************************************************************** 
//   Read Stats  includes Max, Min, StandardDeviation, Event Count
// *****************************************************************************     
void  UTL_TMU::ReadMeasureStats(const PinML& pins, TMUStatStruct& Stats, const TMUStatStruct& SimulatedValues)
{
  //for performance reasons we call the floatM1D version
  IDRIVER_TRACE();

        Stats.Resize(pins.GetNumPins());

  tmuPropertyManager->ReadProperty(TMU_PR_READ_MIN, pins, Stats.Min, SimulatedValues.Min);
  tmuPropertyManager->ReadProperty(TMU_PR_READ_MAX, pins, Stats.Max, SimulatedValues.Min);
  tmuPropertyManager->ReadProperty(TMU_PR_READ_STDDEV, pins, Stats.StandDev, SimulatedValues.StandDev);
  tmuPropertyManager->ReadProperty(TMU_PR_READ_EVENT_COUNT, pins, Stats.EventCount, SimulatedValues.EventCount);
} 





// ***************************************************************************** 
//
// 5. MEASURE FREQUENCY BY COUNTING (MeasureFrequencyByCount Methods)
//
// *****************************************************************************
// PinM | M-Params | M-Sim | M-return
void  UTL_TMU::MeasureFrequencyByCount (const PinM& pin,  const UnsignedM& PulseCount, const FloatM& Expected,  FloatM& Results, const FloatM& SimulatedValues)
{
  PinML pins = pin;
  UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
  FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
  FloatM1D SimM1D(pins.GetNumPins(), SimulatedValues);
  FloatM1D ResultsM1D (1, Results);
  MeasureFrequencyByCount ((const PinML) pin, PulseCountM1D, ExpectedM1D,ResultsM1D, SimM1D);
  Results = ResultsM1D[0];
}

// PinML | M-Params | M-Sim | M1D-return
void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const UnsignedM& PulseCount, const FloatM& Expected,  FloatM1D& Results, const FloatM& SimulatedValues)
{
  UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
  FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
  FloatM1D SimM1D(pins.GetNumPins(), SimulatedValues);
  return MeasureFrequencyByCount (pins, PulseCountM1D, ExpectedM1D, Results, SimM1D);
}

// PinML | M-Params | M1D-Sim | M1D-return
void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const UnsignedM& PulseCount, const FloatM& Expected,  FloatM1D& Results, const FloatM1D& SimulatedValues)
{
  UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
  FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
  return MeasureFrequencyByCount (pins, PulseCountM1D, ExpectedM1D, Results, SimulatedValues);
}

// PinML | M1D-Params | M-Sim | M1D-return
void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected,  FloatM1D& Results, const FloatM& SimulatedValues)
{
  FloatM1D SimM1D(pins.GetNumPins(), SimulatedValues);
  return MeasureFrequencyByCount(pins, PulseCount, Expected, Results, SimM1D);
}

// PinML | M1D-Params | M1D-Sim | M1D-return || **Physical-Driver Interface**
void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected,  FloatM1D& Results, const FloatM1D& SimulatedValues)
{
  IDRIVER_TRACE();
  DelayManager->WaitForSystem();
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }
  // Tell it to start the measure. This structure-based property does all kinds of measure 
  // setups and measures with more or less arguments.
  tmuPropertyManager->WriteProperty (TMU_PR_MEASURE_COUNT_SETUP, pins, UTL_TMU_MEASURE_COUNT_STRUCT(UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK,  PulseCount, Expected));

  //Make sure you set the units if you know them:
  Results.SetUnits("Hz"); 
  tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValues);   

}

// ***************************************************************************** 
// MeasureFrequencyByCount
// *****************************************************************************
// PinM | M-Params | M-Sim | M-return
void  UTL_TMU::MeasureFrequencyByCount (const PinM& pin, const StringS& Name, const UnsignedM& PulseCount, 
                                         const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM& Results, const FloatM& SimulatedValue)
{
    PinML pins = pin;
    UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
    FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
    FloatM1D SimM1D(pins.GetNumPins(), SimulatedValue);
    FloatM1D ResultsM1D (1, Results);
    MeasureFrequencyByCount ( pins, Name, PulseCountM1D, ExpectedM1D, TriggerMode, ResultsM1D, SimM1D);
    Results = ResultsM1D[0];
}

// PinML | M-Params | M-Sim | M1D-return
void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM& PulseCount, 
                                           const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM& SimulatedValue)
{
    UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
    FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
    FloatM1D SimulatedValueM1D (pins.GetNumPins(), SimulatedValue);
    MeasureFrequencyByCount ( pins, Name, PulseCountM1D, ExpectedM1D, TriggerMode, Results, SimulatedValueM1D);
}

// PinML | M1D-Params | M-Sim | M1D-return
void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM1D& PulseCount, 
                                           const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM& SimulatedValue)
{
    FloatM1D SimM1D (pins.GetNumPins(), SimulatedValue);
    MeasureFrequencyByCount ( pins, Name, PulseCount, Expected, TriggerMode, Results, SimM1D);
}

// PinML | M-Params | M1D-Sim | M1D-return
void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM& PulseCount, 
                                           const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM1D& SimulatedValue)
{
    UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
    FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
    MeasureFrequencyByCount ( pins, Name, PulseCountM1D, ExpectedM1D, TriggerMode, Results, SimulatedValue);
}

static void ValidateConnectedSyncRef(const StringS &Name, int task, unsigned int &burstId)
{
    if((task >= 0) && (burstId != UTLBaseWrapper::InvalidID)) {
        int connectedLoaderId(UTLRuntimeSupport::GetConnectedSyncRefLoaderId());
        if(connectedLoaderId != -1) { // -1 means that pattern based sync refs are not connected
            UTLBurstExecSupport exec_obj(burstId);
            UTLBurstLoaderSupport loader(exec_obj.GetLoader());
            if(loader.Valid()) {
                int loaderId(loader.GetID());
                if(loaderId != connectedLoaderId) {
                    UTLBurstLoaderSupport connectedLoader(connectedLoaderId);
                    char buff[1024];
                    sprintf(buff, "Failed to execute burst \"%s\". Detected active sync reference connections from burst \"%s\". Use DIGITAL.DisconnectSyncRefs() to disconnect previous sync references before executing new burst.",
                                    (const char *)Name, (const char *)connectedLoader.GetFullName());
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                    burstId = UTLBaseWrapper::InvalidID; // prevent further action by caller
                }
            }
        }
    }
}

// NOTE: This version of CalculateBurst() is simplified version of its counterpart in digital generic driver.
static unsigned int CalculateBurst(const StringS &Name, const UTL::StringS &MethodName)
{
    bool enable_dlog = false;
    int task = UTL_BURST_START;
    IntS name_length = Name.Length();
    unsigned int ignore_count = 0;
    DIGITAL_COLLECT_MODE dlog_mode = DIGITAL_COLLECT_PATTERN;
    int dlog_size = 0;
    unsigned int burstId = (name_length > 0) ? (((task >= 0) && UTL_PROPERTY_MANAGER::GetProgramRunning()) ? UTLBurstExecSupport::ActivateBurst(Name, MethodName, task, enable_dlog, ignore_count, dlog_mode, dlog_size) : UTLBurstExecSupport::ValidateBurst(Name, MethodName)) : UTLBaseWrapper::InvalidID;
    ValidateConnectedSyncRef(Name, task, burstId);
    return burstId;
} // CalculateBurst ()

void  UTL_TMU::MeasureFrequencyByCount (const PinML& pins, const StringS& Name, 
                                        const UnsignedM1D& PulseCount, const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode, 
                                        FloatM1D& Results, const FloatM1D& SimulatedValue)
{
    IDRIVER_TRACE();   
    DelayManager->WaitForSystem();

    unsigned int burstId = CalculateBurst(Name, "TMU::MeasureFrequencyByCount()");
    if (burstId != UTLBaseWrapper::InvalidID) {
        // Initiate the property call to driver for doing the measure count setup / execution
        tmuPropertyManager->WriteProperty (TMU_PR_MEASURE_COUNT_SETUP, pins, UTL_TMU_MEASURE_COUNT_STRUCT(UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK, burstId, PulseCount, Expected, TriggerMode));
        // Presize the results to support all pins
        if (0 == Results.GetSize(1)) {
            Results.Resize(pins.GetNumPins());
        }
        // Make sure you set the units if you know them:
        Results.SetUnits("Hz");
        tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValue);
    }
}

// New APIs for synchronous frequency measurements (see next 5 APIs)
void  UTL_TMU::MeasureFrequencyByCount (const PinM  &pin,  const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM   &Results, const FloatM   &SimulatedValue)
{
    const PinML pins = pin;
    UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
    FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
    FloatM1D SimM1D(pins.GetNumPins(), SimulatedValue);
    FloatM1D ResultsM1D (1, Results);
    MeasureFrequencyByCount ( pins, Name, PulseCountM1D, ExpectedM1D, TriggerLocation, ResultsM1D, SimM1D);
    Results = ResultsM1D[0];
}

void  UTL_TMU::MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM   &SimulatedValue)
{
    UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
    FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
    FloatM1D SimulatedValueM1D (pins.GetNumPins(), SimulatedValue);
    MeasureFrequencyByCount ( pins, Name, PulseCountM1D, ExpectedM1D, TriggerLocation, Results, SimulatedValueM1D);
}

void  UTL_TMU::MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM1D &PulseCount, const FloatM1D &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM   &SimulatedValue)
{
    FloatM1D SimM1D (pins.GetNumPins(), SimulatedValue);
    MeasureFrequencyByCount ( pins, Name, PulseCount, Expected, TriggerLocation, Results, SimM1D);
}

void  UTL_TMU::MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM1D &SimulatedValue)
{
    UnsignedM1D PulseCountM1D (pins.GetNumPins(), PulseCount);
    FloatM1D ExpectedM1D (pins.GetNumPins(), Expected);
    MeasureFrequencyByCount ( pins, Name, PulseCountM1D, ExpectedM1D, TriggerLocation, Results, SimulatedValue);
}

void  UTL_TMU::MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM1D &PulseCount, const FloatM1D &Expected, const StringS &TriggerLocation, FloatM1D &Results, const FloatM1D &SimulatedValue)
{
    IDRIVER_TRACE();
    DelayManager->WaitForSystem();

    const TMUTriggerModeS &TriggerMode = ( ( TriggerLocation.Valid() ) ? TMU_TRIGGER_START : TMU_TRIGGER_NOW );
    unsigned int burstId = CalculateBurst(Name, "TMU::MeasureFrequencyByCount()");
    if (burstId != UTLBaseWrapper::InvalidID) {
        int TriggerPatternId = -1, TriggerLabelId = -1;
        // Validate the trigger location / label is part of burst
        IntS trigName_length = TriggerLocation.Length ();
        if (trigName_length > 0) {
            TriggerPatternId =  UTLPatternSupport::ValidatePattern (TriggerLocation, "TMU::MeasureFrequencyByCount(..., TriggerLocation, ...)", TriggerLabelId);
            if ((TriggerPatternId < 0) || (TriggerLabelId < 0)) {
                // Error message given by the ValidatePattern(), so simply return here
                return;
            }
        }
        // Initiate the property call to driver for doing the measure count setup / execution
        tmuPropertyManager->WriteProperty (TMU_PR_MEASURE_COUNT_SETUP, pins, UTL_TMU_MEASURE_COUNT_STRUCT(UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK, burstId, PulseCount, Expected, TriggerMode, TriggerPatternId, TriggerLabelId));
        // Presize the results to support all pins
        if (0 == Results.GetSize(1)) {
            Results.Resize(pins.GetNumPins());
        }
        // Make sure you set the units if you know them:
        Results.SetUnits("Hz");
        tmuPropertyManager->ReadProperty(TMU_PR_READ_AVERAGE, pins, Results, SimulatedValue);
    }
}

// ***************************************************************************** 
// ReadPulseCount
// ***************************************************************************** 
void UTL_TMU::ReadPulseCount (const PinM& pin, UnsignedM& Result, const UnsignedM& SimulatedValue)
{
  PinML pins = pin;
  UnsignedM1D Results(1);
  UnsignedM1D SimM1D (1, SimulatedValue);
  ReadPulseCount (pins, Results, SimM1D);
  Result = Results[0];   
}

void UTL_TMU::ReadPulseCount (const PinML& pins, UnsignedM1D& Results, const UnsignedM& SimulatedValue)
{
  UnsignedM1D SimM1D (pins.GetNumPins(), SimulatedValue);
  ReadPulseCount (pins, Results, SimM1D);
}

void UTL_TMU::ReadPulseCount (const PinML& pins, UnsignedM1D& Results, const UnsignedM1D& SimulatedValue)
{
  //Region_Timer rt ("UTL_TMU::ReadMeasurePulseCount", __FILE__, __LINE__, "M1D");
  IDRIVER_TRACE();
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }
  tmuPropertyManager->ReadProperty(TMU_PR_DIGITAL_FREQ_COUNT,  pins,  Results, SimulatedValue);

}


// ***************************************************************************** 
// ReadGateTime
// ***************************************************************************** 
void UTL_TMU::ReadGateTime (const PinM& pin, FloatM& Result, const FloatM& SimulatedValue)
{
  FloatM1D Results(1);
  FloatM1D SimM1D (1, SimulatedValue);    
  ReadGateTime ((const PinML) pin, Results, SimM1D);
  Result = Results[0];
}

void UTL_TMU::ReadGateTime (const PinML& pins, FloatM1D& Results, const FloatM& SimulatedValue)
{
  FloatM1D SimM1D (pins.GetNumPins(), SimulatedValue);
  ReadGateTime (pins, Results, SimM1D);
}

void UTL_TMU::ReadGateTime (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValue)
{     
  IDRIVER_TRACE();
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }
  tmuPropertyManager->ReadProperty(TMU_READ_GATE_TIME,  pins,  Results, SimulatedValue);      
}

// ***************************************************************************** 
// ReadResolution
// ***************************************************************************** 
// 
void UTL_TMU::ReadResolution (const PinM& pin, FloatM& Result, const FloatM& SimulatedValue)
{
  FloatM1D Results(1, Result);
  FloatM1D SimM1D (1, SimulatedValue);    
  ReadResolution ((const PinML) pin, Results,SimM1D);
  Result = Results[0];
}

void UTL_TMU::ReadResolution (const PinML& pins, FloatM1D& Results, const FloatM& SimulatedValue)
{
  FloatM1D SimM1D (pins.GetNumPins(), SimulatedValue);    
  ReadResolution (pins, Results,SimM1D);
}

void UTL_TMU::ReadResolution (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValue)
{
  IDRIVER_TRACE();
//  tmuPropertyManager->GetProperty(TMU_PR_MEASURE_TRIGGER_MODE,  pins,  Results);        
  if (0 == Results.GetSize(1))
  {
    Results.Resize(pins.GetNumPins());
  }
  tmuPropertyManager->ReadProperty(TMU_PR_READ_RESOLUTION,  pins,  Results, SimulatedValue);        
}

// ***************************************************************************** 
// GetTriggerMode
// ***************************************************************************** 
TMUTriggerModeM UTL_TMU::GetTriggerMode (const PinM& pin)
{
  return(GetTriggerMode ((const PinML) pin))[0];
}

TMUTriggerModeM1D UTL_TMU::GetTriggerMode (const PinML& pins)
{
  //Region_Timer rt ("UTL_TMU::GetTriggerMode", __FILE__, __LINE__, "M1D");
  IDRIVER_TRACE();
  TMUTriggerModeM1D TrigModeM1D(pins.GetNumPins());
  tmuPropertyManager->GetProperty(TMU_PR_MEASURE_TRIGGER_MODE,  pins,  TrigModeM1D);      
  return TrigModeM1D;
}
// ***************************************************************************** 
//
// 4. TMU MISCELLANEOUS 
//
// ***************************************************************************** 
void UTL_TMU::SetTimeout (const FloatS& Timeout)
{
    IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_TIMEOUT, Timeout);    
}

FloatS UTL_TMU::GetTimeout ()
{
  IDRIVER_TRACE();
  FloatS Timeout;
  tmuPropertyManager->GetProperty(TMU_PR_TIMEOUT,   Timeout);    
  return Timeout;
}

// ***************************************************************************** 
// Initialize
// ***************************************************************************** 
void UTL_TMU::Initialize (const PinML& pins)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_INITIALIZE, pins, 1);    
}

// ***************************************************************************** 
// Mux mode
// *****************************************************************************    

TMUMuxModeM UTL_TMU::GetMuxMode(const PinM&  pin)
{
  return(GetMuxMode ((const PinML) pin))[0];
}

TMUMuxModeM1D UTL_TMU::GetMuxMode(const PinML& pins)
{
  IDRIVER_TRACE();
  TMUMuxModeM1D muxMode(pins.GetNumPins());
  tmuPropertyManager->GetProperty(TMU_PR_MUX_MODE,  pins,  muxMode);      
  return muxMode;  
}

// ***************************************************************************** 
// Prescaler
// *****************************************************************************      
void UTL_TMU::SetPrescaler (const PinML& pins, const UnsignedM& Value)
{
  UnsignedM1D ValueM1D (pins.GetNumPins(), Value);
  SetPrescaler (pins, ValueM1D);
}

void UTL_TMU::SetPrescaler (const PinML& pins, const UnsignedM1D& Value)
{
  IDRIVER_TRACE();
  tmuPropertyManager->WriteProperty(TMU_PR_PRESCALER, pins, Value );
}


UnsignedM UTL_TMU::GetPrescaler(const PinM&  pin)
{
  return(GetPrescaler ((const PinML) pin))[0];
}


UnsignedM1D UTL_TMU::GetPrescaler(const PinML& pins)
{
  IDRIVER_TRACE();
  UnsignedM1D prescaler(pins.GetNumPins());
  tmuPropertyManager->GetProperty(TMU_PR_PRESCALER,  pins,  prescaler);      
  return prescaler;     
}


//-------------------------------------------------------------------------------------------------
// used to convert the user level constraints to the proper driver level names
//-------------------------------------------------------------------------------------------------
static TMU_PR ConvertConstrProp(TMU_CONSTR property)
{
  switch (property)
  {
  case TMU_CONSTR_VOH:
    return TMU_PR_VOH ;

  case TMU_CONSTR_VOL:
    return  TMU_PR_VOL;

  case TMU_CONSTR_VOH_HYST:
    return TMU_PR_VOH_HYST ;

  case TMU_CONSTR_VOL_HYST:
    return  TMU_PR_VOL_HYST;

  case TMU_CONSTR_VTRIG:
    return  TMU_PR_VTRIG;

  case TMU_CONSTR_VTRIG_HYST:
    return  TMU_PR_VTRIG_HYST;

  case TMU_CONSTR_IOH: 
    return  TMU_PR_IOH;

  case TMU_CONSTR_IOL: 
    return  TMU_PR_IOL;

  case TMU_CONSTR_IOH_HYST: 
    return  TMU_PR_IOH_HYST;

  case TMU_CONSTR_IOL_HYST: 
    return  TMU_PR_IOL_HYST;

  case TMU_CONSTR_RANGE_VMAX: 
    return  TMU_PR_RANGE_VMAX;

  case TMU_CONSTR_RANGE_VMIN: 
    return  TMU_PR_RANGE_VMIN;

  case TMU_CONSTR_RANGE_IMAX: 
    return  TMU_PR_RANGE_IMAX;

  case TMU_CONSTR_RANGE_IMIN: 
    return  TMU_PR_RANGE_IMIN;

  case TMU_CONSTR_FILTER_FREQUENCY: 
    return  TMU_PR_FILTER_FREQUENCY;

  case TMU_CONSTR_MEASURE_SAMPLES: 
    return TMU_PR_SAMPLES;

  case TMU_CONSTR_PRESCALER_DIVIDER: 
    return  TMU_PR_PRESCALER;

  case TMU_CONSTR_VMID:
    return TMU_PR_VMID;

  case TMU_CONSTR_MEASURE_WAVEFORM_COUNT:
      return TMU_PR_READ_MEASURE_WAVEFORM_COUNT;
  }//switch
  //if we get here then there is an error.
  return NUM_TMU_PROPS;
}


// ***************************************************************************** 
// GetConstraints
// ***************************************************************************** 
void UTL_TMU::GetConstraints (const PinM& pin, const TMU_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint)
{
  FloatS1D MaxConstraintS1D, MinConstraintS1D;
  GetConstraints ((const PinML) pin, Property, MaxConstraintS1D, MinConstraintS1D);
  MaxConstraint = MaxConstraintS1D[0];
  MinConstraint = MinConstraintS1D[0];
}

void UTL_TMU::GetConstraints (const PinML& pins, const TMU_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint)
{
  FloatS1D MaxConstraintS1D, MinConstraintS1D;
  GetConstraints (pins, Property, MaxConstraintS1D, MinConstraintS1D);
  MaxConstraint = MaxConstraintS1D[0];
  MinConstraint = MinConstraintS1D[0];
}

void UTL_TMU::GetConstraints (const PinML& pins, const TMU_CONSTR& Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint)
{
  //Region_Timer rt ("UTL_TMU::GetConstraints", __FILE__, __LINE__, "M1D");
  IDRIVER_TRACE();
  TMU_PR tmu_property = ConvertConstrProp(Property);
  if (tmu_property != NUM_TMU_PROPS )tmuPropertyManager->GetPropertyConstraints (tmu_property, pins, MinConstraint, MaxConstraint);
}

//--------------
void UTL_TMU::GetConstraints (const PinM& pin, const TMU_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint)
{
  IntS1D MaxConstraintS1D, MinConstraintS1D;
  GetConstraints ((const PinML) pin, Property, MaxConstraintS1D, MinConstraintS1D);
  MaxConstraint = MaxConstraintS1D[0];
  MinConstraint = MinConstraintS1D[0];
}

void UTL_TMU::GetConstraints (const PinML& pins, const TMU_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint)
{
  IntS1D MaxConstraintS1D, MinConstraintS1D;
  GetConstraints (pins, Property, MaxConstraintS1D, MinConstraintS1D);
  MaxConstraint = MaxConstraintS1D[0];
  MinConstraint = MinConstraintS1D[0];
}

void UTL_TMU::GetConstraints (const PinML& pins, const TMU_CONSTR& Property, IntS1D& MaxConstraint, IntS1D& MinConstraint)
{
  //Region_Timer rt ("UTL_TMU::GetConstraints", __FILE__, __LINE__, "M1D");
  IDRIVER_TRACE();
  TMU_PR tmu_property = ConvertConstrProp(Property);
  if (tmu_property != NUM_TMU_PROPS )tmuPropertyManager->GetPropertyConstraints (tmu_property, pins, MinConstraint, MaxConstraint);
}

//--------------
void UTL_TMU::GetConstraints (const PinM& pin, const TMU_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint)
{
  UnsignedS1D MaxConstraintS1D, MinConstraintS1D;
  GetConstraints ((const PinML) pin, Property, MaxConstraintS1D, MinConstraintS1D);
  MaxConstraint = MaxConstraintS1D[0];
  MinConstraint = MinConstraintS1D[0];
}

void UTL_TMU::GetConstraints (const PinML& pins, const TMU_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint)
{
  UnsignedS1D MaxConstraintS1D, MinConstraintS1D;
  GetConstraints (pins, Property, MaxConstraintS1D, MinConstraintS1D);
  MaxConstraint = MaxConstraintS1D[0];
  MinConstraint = MinConstraintS1D[0];
}

void UTL_TMU::GetConstraints (const PinML& pins, const TMU_CONSTR& Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint)
{
  IDRIVER_TRACE();
  TMU_PR tmu_property = ConvertConstrProp(Property);
  if (tmu_property != NUM_TMU_PROPS )tmuPropertyManager->GetPropertyConstraints (tmu_property, pins, MinConstraint, MaxConstraint);
}

//-------------------------------------------------------------------------------------------------

/// Default constructor
TMULevelStruct::
TMULevelStruct() :
    Voh(), Vmid(), Vol()
{
    // Intentionally left blank
}

/// Constructor for creating simulated Levels setup values
TMULevelStruct::
TMULevelStruct(const UnsignedS& NumPins, const FloatM& voh, const FloatM& vmid, const FloatM& vol) :
    Voh(NumPins, voh), Vmid(NumPins, vmid), Vol(NumPins, vol)
{
    // Intentionally left blank
}

/// Constructor for creating simulated Levels setup values
TMULevelStruct::
TMULevelStruct(const FloatM1D& voh, const FloatM1D& vmid, const FloatM1D& vol) :
    Voh(voh), Vmid(vmid), Vol(vol)
{
    // Intentionally left blank
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
