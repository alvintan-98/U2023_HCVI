/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIZSetupTest.cpp                 ***/
/***                    Description:  TIZSetupTest source file       ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include <Unison.h>

extern StringS PinMakeArrayInit(StringS PinName, StringS TCNum, StringS PinNum, StringS PFflag);
extern StringS PinGet(PinML pin, StringS rtntype);
extern BoolS PinMakeArray(StringS PinName, StringS TCNum, StringS PinNum, StringS PFflag);
IntM counter6 = 0;
IntM counter7 = 0;

bool SetMeasVal(StringS paramstr, const BasicVar Val)
{
  Object obj = Object :: Find(paramstr);
  if(obj.Valid() && obj.GetType() == OBJ_PARAM) {  //found parameter
     Parameter myparam = obj;
     myparam.SetMeasureValue(Val);
     return(true);
  } 					  
  return (false);
}

BasicVar ReadGlobSpec(const char * Flag) 
{   
  Object obj = Object :: Find(Flag);
  if (obj.Valid()) {  //found parameter
      if (obj.GetType() == OBJ_PARAM) {					      
  	  Parameter myparam = obj; 
          Expression myexpr = myparam.GetExpression(PARAM_MEAS);
          BasicVar myvar = myexpr.GetValue();
          return myvar;		 
      }
      else {
        return UTL_VOID;
      }
  }   
  else {
     return UTL_VOID;
  }
}

bool DoPinLoop(const PinML &SetupPins, SITE site)
{
  int npins = SetupPins.GetNumPins();
  FloatM single_meas = 0.0;
  FloatM simulator_meas = 0.0;
  UnsignedM averages = 5;
  FloatS meas_delay = 1ms;
  
  TMResultM PINRSLT = TM_NOTEST;
  StringM ZSetupFailTCPin;
  StringM ZSetupFailPin;
  StringM ZSetupFailPinName;
  StringM ZSetupPassTCPin;
  StringM ZSetupPassPin;
  StringM ZSetupPassPinName;
  BoolM ZSetupRes = true;

  for (int ii = 0; ii < npins; ii++)  
  {
    PinM ZSetupCurrentPin = SetupPins[ii];
    if (ZSetupCurrentPin == UTL_VOID)
      break; 
    SetMeasVal("TIZSetupCurrentPin", ZSetupCurrentPin); 
    single_meas = 0.0;    
    DCTEST.Setup (ZSetupCurrentPin, VI_FORCE_V, -1V, -1V, VI_MEASURE_I, 1mA, 1mA, -1mA, 300uA, -300uA); 
    DCTEST.Measure (ZSetupCurrentPin, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, meas_delay, UTL_VOID, averages, single_meas, simulator_meas);	 
    FloatM LowLimits = DCTEST.GetLowLimits (ZSetupCurrentPin);
    FloatM HighLimits = DCTEST.GetHighLimits (ZSetupCurrentPin);
    PINRSLT = DLOG.Value(ZSetupCurrentPin, single_meas, LowLimits, HighLimits);
    
    DCTEST.Setup (ZSetupCurrentPin, VI_FORCE_V, 0V, 0V, VI_MEASURE_I, 1mA, 1mA, -1mA);
    if(PINRSLT[site] == TM_PASS){
      counter7[site]++;
      ZSetupFailTCPin[site] = PinGet(ZSetupCurrentPin,"%n");
      ZSetupFailPin[site] = PinGet(ZSetupCurrentPin,"%d");
      ZSetupFailPinName[site] = PinGet(ZSetupCurrentPin,"%p");
      
      SetMeasVal("TIZSetupFailTCPin", ZSetupFailTCPin);
      SetMeasVal("TIZSetupFailPin", ZSetupFailPin);
      SetMeasVal("TIZSetupFailPinName", ZSetupFailPinName);
      
      PinMakeArray("FAIL",ZSetupFailPin[site],ZSetupFailTCPin[site],ZSetupFailPinName[site]);
      ZSetupRes[site] = false;
      SetMeasVal("TIZSetupRes", ZSetupRes);
      fprintf(stdout, "FAILED AutoZ OPENS test on Channel %s\n",(const char*)ZSetupFailTCPin[site]);
      
    }
    else{
      counter6[site]++;
      ZSetupPassTCPin[site] = PinGet(ZSetupCurrentPin,"%n");
      ZSetupPassPin[site] = PinGet(ZSetupCurrentPin,"%d");
      ZSetupPassPinName[site] = PinGet(ZSetupCurrentPin,"%p");
      
      SetMeasVal("TIZSetupPassTCPin", ZSetupPassTCPin);
      SetMeasVal("TIZSetupPassPin", ZSetupPassPin);
      SetMeasVal("TIZSetupPassPinName", ZSetupPassPinName);
      
      PinMakeArray("PASS",ZSetupPassPin[site],ZSetupPassTCPin[site],ZSetupPassPinName[site]);
      fprintf(stdout, "PASSED AutoZ OPENS test on Channel %s\n",(const char*)ZSetupPassTCPin[site]);
    }
  }
  DCTEST.Setup (SetupPins, VI_FORCE_V, 0V, 0V, VI_MEASURE_I, 1mA, 1mA, -1mA);	  
  SetMeasVal("TIZSetupPassNumPins", (IntM)counter6);
  SetMeasVal("TIZSetupFailNumPins", (IntM)counter7);
  return true;
}


TMResultM TIZSetupTest(PinML AutoZPins) {

  TMResultM sim_result = TM_PASS;
  TMResultM my_result = TM_PASS;
  PinML ZSetupPins = AutoZPins;
  counter6 = 0;
  counter7 = 0;  
  
  SetMeasVal("TIZSetupPassPin", (StringM)"");
  SetMeasVal("TIZSetupFailTCPin", (StringM)"");
  SetMeasVal("TIZSetupFailPin", (StringM)"");
  SetMeasVal("TIZSetupPassTCPin", (StringM)"");
  SetMeasVal("TIZSetupPassPinName", (StringM)"");
  SetMeasVal("TIZSetupFailPinName", (StringM)"");
  SetMeasVal("TIZSetupRes", (BoolM)true);
  Sites present_sites = ActiveSites;
  SiteIter site_iter = ActiveSites.Begin();
  SITE site;
  
  FloatM1D current_result(ZSetupPins.GetNumPins(),0.0); 
  FloatM1D sim_meas(ZSetupPins.GetNumPins(),0.0);   
  UnsignedM Measurement_averages = 5;
  FloatS delay = 1ms;
  
  TMResultM local_result = TM_NOTEST; 
   
  DCTEST.Setup (ZSetupPins, VI_FORCE_V, 0V, 0V, VI_MEASURE_I, 1mA, 1mA, -1mA);
  TIME.Wait(10ms);
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++){ 
    site = site_iter.GetValue();
    RunTime.SetActiveSites(site);
    PinMakeArrayInit("p1","p2","p3","p4");
    IntM ZSetupPassNumPins = (ReadGlobSpec("TIZSetupPassNumPins")).GetIntM();
    if((ZSetupPassNumPins != UTL_VOID) && (ZSetupPassNumPins[site] > 0)) {
      DoPinLoop(ZSetupPins, site);
    }
    else {
      DCTEST.Setup (ZSetupPins, VI_FORCE_V, -1V, -1V, VI_MEASURE_I, 1mA, 1mA, -1mA, 30uA, -30uA); 
      DCTEST.Measure (ZSetupPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, delay, UTL_VOID, Measurement_averages, current_result, sim_meas);	 
      FloatM1D LowLimits = DCTEST.GetLowLimits (ZSetupPins);
      FloatM1D HighLimits = DCTEST.GetHighLimits (ZSetupPins);
      local_result = DLOG.Value(ZSetupPins, current_result, LowLimits, HighLimits);
      DCTEST.Setup (ZSetupPins, VI_FORCE_V, 0V, 0V, VI_MEASURE_I, 1mA, 1mA, -1mA); 
      TIME.Wait(10ms);
      if(local_result[site] == TM_FAIL){ //failed
         DoPinLoop(ZSetupPins, site);
      }
      else {
        SetMeasVal("TIZSetupFailNumPins", (IntM)ZSetupPins.GetNumPins()); 
	SetMeasVal("TIZSetupPassNumPins", (IntM)0);
	
      }    
    }
    fprintf(stdout, "ZTest complete, %d pins pass site %d\n", (int)counter6[site], site);

  }
  RunTime.SetActiveSites(present_sites);
  return(my_result);

}

