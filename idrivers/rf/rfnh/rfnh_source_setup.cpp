/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh_properties.h"
#include "rfnh_data.h"
#include "nh_synth_io.h"
#include "nh_awg_io.h"
#include <math.h>
#include <vector>

extern UTL_PROPERTY_MANAGER* RFNHDSPPM;
extern UTL_RF_SETUP_MANAGER*   RFNHSM;
extern NightHawkCalTable  * RFNHCAL[];


/*******************************************************
 * UTL_RFNH_PR_SOURCE_SETUP::SetSource
 *******************************************************/
void UTL_RFNH_PR_SOURCE_SETUP::SetSource(unsigned port, double CarrierFreq, float dsa1, float dsa2, float dsa3, RFNH_SOURCE_PATH path, bool programSrc){


  logStatus("IN: UTL_RFNH_PR_SOURCE_SETUP::SetSource port=%d carrierFreq=%f dsa1=%f dsa2=%f dsa3=%f path =%d programSrc=%d",
	    port,CarrierFreq,dsa1,dsa2,dsa3,path,programSrc);
  //Use port 1 for brick 1 and port 5 for brick 2
  unsigned cachePort= port < 5 ? 0 :4;

  unsigned brick=(port <5 ? 1 : 2);
  unsigned slot=GetNHBrickSlot(brick);//slot is 1 based

  if (slot==-1){
    logStatus("ERROR: no slot assigned for brick");
    //BOB need to create fault here
    return;
  }

  double offset = 0.0;
#ifdef OLD_CAL
  if((path == SRC_THRU_THRU) && ((dsa1+dsa2) > 60.0))
    offset=20.0e6;
#endif

  if((CarrierFreq >= 2.1e9)&&(path == SRC_THRU_THRU)&&((dsa1+dsa2) > 35.0))
    {
      offset = 20e6;
    }
  if((CarrierFreq >= 4.2e9)&&(path == SRC_THRU_THRU)&&((dsa1+dsa2) > 35.0))
    {
       offset = 20e6;
    }

  double srcFreq = CarrierFreq - offset;  

  unsigned brickPort=port<5 ? port : port-4;
  if(programSrc){
    
    if( !RFNHFrequencyTone1->IsRedundant( cachePort, srcFreq) || SYN_IO::PhaseNoiseModeUpdateNeeded(brick-1)){
      SYN_FREQ::SetSrcFrequency(slot,srcFreq,  SYN_FREQ::M_4DBM, true);
      unsigned calRev = RFNHCAL[brick-1]->GetCalFileVersion();

      if(calRev <=3)
      {
          SRC_IO::SetSrcFilterMux(slot,srcFreq);
      }
      else
      {
            //Rev 4 cal stored the filter points so we don't want the driver trying to 
            // figure out which to use. Just convert into the correct mux setting and
            // write to the register.
          SRC_IO::NH_SOURCE_FILTER_MUX srcFilter;
          switch(RFNHCAL[brick-1]->Source.FrequencyToPath(srcFreq))
          {
            case 0:
            case 1:
                srcFilter = SRC_IO::SRC_FREQ_GT_2500MHZ;    //0xB8B8
                break;
                
            case 2:
                srcFilter = SRC_IO::SRC_FREQ_920_2500MHZ;   //0xFCAC
                break;
                
            case 3:
                srcFilter = SRC_IO::SRC_FREQ_440_920MHZ;    //0xECEC
                break;
                
            case 4:
                srcFilter = SRC_IO::SRC_FREQ_108_440MHZ;    //0xA8EC
                break;
                
            case 5:
                srcFilter = SRC_IO::SRC_FREQ_LT_108MHZ;    //0xB8AC
                break;
                
            default:
                srcFilter = SRC_IO::SRC_FREQ_GT_2500MHZ;
                break;
          }
          SRC_IO::SetSrcFilterMux(slot,srcFilter);
      }
      SET_CACHE_4(RFNHFrequencyTone1, cachePort, srcFreq);
    }
  }
  RFNH_SOURCE_PATH oldPath=RFNHSourcePath->GetCache( cachePort);
  if(path >= RFNHSourcePath->GetCache( cachePort)){ //Program DSA's first if increasing gain
    
    double totalAttenBefore = RFNHSrcDsa1->GetCache( cachePort) +RFNHSrcDsa2->GetCache( cachePort) + RFNHRecvSrcDsa->GetCache(cachePort);
    double totalAttenNow=dsa1 + dsa2 + dsa3 ;
    
    double dsa1step = RFNHSrcDsa1->GetCache(cachePort)-dsa1;
    double dsa2step = RFNHSrcDsa2->GetCache(cachePort)-dsa2;
    double dsa3step = RFNHRecvSrcDsa->GetCache(cachePort)-dsa3;
    
    std::vector<double> step;
    std::vector<double> steps;
    steps.push_back(dsa1step);
    steps.push_back(dsa2step);
    steps.push_back(dsa3step);
    step = steps;
    std::sort(steps.begin(), steps.end());
    
    std::vector<double>::iterator vit;
    
    for(int i = 0 ;i<steps.size();i++){
      vit = std::find(step.begin(), step.end(), steps[i]); 
	
      unsigned dsanum = unsigned(vit-step.begin())+1;
      step[dsanum-1] = 999.99;
      switch(dsanum)
	{
	case(1):
	  if(programSrc){
	    SRC_IO::SetSrcDsa1(slot, dsa1);
	  }
	  break;
	case(2):
	  if(programSrc){
	    SRC_IO::SetSrcDsa2(slot, dsa2);
	  }
	  break;          
	case(3):
	  SRC_IO::SetSrcOutputDsa (slot, brickPort, dsa3); 
	  break;            
	default:
	  SRC_IO::SetSrcOutputDsa (slot, brickPort, dsa3);   
	  if(programSrc){
	    SRC_IO::SetSrcDsa1(slot, dsa1);
	    SRC_IO::SetSrcDsa2(slot, dsa2);
	  }
	  break;
	}
    }
    if(programSrc)
      SRC_IO::SetSrcPath(slot,path);
  }//If Gain increasing
  else{
    if(programSrc){
      SRC_IO::SetSrcPath(slot,path);
      SRC_IO::SetSrcDsa1(slot, dsa1);
      SRC_IO::SetSrcDsa2(slot, dsa2);
    }
    SRC_IO::SetSrcOutputDsa (slot, brickPort, dsa3);   
  }

  SET_CACHE_4(RFNHSourcePath, cachePort, path);
  //Setup Receiver side
  RECV_IO::SetRecvPath(slot, RECV_GAIN_GAIN, DISC_ISOL , FE_SOURCE, IF_ISOL,brickPort);
  RECV_IO::SetRecvDsa(slot, RX_DSA, brickPort, 31.0);
  RECV_IO::SetRecvDsa(slot, IF_DSA, brickPort, 31.0);

  int statusCode = 0;
  bool bypass = RFNHSrcFilterFrequency->GetCache(cachePort) > 50e6 ?true:false;
  if(!programSrc){
    SRC_IO::GetAwgDcNullValue(slot, CarrierFreq, bypass, statusCode);//BOB Not needed but get them so they get logged
    if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
      //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Source Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__); 
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Source Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(CarrierFreq), __FILE__, __LINE__);  
    }  
    statusCode = 0;   
    SRC_IO::GetModCalfactors(slot, CarrierFreq, statusCode); // Why are we not looking at the ModCalfactor ModCals ?? KL
    if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
      //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Source Frequency is outside Modulation calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);  
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Source Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(CarrierFreq), __FILE__, __LINE__);        
    }     
  } else {
   
    statusCode = 0;
    DcNull AwgOffset = SRC_IO::GetAwgDcNullValue(slot, CarrierFreq, bypass, statusCode);
    if( (AwgOffset.inull == NH_BAD_CAL_FACTOR_D) || (AwgOffset.qnull == NH_BAD_CAL_FACTOR_D)){
      UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "ERROR: Bad Source Awg DCNull Calfactor", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
      //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Source Frequency is outside calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__); 
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Source Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(CarrierFreq), __FILE__, __LINE__);   
    }       
    statusCode = 0;
    ModCalfactor ModCals = SRC_IO::GetModCalfactors(slot, CarrierFreq, statusCode);       
    if(ModCals.gainImbalance ==NH_BAD_CAL_FACTOR_D){
      UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "ERROR: Bad Source Modulation Calfactor", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }  
    if(statusCode == NH_INVALID_CAL_FACTOR_FREQ){
      //UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Source Frequency is outside Modulation calibrated bands", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Source Frequency is outside calibrated bands", UTL_VOID, NO_SITES, "Frequency:", FloatS(CarrierFreq), __FILE__, __LINE__);    
    }
    
    //If the filter is bypass we need to use ModCals.gainImbalanceBypass and ModCals.quadPhaseErrorBypass
    
    double gainImbalance = ModCals.gainImbalance; 
    double quadPhaseError = ModCals.quadPhaseError;
    
    
    double iqSkew = 0.0;
     // the filter freq is passed into the waveform.. based on that we  need to see if we are filter bypass and apply the correct factors
     
    if( RFNHSrcFilterFrequency->GetCache(cachePort) > 50e6 ) // SPR 147678
    {
      gainImbalance  = ModCals.gainImbalanceBypass;
      quadPhaseError = ModCals.quadPhaseErrorBypass;
      iqSkew = RFNHCAL[brick-1]->Mod.GetAvgIqSkew(true);
      SRC_IO::SetSrcBBFilter(slot,RF_Q_FILTER_BYPASS);
      SRC_IO::SetSrcBBFilter(slot,RF_I_FILTER_BYPASS);
      
    } // if setFilter is called later we may need to change these values
    else
    {
      iqSkew = RFNHCAL[brick-1]->Mod.GetAvgIqSkew(false);
      SRC_IO::SetSrcBBFilter(slot,RF_Q_FILTER_50MHZ_LP);
      SRC_IO::SetSrcBBFilter(slot,RF_I_FILTER_50MHZ_LP);
      
    }

    //  Modify quadPhaseError if the offset is used
    // Get equestion from James
    if(CarrierFreq != srcFreq)
      quadPhaseError = MATH.Deg(M_PI*-2*offset*iqSkew)+quadPhaseError; // SPR 147674
       
    //Setup IQ DAC
    double IQPeakV=0.5;
    double IQDCOut=0.707;
    bool modulation;

    //Setup IQ Correction dac
    IQPeakV=0.0;
    IQDCOut=0.0;
    modulation=RFNHSM->IsModulated(RF_TONE_2);
    RFNHDSPPM->WriteProperty(UTL_DSP_PR_RF_SETUP,UTL_DSP_RF_SETUP_STRUCT(UTL_DSP_RF_SETUP_AWG_CORR_TASK ,brick,offset, 
									 IQPeakV,IQPeakV, AwgOffset.inull,AwgOffset.qnull,IQDCOut,
									  IQDCOut,gainImbalance, quadPhaseError,modulation));    

    IQPeakV=0.5;
    IQDCOut=0.707;;    
        
    modulation=RFNHSM->IsModulated(RF_TONE_1);
    RFNHDSPPM->WriteProperty(UTL_DSP_PR_RF_SETUP,UTL_DSP_RF_SETUP_STRUCT(UTL_DSP_RF_SETUP_AWG_IQ_TASK,brick,offset, 
									 IQPeakV,IQPeakV ,AwgOffset.inull,AwgOffset.qnull,IQDCOut,
									  IQDCOut,gainImbalance, quadPhaseError,modulation));



    AWG_IO::SetPath(slot,AWG_IO::SRC_MOD_OUTPUT);




    //BOB Need to implement    AWG_IO::SetUpConverter(slot ,offset, POS_USB);
  }
}



