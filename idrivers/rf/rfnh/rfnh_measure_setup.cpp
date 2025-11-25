/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh.h"
#include "rfnh_driver.h"
#include "rfnh_properties.h"
#include "rfnh_data.h"
#include "nh_synth_io.h"
#include <cmath>

#include <string>
#include "testerbus/manager/TesterBusIf.h"

extern RFNH_HARDWARE *         RFNHHW;
extern UTL_RF_SETUP_MANAGER*   RFNHSM;
extern RFNH_DRIVER*            RFNHDRV;
extern UTL_RESOURCE_MANAGER*   RFNHRM;
extern UTL_DELAY_MANAGER*      RFNHDM;
extern UTL_PROPERTY_MANAGER*   RFNHDSPPM;
extern UTL_WAVEFORM_MANAGER*   RFNHWM;

extern UTL_RFNH_PR_NH_RECV_RX_DSA *             RFNHRecvRXDsa;
extern UTL_RFNH_PR_NH_RECV_IF_DSA *             RFNHRecvIFDsa;
extern UTL_RFNH_PR_RF_CALFACTOR *               RFNHRFCalfactor;

extern StringS headType;

#ifdef BOB
// global data
extern unsigned int			RF32CaptureAverages;
extern double							RF32CaptureTime;
extern PinML							RF32DIGPins;
extern bool								RF32IsVector;
extern RF32_MEASURE_TYPE	RF32MeasureType;
extern double							RF32SetupDUTGain;
extern FloatM1D						RF32SetupIFFrequency;
extern FloatM1D						RF32SetupLevel;
extern FloatM1D						RF32SetupResBand;
extern PinML							RF32SecondaryPins;
#endif

enum CAL_FACTORS
  {
    RFNH_SCALAR_MEASURE_RF_PATH_GAIN,
    RFNH_SCALAR_MEASURE_IF_PATH_DELTA_GAIN,
    RFNH_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN,
    RFNH_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET,
    RFNH_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN,
    RFNH_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET,
  };
//TEMPORARY until we get cal factor API
double nomFactors[10]={0,0,0,0,0,0,0,0,0,0};
const double DIG_INPUT_LEVEL = 4.0; //+4dbm
/**************************************************************
 * UTL_RFNH_PR_USER_MEASURE_SETUP::SetupMeasure()
 *       setups measure based on level and frequency
 *************************************************************/
RFNH_RECV_GAIN UTL_RFNH_PR_USER_MEASURE_SETUP::Setup (const RF_PORT port, const RF_MEASURE_MODE mode, const double level, const double RFfrequency, 
						      const unsigned short harmonic, const double IFfrequency,  const short dig_det,
						      const RF_FILTER_TYPE filter_type, const double filter_frequency, 
						      const RF_PERFORMANCE performance, const RF_IF_PATH if_path)
{
  RFNHRecvGainS path;
  RFNHRecvDiscS defaultDisc;
  RFNHRecvFEPathS fe;
  RFNHRecvIFFilterS defaultIfFilter;
  RFNHRecvIFFilterS userIfFilter;
  unsigned slot; 

  logStatus("IN: UTL_RFNH_PR_USER_MEASURE_SETUP::Setup:");
  logStatus("     port=%d, mode=%d, maxLevel=%f, RFfreq=%f, harmonic=%d, IFfreq=%f, dig_det=%d,  type=%d, filter=%f)", 
	    port, mode, level, RFfrequency, harmonic, IFfrequency, dig_det, filter_type, filter_frequency);

  path = RFNH_DATA::GetMeasurePath(level,performance == RF_PERFORMANCE_HIGH_LINEARITY);
  

  defaultDisc = RFfrequency <= 1.6e9 ? DISC_NO_FILTER : RFfrequency < 3.1e9 ? DISC_HPF_1_6_GHZ : DISC_HPF_3_1_GHZ;

  defaultIfFilter=IF_LPF_65_MHZ;

  if(filter_frequency==0)
    userIfFilter=defaultIfFilter;
  else
    userIfFilter = (filter_frequency > 65e6) ? IF_LPF_200_MHZ : IF_LPF_65_MHZ;

  if(mode==RF_SCALAR)
    fe=FE_RECV;
  else
    fe=FE_LOOPBACK;

  // get slot#
  unsigned brick=PORT_TO_BRICK(port);
  slot=GetNHBrickSlot(brick);
  logStatus("     brick=%d, slot=%d)", brick, slot);

  // adjust frequency based on harmonic # (after selecting discriminator)
  double msr_frequency = RFfrequency * harmonic;
    
  // get factors for path (based on level or given)
  float nomGain = RFNH_DATA::GetMeasureNomGain(path,RFfrequency );
  double dig_target_level =DIG_INPUT_LEVEL;

  //Calculate attenuation

  double total_atten/*, saveTotalAtten*/;
  float cableLoss=0.0;
  
  if(headType == "")
	  headType = SYS.GetTestHeadType();

  std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if((headType == "DMD") || ( systemType.compare("DMD") == 0 ))
  {
//    printf("User Measure Setup Applying Diamond Cableloss \n");
    cableLoss=RFNH_DATA::GetDiamondCableLoss(RFfrequency);
  }
  else if((headType == "DMDx") || ( systemType.compare("PHX") == 0 ))
  {
//    printf("User Measure Setup Applying DiamondX Cableloss \n");
    cableLoss=RFNH_DATA::GetDiamondXCableLoss(RFfrequency);
  }
      
  /*saveTotalAtten=*/total_atten=(level +nomGain) - dig_target_level ; //- cableLoss;

#ifdef BOB_OBSELETE //Replaced by James' code below 0428
  //BOB 10.09 saveTotalAtten=total_atten=fabs(total_atten);
  double ifDSA =0.0;//= total_atten >= 31 ? 31 : ceil(total_atten);
  // total_atten-=ifDSA;
  double rxDSA =0.0;// total_atten > 31? 31: ceil(total_atten );
  if(total_atten >31.0){
    ifDSA=31.0;
    rxDSA= ceil(total_atten - ifDSA);
  }else{
    if(total_atten <0)
      ifDSA=0.0;
    else
      ifDSA=ceil(total_atten);
  }
#endif
  /////JAMES code 0429
  double minIfDsa = 0.0;
  if(RFfrequency<200e6)
    minIfDsa = 15.0;
  
  double ifDSA =0.0;
  double rxDSA =0.0;	
  if(total_atten >31.0){
    ifDSA=31.0;
    rxDSA= ceil(total_atten - ifDSA);
  }else{
    
    if(total_atten<minIfDsa)
      ifDSA = minIfDsa;
    else
      ifDSA=ceil(total_atten);
  }   
  
  if(rxDSA> 31.0)
    rxDSA = 31.0;
  
  ////End James code
  

  logStatus("    nomGain=%f toral_atten=%f ifDSA=%f rxDSA=%f",nomGain,total_atten,ifDSA,rxDSA);
//  if(isDataviewerOn())
//    printf("FRM RFNH_RECV: nomGain=%7.2f toral_atten=%7.2f ifDSA=%7.2f rxDSA=%7.2f path=%d\n",nomGain,total_atten,ifDSA,rxDSA,path.GetScalarValue());

  bool loadIFdsa=false,loadRXdsa=false;

  if(RFNHRecvIFDsa->GetCache(port - 1)<=ifDSA)
    RECV_IO::SetRecvDsa(slot, IF_DSA, PORT_TO_CHAN((unsigned)port) , ifDSA);
  else
    loadIFdsa=true;

  if(RFNHRecvRXDsa->GetCache(port - 1)<=rxDSA)
    RECV_IO::SetRecvDsa(slot, RX_DSA, PORT_TO_CHAN((unsigned)port) , rxDSA);
  else
    loadRXdsa=true;
  RECV_IO::SetRecvPath(slot, path, defaultDisc, fe, ((userIfFilter != defaultIfFilter) ? userIfFilter : defaultIfFilter),PORT_TO_CHAN((unsigned)port));

  if(loadIFdsa)
    RECV_IO::SetRecvDsa(slot, IF_DSA, PORT_TO_CHAN((unsigned)port) , ifDSA);
  if(loadRXdsa)
    RECV_IO::SetRecvDsa(slot, RX_DSA, PORT_TO_CHAN((unsigned)port) , rxDSA);

  double srcDSA = (fe==FE_LOOPBACK ? 0.0 : 31.0); //Isolate the Source half of the port except for loopback measurements

  RECV_IO::SetRecvDsa(slot,SRC_DSA,PORT_TO_CHAN((unsigned)port), srcDSA);//Isolate the Source half of the port

  RFNHRecvIFDsa->SetCache(port - 1,ifDSA);
  RFNHRecvRXDsa->SetCache(port - 1,rxDSA);
  RFNHRecvSrcDsa->SetCache(port - 1,31.0);
  RFNHRecvSrcDsa->SetCache(port,srcDSA);


  SYN_FREQ::SetMsrFrequency(slot, IFfrequency);

  GainPath gPath;
  switch(path)
    {
    case RECV_THRU_THRU:
      gPath=NH_THRU_THRU;
      break;
    case RECV_GAIN_THRU:
      gPath=NH_GAIN_THRU;
      break;
    case RECV_THRU_GAIN:
      gPath=NH_THRU_GAIN;
      break;
    case RECV_GAIN_GAIN:
      gPath=NH_GAIN_GAIN;
      break;
    default:
      gPath=NH_GAIN_GAIN;;
      break;
    };
  float nominalCalFactor = (nomGain -ifDSA -rxDSA)*-1.0;

  if((RECV_IO::isCalFileLoaded(slot)==false) && !using_sim){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Receive Calibration File was not loaded", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }

  unsigned int RxKey, IFKey;
  RxKey = RECV_IO::MakeRxKey(port,gPath,rxDSA);
  if(RxKey == NH_BAD_KEY){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Rx Calibration Key Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  int statusCode=0;
  double rxCalf=RECV_IO::GetCalfactor(slot,port,RFfrequency,RxKey, statusCode);
  if(rxCalf == NH_BAD_CAL_FACTOR_D){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Rx Calibration Factor Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
    //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Rx Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);  
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Rx Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(RFfrequency), __FILE__, __LINE__); 
  }
 
  /////////////James code added 0429
  double ifReferenceCalf = 0.0;
  if(RFfrequency < 200e6)	//If calfactor is relative to 15dB IF DSA calfactor for FM band. Relative to 0dB for other bands
    {
      IFKey = RECV_IO::MakeIfKey(port,minIfDsa);
      if(IFKey == NH_BAD_KEY){
	UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Key Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return path;
      }
      ifReferenceCalf=RECV_IO::GetIfCalfactor(slot,port,IFKey);
      if(ifReferenceCalf == NH_BAD_CAL_FACTOR_D){
	UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Factor Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return path;
      }  
    }
  //////////End James code  
  
  IFKey = RECV_IO::MakeIfKey(port,ifDSA);
  if(IFKey == NH_BAD_KEY){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Key Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  double ifCalf=RECV_IO::GetIfCalfactor(slot,port,IFKey);
  if(ifCalf == NH_BAD_CAL_FACTOR_D){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Factor Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  ifCalf-=ifReferenceCalf;///James code added 0429

  // save rf and if gain to be used by read statements
  RFNHRFGain->SetCache(port - 1,(rxCalf + cableLoss) * -1.0 ); // if the factor is negative multiply by -1 so its a gain
  RFNHRFCalfactor->SetCache(port - 1,rxCalf - cableLoss + ifCalf);
  RFNHIFGain->SetCache(port - 1,ifCalf);
//  if(isDataviewerOn())
//    printf("          RFNHRFGain=%f\n",(rxCalf + cableLoss) * -1.0);
//  if(isDataviewerOn())
//    printf("          RFNHRFCalfactor=%f\n",rxCalf - cableLoss + ifCalf);

  RECV_IO::LogCalData(port, RFfrequency, IFfrequency, gPath, level,  nomGain, total_atten ,ifDSA, rxDSA, rxCalf, ifCalf);
  return path;
}



/**************************************************************
 * UTL_RFNH_PR_USER_MEASURE_SETUP::SetupMeasure()
 *       setups measure based on frequency path and DSA settings
 *************************************************************/


RFNH_RECV_GAIN UTL_RFNH_PR_USER_MEASURE_SETUP::Setup (const RF_PORT port, const RF_MEASURE_MODE mode, const double RFfrequency, 
						      const unsigned short harmonic, const double IFfrequency,  const short dig_det, const RF_PATH RFpath, const double RXDSA, 
                  const double IFDSA, const RF_FILTER_TYPE filter_type, const double filter_frequency, 
						      const RF_PERFORMANCE performance, const RF_IF_PATH if_path)
{
  RFNHRecvGainS path;  
  RFNHRecvDiscS defaultDisc;
  RFNHRecvFEPathS fe;
  RFNHRecvIFFilterS defaultIfFilter;
  RFNHRecvIFFilterS userIfFilter;
  unsigned slot; 

  logStatus("IN: UTL_RFNH_PR_USER_MEASURE_SETUP::Setup:");
  logStatus("     port=%d, mode=%d, RFfreq=%f, harmonic=%d, IFfreq=%f, dig_det=%d,  type=%d, filter=%f, path=%d, rxdsa=%f, ifdsa=%f)", 
	    port, mode, RFfrequency, harmonic, IFfrequency, dig_det, filter_type, filter_frequency, RFpath, RXDSA, IFDSA);
 
  switch(RFpath)
    {
    case RF_THRU_THRU:
      path=RECV_THRU_THRU;
      break;
    case RF_GAIN_THRU:
      path=RECV_GAIN_THRU;
      break;
    case RF_THRU_GAIN:
      path=RECV_THRU_GAIN;
      break;
    case RF_GAIN_GAIN:
      path=RECV_GAIN_GAIN;
      break;
    default:
      path=RECV_GAIN_GAIN;;
      break;
    };  

  defaultDisc = RFfrequency <= 1.6e9 ? DISC_NO_FILTER : RFfrequency < 3.1e9 ? DISC_HPF_1_6_GHZ : DISC_HPF_3_1_GHZ;

  defaultIfFilter=IF_LPF_65_MHZ;

  if(filter_frequency==0)
    userIfFilter=defaultIfFilter;
  else
    userIfFilter = (filter_frequency > 65e6) ? IF_LPF_200_MHZ : IF_LPF_65_MHZ;

  if(mode==RF_SCALAR)
    fe=FE_RECV;
  else
    fe=FE_LOOPBACK;

  // get slot#
  unsigned brick=PORT_TO_BRICK(port);
  slot=GetNHBrickSlot(brick);
  
  // adjust frequency based on harmonic # (after selecting discriminator)
  double msr_frequency = RFfrequency * harmonic;
    
  // get factors for path (based on level or given)
  float nomGain = RFNH_DATA::GetMeasureNomGain(path, RFfrequency );
  double dig_target_level =DIG_INPUT_LEVEL;

  //Calculate attenuation

  double total_atten;
  float cableLoss=0.0;
  if(headType == "")
	  headType = SYS.GetTestHeadType();

  std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if((headType == "DMD") || ( systemType.compare("DMD") == 0 ))
  {
//    printf("User Measure Setup Applying Diamond Cableloss \n");
    cableLoss=RFNH_DATA::GetDiamondCableLoss(RFfrequency);
  }
  else if((headType == "DMDx") || ( systemType.compare("PHX") == 0 ))
  {
//    printf("User Measure Setup Applying DiamondX Cableloss \n");
    cableLoss=RFNH_DATA::GetDiamondXCableLoss(RFfrequency);
  }
  
  ////End James code
  
  logStatus("    nomGain=%f toral_atten=%f ifDSA=%f rxDSA=%f",nomGain,total_atten,IFDSA,RXDSA);
//  if(isDataviewerOn())
//    printf("FRM RFNH_RECV: nomGain=%7.2f toral_atten=%7.2f IFDSA=%7.2f RXDSA=%7.2f path=%d\n",nomGain,total_atten,IFDSA,RXDSA,path.GetScalarValue());

  bool loadIFdsa=false,loadRXdsa=false;
  
// check the value so we do not over range the digitizer
  if(RFNHRecvIFDsa->GetCache(port - 1)<=IFDSA)
     RECV_IO::SetRecvDsa(slot, IF_DSA, PORT_TO_CHAN((unsigned)port) , IFDSA);
  else
    loadIFdsa=true;

  if(RFNHRecvRXDsa->GetCache(port - 1)<=RXDSA)
    RECV_IO::SetRecvDsa(slot, RX_DSA, PORT_TO_CHAN((unsigned)port) , RXDSA);
  else
    loadRXdsa=true;
  RECV_IO::SetRecvPath(slot, path, defaultDisc, fe, ((userIfFilter != defaultIfFilter) ? userIfFilter : defaultIfFilter),PORT_TO_CHAN((unsigned)port));

  if(loadIFdsa)
    RECV_IO::SetRecvDsa(slot, IF_DSA, PORT_TO_CHAN((unsigned)port) , IFDSA);
  if(loadRXdsa)
    RECV_IO::SetRecvDsa(slot, RX_DSA, PORT_TO_CHAN((unsigned)port) , RXDSA);

  RECV_IO::SetRecvDsa(slot,SRC_DSA,PORT_TO_CHAN((unsigned)port), 31.0);//Isolate the Source half of the port

  RFNHRecvIFDsa->SetCache(port - 1,IFDSA);
  RFNHRecvRXDsa->SetCache(port - 1,RXDSA);
  RFNHRecvSrcDsa->SetCache(port - 1,31.0);

  double minIfDsa = 0.0;
  if(RFfrequency<200e6)
    minIfDsa = 15.0;

  SYN_FREQ::SetMsrFrequency(slot, IFfrequency);

  GainPath gPath;
  switch(RFpath)
    {
    case RF_THRU_THRU:
      gPath=NH_THRU_THRU;
      break;
    case RF_GAIN_THRU:
      gPath=NH_GAIN_THRU;
      break;
    case RF_THRU_GAIN:
      gPath=NH_THRU_GAIN;
      break;
    case RF_GAIN_GAIN:
      gPath=NH_GAIN_GAIN;
      break;
    default:
      gPath=NH_GAIN_GAIN;;
      break;
    };
  float nominalCalFactor = (nomGain -IFDSA -RXDSA)*-1.0;

  if((RECV_IO::isCalFileLoaded(slot)==false) && !using_sim){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Receive Calibration File was not loaded", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }

  unsigned int RxKey, IFKey;
  RxKey = RECV_IO::MakeRxKey(port,gPath,RXDSA);
  if(RxKey == NH_BAD_KEY){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Rx Calibration Key Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  int statusCode;
  double rxCalf=RECV_IO::GetCalfactor(slot,port,RFfrequency,RxKey, statusCode);
  if(rxCalf == NH_BAD_CAL_FACTOR_D){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Rx Calibration Factor Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
    //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Rx Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);  
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Rx Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(RFfrequency), __FILE__, __LINE__); 
  }
 
  /////////////James code added 0429
  double ifReferenceCalf = 0.0;
  if(RFfrequency < 200e6)	//If calfactor is relative to 15dB IF DSA calfactor for FM band. Relative to 0dB for other bands
    {
      IFKey = RECV_IO::MakeIfKey(port,minIfDsa);
      if(IFKey == NH_BAD_KEY){
	UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Key Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return path;
      }
      ifReferenceCalf=RECV_IO::GetIfCalfactor(slot,port,IFKey);
      if(ifReferenceCalf == NH_BAD_CAL_FACTOR_D){
	UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Factor Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return path;
      }  
    }
  
  IFKey = RECV_IO::MakeIfKey(port,IFDSA);
  if(IFKey == NH_BAD_KEY){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Key Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  double ifCalf=RECV_IO::GetIfCalfactor(slot,port,IFKey);
  if(ifCalf == NH_BAD_CAL_FACTOR_D){
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "IF Calibration Factor Invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return path;
  }
  ifCalf-=ifReferenceCalf;///James code added 0429

  // save rf and if gain to be used by read statements
  RFNHRFGain->SetCache(port - 1,(rxCalf + cableLoss) * -1.0 ); // if the factor is negative multiply by -1 so its a gain
  RFNHRFCalfactor->SetCache(port - 1,rxCalf - cableLoss + ifCalf);
  RFNHIFGain->SetCache(port - 1,ifCalf);
//  if(isDataviewerOn())
//    printf("          RFNHRFGain=%f\n",(rxCalf + cableLoss) * -1.0);
//  if(isDataviewerOn())
//    printf("          RFNHRFCalfactor=%f\n",rxCalf - cableLoss + ifCalf);

  RECV_IO::LogCalData(port, RFfrequency, IFfrequency, gPath, 0.0, nomGain, total_atten ,IFDSA, RXDSA, rxCalf, ifCalf);
  return path;
}



/*********************************************************
 *  UTL_RFNH_PR_MEASURE_START::StartScalar
 ********************************************************/
void UTL_RFNH_PR_MEASURE_START::StartScalar(const utl_IPinML pins)
{
  logStatus("IN: UTL_RFNH_PR_MEASURE_START::StartScalar");

  // wait for hardware to be ready
  RFNHDM->WaitForSystem();

  // get # of pins
  unsigned short num_pins = pins.GetNumPins();

  // look for mixed averaging modes
  bool all_utp = true, all_pwr = true;
  bool utp[num_pins];
  unsigned int averages[num_pins];
  unsigned int max_pwr_averages = 0;
  for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES) ; !i_pin.End() ; i_pin++)
    {
      int	 	inst = (*i_pin).GetInstance();
      int pin_index = (*i_pin).GetPinIndex();
      averages[pin_index] = RFNHAverages->GetCache(inst);
      utp[pin_index] = (RFNHAverageMode->GetCache(inst) == RF_AVERAGE_UTP || averages[pin_index] == 1);
      if (utp[pin_index])
	all_pwr = false;
      else
	all_utp = false;
      if (!utp[pin_index] && averages[pin_index] > max_pwr_averages)
	max_pwr_averages = averages[pin_index];
    }
  
  
  // if utp averaging on some pins (or no averaging)
  PinML dig_pins = RFNHSM->GetDIGPins();
  PinML utp_dig_pins, pwr_dig_pins;
  if (!all_utp && !all_pwr)
    {
      for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
	if (utp[pin_index])
	  utp_dig_pins += dig_pins[pin_index];
	else
	  pwr_dig_pins += dig_pins[pin_index];
    }
  
  // if utp averaging on all pins (or no averaging)
  else if (all_utp)
    utp_dig_pins = dig_pins;
  
  // if utp averaging on all pins (or no averaging)
  else if (all_pwr)
    pwr_dig_pins = dig_pins;
  
  
  // if utp averaging (or no averaging)
  if (!all_pwr)
    RFNHDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);
  
  // if power averaging
  if (!all_utp)
    {
      // get # of pins
      unsigned short pwr_num_pins = pwr_dig_pins.GetNumPins();
      
      // waveform (make sure pointer is NULL)
      UTL_DSP_WAVEFORM* waveform[pwr_num_pins];
      for (unsigned short pin_index = 0 ; pin_index < pwr_num_pins ; pin_index++)
	waveform[pin_index] = NULL;
      
      // local storage per pin
      //double sample_rate[pwr_num_pins];
      bool complex[pwr_num_pins];
      unsigned int samples[pwr_num_pins];
      unsigned int td_size[pwr_num_pins];
      unsigned int fd_size[pwr_num_pins];
      
      // average averages
      for (unsigned int average = 0 ; average < max_pwr_averages ; average++)
	{
	  // start capture
	  RFNHDSPPM->WriteProperty(UTL_DSP_PR_START, pwr_dig_pins, 1);
	  
	  // wait for capture to finish
	  BoolM1D wait(pwr_num_pins);
	  RFNHDSPPM->GetProperty(UTL_DSP_PR_WAIT, pwr_dig_pins, wait);
	  
	  // get internal version of dig pins
	  utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);
	  
	  // debug
	  bool dump = (average == 0 || average == (max_pwr_averages - 1));
	  
	  // average all pins
	  for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = i_dig_pins.Begin() ; !i_pin.End() ; i_pin++, i_dig_pin++)
	    {
	      // get pin info
		  int	 	inst = (*i_pin).GetInstance();
		  RF_PORT 	port = (RF_PORT)(inst+1);
	      int pin_index = (*i_pin).GetPinIndex();
	      unsigned short slot = (*i_dig_pin).GetBoardSlot();
	      unsigned short chan = (*i_dig_pin).GetBoardChannel();
	      
	      // get info for each pin (no sites)
	      if (!waveform[pin_index])
		{
		  // get waveform
		  StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
		  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RFNHWM->FindWaveform(wave));
		  if (!waveform[pin_index])
		    {
		      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
		      return;
		    }
		  
		  // get data from cache
		  //sample_rate[pin_index] = RFNHSampleRate->GetCache(inst);
		  complex[pin_index] = RFNHDownConversion->GetCache(inst);
		  samples[pin_index] = RFNHSamples->GetCache(inst);
		  
		  // calculate actual capture offset and td_size
		  td_size[pin_index] = samples[pin_index] * (complex[pin_index] ? 2 : 1);
		  fd_size[pin_index] = td_size[pin_index] / 2 + (complex[pin_index] ? 0 : 1);
		  
		  
		}
	      
	      
	      // read data from digitizer on local array
	      double td_data[td_size[pin_index]];
	      //BOB  Need to review this whole function    RFNHTimeDomainRead->Read(waveform[pin_index], slot, chan, 0, td_size[pin_index], td_data, dump);
	      
	      
	      // apply hann window (if applicable)
	      if (RFNHSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
		RFNH_MATH::ApplyHannWindow(samples[pin_index], complex[pin_index], td_data, dump);
	      
	      // perform power fft on local array
	      double fd_data[fd_size[pin_index]];
	      RFNH_MATH::FFT(true, complex[pin_index], td_size[pin_index], td_data, fd_size[pin_index], fd_data, dump);
	      
	      // create new storage for fft
	      if (average == 0)
		{
		  if (RFNHFrequencyDomainRead->m_fft[port] != NULL)
		    delete [] RFNHFrequencyDomainRead->m_fft[port];
		  RFNHFrequencyDomainRead->m_fft[port] = new double[fd_size[pin_index]]();
		  for (unsigned int i = 0 ; i < fd_size[pin_index] ; i++)
		    RFNHFrequencyDomainRead->m_fft[port][i] = 0.0;
		}
	      
	      // sum fft
	      for (unsigned int i = 0 ; i < fd_size[pin_index] ; i++)
		RFNHFrequencyDomainRead->m_fft[port][i] += fd_data[i];
	    }
	}
      
      // average all pins
      for (utl_IPinMLIter i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
	{
	  // get pin info
      int	 	inst = (*i_pin).GetInstance();
	  RF_PORT 	port = (RF_PORT)(inst+1);
	  int pin_index = (*i_pin).GetPinIndex();
	  
	  // complete averaging
	  for (unsigned int i = 0 ; i < fd_size[pin_index] ; i++)
	    RFNHFrequencyDomainRead->m_fft[port][i] /= (double)max_pwr_averages;
	  
	}
    }
}
