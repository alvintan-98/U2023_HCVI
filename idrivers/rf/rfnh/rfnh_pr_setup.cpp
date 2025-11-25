/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh.h"
#include "rf/rfnh/rfnh_hardware.h"
#include "rfnh_driver.h"


extern RFNH_HARDWARE *         RFNHHW;
extern UTL_RF_SETUP_MANAGER*   RFNHSM;
extern RFNH_DRIVER*            RFNHDRV;
extern UTL_RESOURCE_MANAGER*   RFNHRM;

/************************************************
 * UTL_RFNH_PR_SETUP::CheckPortModuleConstraint()
 * mark port modules used for source and/or measure
 *************************************************/
bool UTL_RFNH_PR_SETUP::CheckPortModuleConstraint()
{
	std::string me("IN: UTL_RFNH_PR_SETUP::CheckPortModuleConstraint");
	// mark all port modules as available for source and measure
	for (unsigned short port = 0 ; port < RFNH_MAX_PORTS; port++)
    {
		SrcPorts[port] = false;
		MsrPorts[port] = false;
    }
	numMsrPorts=0;
	PinML pins;
	UTL_RF_SETUP_PIN* p_pin = RFNHSM->GetSetupToResolve()->FirstPin();
	do
	{
		// get pins
		pins = p_pin->GetPins();
		
		// get internal version of the pin (and filter it by hardware type)
		utl_IPinML ipins = UTL_GetInternalPinML(pins);
		ipins.SetFilter(utl_HWAttr(RFNHDRV->HWTypeRFNH));
		utl_IPinMLIter i_pin;
		int  numResouces = 0;
		for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++,  numResouces++);

		if(numResouces == 0)
			return false ;
		
		// check for single port per port module
		for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++)
		{
			// get pin info
			int	 	inst = (*i_pin).GetInstance();

			// check if source pin
			if (p_pin->IsSource())
			{
			  // mark port module as used for source
			  SrcPorts[inst] = true;
			}
		  
			// check if measure pin
			if (p_pin->IsMeasure())
			{
			  // mark port module as used for measure
			  MsrPorts[inst] = true;
			  MsrPortInstances[numMsrPorts]=inst;
			  numMsrPorts++;
			}
		}
	}
	while (p_pin = RFNHSM->GetSetupToResolve()->NextPin());
	logStatus("%s",me.c_str());
	return true;
}


/********************************************
 * UTL_RFNH_PR_SETUP::ResolveMeasure()
 * resolve resources used for measure (dig)
 *******************************************/
bool UTL_RFNH_PR_SETUP::ResolveMeasure()
{

  logStatus("IN: UTL_RFNH_PR_SETUP::ResolveMeasure numMsrPorts=%d",numMsrPorts);
  // loop all measure pins

  PinML pins;
  UTL_RF_SETUP_PIN* p_pin = RFNHSM->GetSetupToResolve()->FirstPin();
  if(p_pin==NULL){
    logStatus("ERROR:  NULL pin returned at start");
    return false;
  }
  unsigned short port_index=0;
  do{
    if(p_pin==NULL){
      logStatus("ERROR:  NULL pin returned in loop");
      return false;
    }
    // get pins
    pins = p_pin->GetPins();
    
    // if digitizers needed
    if (p_pin->IsMeasure())
	{
		// get internal version of the pin (and filter it by hardware type)
		utl_IPinML ipins = UTL_GetInternalPinML(pins);
		ipins.SetFilter(utl_HWAttr(RFNHDRV->HWTypeRFNH));
		
		utl_IPinMLIter i_pin;
		int  numResouces = 0;
		for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++,  numResouces++);
		if(numResouces == 0)
		  return false;
		
		int num_pins = ipins.GetNumPins();
		
		// loop pins
		
		UnsignedM1D dig_resource(num_pins);
		utl_IRWUnsignedM1DIter i_dig_resource(dig_resource, i_pin);
		BoolM1D sys_coax(num_pins);
		utl_IRWBoolM1DIter i_sys_coax(sys_coax, i_pin);
		for (i_pin = ipins.Begin(), port_index=0; !i_pin.End() ; i_pin++,port_index++)
		{
			// create resource
			*i_dig_resource = RFNHRM->GetFirstResource(RFNHRM->GetResourceType("DIGNH")) + MsrPortInstances[port_index];
			logStatus("      MsrPortInstance=%d i_dig_res=%d",MsrPortInstances[port_index],*i_dig_resource);

			// define coax path
			*i_sys_coax = true;//BOB((MsrPort[port_index] % 2) == (dig_index[port_index] % 2));

		}
	
		// add digitizer pin and coax paths to setup
		p_pin->SetDIGPins(dig_resource, sys_coax);
	}
	p_pin = RFNHSM->GetSetupToResolve()->NextPin();
  }
  while (p_pin != NULL);
  return true;

}

/*******************************************
 * UTL_RFNH_PR_SETUP::ResolveSource()
 * resolve resources used for source (gen and awg)
 ***********************************************/
bool UTL_RFNH_PR_SETUP::ResolveSource()
{
  std::string me("IN: UTL_RFNH_PR_SETUP::ResolveSource");
  
 
  PinML pins;
  UTL_RF_SETUP_PIN* p_pin = RFNHSM->GetSetupToResolve()->FirstPin();
  unsigned firstAwgInstance = RFNHRM->GetFirstResource(RFNHRM->GetResourceType("AWGNH"));
  bool brick1Resolved=false;
  bool brick2Resolved=false;

  do
    {
      // get pins
      pins = p_pin->GetPins();
      // check for source bit
      if (p_pin->IsSource() && (p_pin->GetSetupMode()==RF_SOURCE_MOD))
	{
	  // get internal version of the pin (and filter it by hardware type)
	  utl_IPinML ipins = UTL_GetInternalPinML(pins);
	  ipins.SetFilter(utl_HWAttr(RFNHDRV->HWTypeRFNH));

	  utl_IPinMLIter i_pin;
	  int  numResouces = 0;
	  for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++,  numResouces++);
	  if(numResouces == 0)
		  return false;

	  // count pins
	  int num_pins = ipins.GetNumSites() * ipins.GetNumPins();
	  
	  UnsignedM1D awg_resource[2][2];
	  utl_IRWUnsignedM1DIter i_awg_resource[2][2];
	  //Init arrays
	  RF_TONE lastTone=p_pin->GetLastTone();
	  for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
	    for (RF_TONE tone = RF_TONE_1 ; tone <= p_pin->GetLastTone() ; ++tone)
	      {
		i_awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1].Install(i_pin);
		awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1].Resize(num_pins);
		i_awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1].Install(awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1]);
	      }
	  // loop all ports
	  for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++)
	    {
	      unsigned instance;
	      if (p_pin->GetAWGsNeeded() > 0){
		instance = firstAwgInstance;
		unsigned brick = PORT_TO_BRICK((*i_pin).GetInstance()+1);
		if(brick==1){
		  //		  if(brick1Resolved)
		  //continue;
		  //		  else
		  brick1Resolved = true;
		}else if(brick == 2){
		  //		  if(brick2Resolved)
		  //continue;
		  //		  else{
		  brick2Resolved=true;
		  instance+=4;
		}
		
		*i_awg_resource[RF_MODULATION_I][RF_TONE_1] = instance; //AWGNH1 is I dac
		*i_awg_resource[RF_MODULATION_Q][RF_TONE_1] = instance+1; //AWGNH2 is Q dac
		if(lastTone==RF_TONE_2){
		  *i_awg_resource[RF_MODULATION_I][RF_TONE_2] = instance+2; //AWGNH3 is I corretion dac
		  *i_awg_resource[RF_MODULATION_Q][RF_TONE_2] = instance+3; //AWGNH3 is Q corretion dac
		}
	      }
	    }
	  if( brick1Resolved || brick2Resolved){
	    if (p_pin->GetAWGsNeeded() > 0)
	      p_pin->SetAWGPins(awg_resource);
	  }else{
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup RFNH: Cannot resolve generators/awgs", UTL_VOID, NO_SITES, "Setup", 
			    RFNHSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
	    RFNHSM->GetSetupToResolve()->SetResolved(false);
	    return false;
	  }
	}//IsSource
    }//do
  while (p_pin = RFNHSM->GetSetupToResolve()->NextPin());
  
  
  // if we got here we are good
  logStatus("%s",me.c_str());
  return true;
}

// digitizer index # (0-7) based on instance
unsigned short RFNH_DIG_INDEX(const int instance){return instance;}

/***************************************************
 * UTL_RFNH_PR_SETUP::ResolveReservedResources()
 * mark dsp (awg or dig) resources reserved by user
 ***************************************************/
void UTL_RFNH_PR_SETUP::ResolveReservedResources ()
{
  logStatus("IN: UTL_RFNH_PR_SETUP::ResolveReservedResources");

  // mark dsp resources as not reserved
  for (unsigned short i = 0 ; i < RFNH_AWG_CHANNELS ; i++)
    AWGReserved[i] = false;
  for (unsigned short i = 0 ; i < RFNH_DIG_CHANNELS ; i++)
    DIGReserved[i] = false;
  
  // check for reserved resources (awg, dig or gen)
  SrcPin = false;
  MsrPin = false;
  PinML pins;
  UTL_RF_SETUP_PIN* p_pin = RFNHSM->GetSetupToResolve()->FirstPin();
  do
    {
      pins = p_pin->GetPins();
      logStatus("    pinName=%s",(const char *)pins.GetName());
      
#ifdef BOB //Need to resolve this after May 29 2012 rebase. For now, compile
      // resolve reserved resources
      if (p_pin->IsReserved())
	{
	  // get internal version of the pin (and filter it by hardware type)
	  utl_IPinML ipins = UTL_GetInternalPinML(pins);
	  const char* dsp = (p_pin->UseDigitizer() ? "dignh" : "awgnh");
	  ipins.SetFilter(utl_HWAttr(UTL_DRIVER_MANAGER::GetDriverManager()->GetHardwareType(dsp, dsp)));
	  
	  // mark channel as unavailable
	  utl_IPinMLIter i_pin;
	  for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++)
	    {
	      // mark awg or dig as unavailable
	      if (p_pin->UseDigitizer())
		DIGReserved[RFNH_DIG_INDEX((*i_pin).GetInstance())] = true;
	      else
		AWGReserved[RFNH_AWG_INDEX((*i_pin).GetInstance())] = true;
	      
	      // debug
	      logStatus("    RESERVED: %s[%d]\n", (p_pin->UseDigitizer() ? "DIG" : "AWG"), 
			(p_pin->UseDigitizer() ? RFNH_DIG_INDEX((*i_pin).GetInstance()) : RFNH_AWG_INDEX((*i_pin).GetInstance()) ));
	    }
	}
      else // mark pins to be resolved
#endif
	{
	  SrcPin = (SrcPin ? SrcPin : p_pin->IsSource()); 
	  MsrPin = (MsrPin ? MsrPin :  p_pin->IsMeasure()); 
	}
    }
  while (p_pin = RFNHSM->GetSetupToResolve()->NextPin());
  logStatus("      SrcPin=%d  MsrPin=%d",SrcPin,MsrPin);
}

/***************************************************
 * UTL_RFNH_PR_SETUP::Write
 ****************************************************/
void UTL_RFNH_PR_SETUP::Write(const StringS& value)
{
  logStatus("IN: UTL_RFNH_PR_SETUP::Write");

 // add check here to see if we need to call this driver.  IF we have any NH pins


  // check for user reserved dsp (awg and dig) resources and mark them as unavailable for resolver
  ResolveReservedResources();

  // mark port modules used for source and measure, rejecting multiple ports used per port module
  bool ok= CheckPortModuleConstraint();

  if (SrcPin && ok)
    ok = ResolveSource();

  if (MsrPin && ok)
    ok = ResolveMeasure();

  RFNHSM->SetResolved(ok);


}
