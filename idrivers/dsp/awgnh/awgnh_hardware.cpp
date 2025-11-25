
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
#include "awgnh_hardware.h"
#include <cmath>
#include <cstring>
#include <sstream>
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;

/*************************************************************
 * AWGNH_HARDWARE constructor
 *************************************************************/
AWGNH_HARDWARE::AWGNH_HARDWARE(){

  std::string me("IN: AWGNH_HARDWARE constructor");
  logStatus("%s",me.c_str());

  FPGAMemoryMap map;
  map.addr=0;
  map.size=MAX_FPGA_SAMPLES;
  map.inUse=false;
  my_memoryMap.push_back(map);
  LastPrepareWave_Brick1=NULL;
  LastPrepareWave_Brick2=NULL;
}

/*************************************************************
 * AWGNH_HARDWARE::~AWGNH_HARDWARE Destructor
 *************************************************************/
AWGNH_HARDWARE::~AWGNH_HARDWARE()
{
}

/**********************************************************
 * AWGNH_HARDWARE::LoadWaveName-double
 *********************************************************/
NH_IO_STATUS AWGNH_HARDWARE::LoadWaveName  (unsigned int slot, unsigned int instance, const char *waveName, unsigned int numPoints,
					bool complex, double *waveData1, FloatS1D waveDataD,  bool needNormalize, FloatS DUTImpedance, double sampleRate, bool scaling)
{
  WaveformMap wf = WaveformMap();
  char buf[1000];
  sprintf(buf,"======......AWGNH_HARDWARE::LoadWaveName: %s",waveName);
  AWG_IO::DebugMessage(buf);
  unsigned chanMap[MAX_DATA_POINTERS]={IptrBrick1,QptrBrick1, IptrCorrBrick1,QptrCorrBrick1,
				    IptrBrick2,QptrBrick2,IptrCorrBrick2,QptrCorrBrick2};
  unsigned chan = chanMap[instance];

  unsigned len=strlen(waveName);
  if( (strstr(waveName,"__I")) ||(strstr(waveName,"__Q")) )
    len -=3; //Remove __I or __Q from end of waveform name

  std::string name(waveName,len); 

  std::string me("IN: AWGNH_HARDWARE::LoadWaveName");

#ifdef BOB
  logStatus("        %s double waveformName=%s",me.c_str(),name.c_str());
  logStatus("            slot=%d ch=%d Name=%s numPoints=%d, sampleRate=%f scaling=%d",slot, instance, waveName, numPoints, sampleRate, scaling);
  logStatus("            data: %08.6f %08.6f %08.6f %08.6f",waveData1[0],waveData1[1],waveData1[2],waveData1[3]);
#endif
  if(waveDataD.GetSize()<numPoints)
    return NH_STS_ERROR;
  if(my_waveformMap.size()){
    for(std::vector<WaveformMap>::iterator it=my_waveformMap.begin(); it!=my_waveformMap.end();++it){
      if(it->waveformName.compare(name) !=0){
	continue;
      }else{
	//Found old waveform definition
	//Or wavweform data may so update waveform info
	if(instance < 4){
	  it->isRunning[BRICK_1_IDX]=false;
	  it->isWaveformLoaded[BRICK_1_IDX]=false;//New data so set flag to load the waveform in prepare
	}else{
	  it->isRunning[BRICK_2_IDX]=false;	
	  it->isWaveformLoaded[BRICK_2_IDX]=false;//New data so set flag to load the waveform in prepare
	}
	//If number of points has changed, return old FPGA area
	//and get new area 
	if(numPoints !=it->numPoints){
	  NH_IO_STATUS sts;
	  logStatus("            Mem  array has been resized");
	  if(NH_STS_ERROR == UnallocateFPGAMemory(it->startAddr))//Unallocate old FPGA memory
	    return NH_STS_ERROR;
	  it->startAddr=AllocateFPGAMemory(numPoints);//Allocate new FPGA memory
	  if(it->startAddr==FPGA_ALLOC_ERROR)
	    return NH_STS_ERROR;
	}else
	  logStatus("            Adding array to existing waveform");
	
	it->chanSize[chan]=numPoints;
	it->chanDoubleData[chan] = waveDataD;
	it->numPoints=numPoints;
	it->needNormalize[chan] = needNormalize;
	it->DUTImpedance[chan]=DUTImpedance;
	it->isRFModulation = false;
	return NH_STS_OK;
      }
    }
  }

  wf.waveformName.assign(name);
  wf.startAddr=AllocateFPGAMemory(numPoints);
  if(wf.startAddr == FPGA_ALLOC_ERROR)
    return NH_STS_ERROR;
  logStatus("            Adding new waveform:start addr=%d",wf.startAddr);
  wf.numPoints=numPoints;
  wf.selectSamples=0;
  wf.slot=slot;
  wf.pin=instance;
  wf.offset =0;
  wf.loopCount=1;
  wf.sampleRate=sampleRate;
  wf.isWaveformLoaded[BRICK_1_IDX]=false;
  wf.isWaveformLoaded[BRICK_2_IDX]=false;
  wf.scaling=scaling;
  if(instance < 4)
    wf.isRunning[BRICK_1_IDX]=false;
  else
    wf.isRunning[BRICK_2_IDX]=false;

  for(int brick=0; brick<2; brick++){
    for(unsigned marker = (unsigned)AWG_IO::MARKER_1; marker <AWG_IO::MARKER_ALL; marker++){
      wf.markers[brick][marker].loaded       = false;
      wf.markers[brick][marker].enabled      = false;
      wf.markers[brick][marker].singleShot   = false;
      wf.markers[brick][marker].validMarkers = false;
      wf.markers[brick][marker].numMarkers   = 0;
      for(unsigned mIndex = 0; mIndex <MAX_AWGNH_MARKERS; mIndex++)
	wf.markers[brick][marker].markers[mIndex] = AWGNH_MAX_MARKER_VALUE;
    }
  }
  for(unsigned i=IptrBrick1; i<MAX_DATA_POINTERS; i++){
    //    wf.chanData[i] = NULL;
    wf.chanDoubleData[i] = UTL_VOID;
    wf.chanSize[i] = 0;
    wf.needNormalize[i] = false;
    wf.DUTImpedance[i] = 50;
  }

  wf.needNormalize[chan] = needNormalize;
  wf.DUTImpedance[chan] = DUTImpedance;
  wf.chanSize[chan]=numPoints;
  wf.chanDoubleData[chan] = waveDataD;
 
  my_waveformMap.push_back(wf);
  return NH_STS_OK;
}
/*********************************************
 * AWGNH_HARDWARE::LoadMarkers
 ********************************************/
void AWGNH_HARDWARE::LoadMarkers(unsigned slot, AWG_IO::MARKER_SEL whichMarker, unsigned * markers, unsigned numMarkers, bool singleShot,const  char * waveName){
  std::string name;

  if( (NULL == strstr(waveName,"__I")) &&
      (NULL == strstr(waveName,"__Q")) )
    name.assign(waveName);
  else
    name.assign(waveName,strlen(waveName)-3);

  unsigned brick = SLOT_TO_BRICK(slot);//Retuns 0 if slot not defined else 1 for brick 1 and 2 for brick 2
  if(brick==0)
    return;
  unsigned brickIndex=brick-1;
  
  for(std::vector<WaveformMap>::iterator it=my_waveformMap.begin(); it!=my_waveformMap.end();++it){
    if(it->waveformName.compare(name) !=0)
      continue;
    else{
      unsigned startIndex;
      unsigned endIndex;
      switch(whichMarker)
	{
	case AWG_IO::MARKER_1:
	  startIndex = AWG_IO::MARKER_1;
	  endIndex = AWG_IO::MARKER_2;
	  break;
	case AWG_IO::MARKER_2:
	  startIndex = AWG_IO::MARKER_2;
	  endIndex = AWG_IO::MARKER_ALL;
	  break;
	case AWG_IO::MARKER_ALL:
	  startIndex = AWG_IO::MARKER_1;
	  endIndex = AWG_IO::MARKER_ALL;
	  break;
	};
      for(unsigned mIndex = startIndex; mIndex < endIndex; mIndex++){
	it->markers[brickIndex][mIndex].loaded       = false;
	it->markers[brickIndex][mIndex].enabled      = true;
	it->markers[brickIndex][mIndex].numMarkers   = numMarkers;
	it->markers[brickIndex][mIndex].singleShot   = singleShot;
	it->markers[brickIndex][mIndex].validMarkers = true;
	for(unsigned mNumber = 0; mNumber < numMarkers; mNumber++)
	  it->markers[brickIndex][mIndex].markers[mNumber] = markers[mNumber];
	//Fill in remaining markers with max value
	for(unsigned mNumber = numMarkers ; mNumber < MAX_AWGNH_MARKERS; mNumber ++)
	  it->markers[brickIndex][mIndex].markers[mNumber] = AWGNH_MAX_MARKER_VALUE;
      }
    }
  }
}
/*********************************************
 * AWGNH_HARDWARE::ClearMarkers
 ********************************************/
void AWGNH_HARDWARE::ClearMarkers(unsigned slot, AWG_IO::MARKER_SEL whichMarker, const  char * waveName){
  std::string name;

  if( (NULL == strstr(waveName,"__I")) &&
      (NULL == strstr(waveName,"__Q")) )
    name.assign(waveName);
  else
    name.assign(waveName,strlen(waveName)-3);

  unsigned brick = SLOT_TO_BRICK(slot);//Retuns 0 if slot not defined else 1 for brick 1 and 2 for brick 2
  if(brick==0)
    return;
  unsigned brickIndex=brick-1;
  
  for(std::vector<WaveformMap>::iterator it=my_waveformMap.begin(); it!=my_waveformMap.end();++it){
    if(it->waveformName.compare(name) !=0)
      continue;
    else{
      unsigned startIndex;
      unsigned endIndex;
      switch(whichMarker)
	{
	case AWG_IO::MARKER_1:
	  startIndex = AWG_IO::MARKER_1;
	  endIndex = AWG_IO::MARKER_2;
	  break;
	case AWG_IO::MARKER_2:
	  startIndex = AWG_IO::MARKER_2;
	  endIndex = AWG_IO::MARKER_ALL;
	  break;
	case AWG_IO::MARKER_ALL:
	  startIndex = AWG_IO::MARKER_1;
	  endIndex = AWG_IO::MARKER_ALL;
	  break;
	};
      for(unsigned mIndex = startIndex; mIndex < endIndex; mIndex++){
	it->markers[brickIndex][mIndex].loaded       = false;
	it->markers[brickIndex][mIndex].enabled      = false;
	it->markers[brickIndex][mIndex].numMarkers   = 0;
	it->markers[brickIndex][mIndex].singleShot   = false;
	it->markers[brickIndex][mIndex].validMarkers = true;
	for(unsigned mNumber = 0; mNumber < MAX_AWGNH_MARKERS; mNumber++)
	  it->markers[brickIndex][mIndex].markers[mNumber] = AWGNH_MAX_MARKER_VALUE;
      }
    }
  }
}
/*********************************************
 * AWGNH_HARDWARE::PrepareMarkers
 ********************************************/
void AWGNH_HARDWARE::PrepareMarkers(unsigned slot, std::vector<WaveformMap>::iterator it){
  unsigned brick = SLOT_TO_BRICK(slot);//Retuns 0 if slot not defined else 1 for brick 1 and 2 for brick 2
  if(brick==0)
    return;
  unsigned brickIndex=brick-1;

  for(unsigned mIndex = AWG_IO::MARKER_1; mIndex < AWG_IO::MARKER_ALL; mIndex++){
    if(it->markers[brickIndex][mIndex].validMarkers ==true  &&
       it->markers[brickIndex][mIndex].loaded == false){
      AWG_IO::LoadMarker(slot,(AWG_IO::MARKER_SEL)mIndex, it->markers[brickIndex][mIndex].markers , 
			 it->markers[brickIndex][mIndex].numMarkers, it->markers[brickIndex][mIndex].singleShot);
      it->markers[brickIndex][mIndex].loaded = true;
    }
    AWG_IO::EnableMarker(slot, (AWG_IO::MARKER_SEL)mIndex,it->markers[brickIndex][mIndex].enabled); 
  }

}
/**********************************************************
 * AWGNH_HARDWARE::UnloadWaveName
 *********************************************************/
NH_IO_STATUS AWGNH_HARDWARE::UnloadWaveName (const char *waveName){
  if(my_waveformMap.size()==0)
    return NH_STS_ERROR;

  std::string name;


  if( (NULL == strstr(waveName,"__I")) &&
      (NULL == strstr(waveName,"__Q")) )
    name.assign(waveName);
  else
    name.assign(waveName,strlen(waveName)-3);

  for(std::vector<WaveformMap>::iterator it=my_waveformMap.begin(); it!=my_waveformMap.end();++it){
    if(it->waveformName.compare(name) !=0){
      continue;
    }else
      UnallocateFPGAMemory(it->startAddr);
    
    for(int i=0; i<my_waveformMap.size(); i++){
      if(my_waveformMap[i].waveformName.compare(name) ==0){
	my_waveformMap.erase(my_waveformMap.begin()+i);
	return NH_STS_OK;
      }
    }
  }
	
  return NH_STS_ERROR;
}
/*******************************************
 *  AWGNH_HARDWARE::GetWaveform
 *******************************************/
bool  AWGNH_HARDWARE::GetWaveform(char * waveName){
  std::string name;

  if( (NULL == strstr(waveName,"__I")) &&
      (NULL == strstr(waveName,"__Q")) )
    name.assign(waveName);
  else
    name.assign(waveName,strlen(waveName)-3);

  for(std::vector<WaveformMap>::iterator it=my_waveformMap.begin(); it!=my_waveformMap.end();++it){
    if(it->waveformName.compare(name) !=0)
      continue;
    else
      return true;
  }
  return false;
}

/**********************************************************
 * AWGNH_HARDWARE::Prepare
 *********************************************************/
NH_IO_STATUS AWGNH_HARDWARE::Prepare (unsigned int slot, unsigned int channel, const char *waveName,  
				    unsigned int offset, unsigned int numPoints, unsigned short loopCount, 
				    unsigned interpolationRatio, bool lowSamplingMode,   bool isRFModulation)
{
  NH_IO_STATUS sts = NH_STS_OK;
  AWG_IO::DebugMessage("======......AWGNH_HARDWARE::Prepare");

  std::string me("IN: AWGNH_HARDWARE::Prepare");
  logStatus("      %s",me.c_str());
  logStatus("            slot=%d ch=%d Name=%s offset=%d numPoints=%d, loopCount=%d ",
	    slot, channel, waveName, offset, numPoints, loopCount);

  unsigned brick = SLOT_TO_BRICK(slot);
  if(false == IS_VALID_BRICK(brick))
    return NH_STS_ERROR;


  unsigned len=strlen(waveName);
  if( (strstr(waveName,"__I")) ||(strstr(waveName,"__Q")) )
    len -=3; //Remove __I or __Q from end of waveform name

  std::string name(waveName,len); 
  for(std::vector<WaveformMap>::iterator it=my_waveformMap.begin(); it!=my_waveformMap.end();++it){
    if(it->waveformName.compare(name) !=0){
      continue;
    }else{
      if(brick == 1){
	    LastPrepareWave_Brick1=&*it;
	    it->isRunning[BRICK_1_IDX]=false;
      }
      else {
	    LastPrepareWave_Brick2=&*it;
	    it->isRunning[BRICK_2_IDX]=false;
      }
      it->offset=offset;
      it->loopCount=loopCount;
      it->selectSamples=numPoints;
      it->isRFModulation=isRFModulation;
      if(!isRFModulation){
	    if(channel <3 || (channel > 4 && channel <7)){
	      AWG_IO::SetModulation(slot,AWG_IO::IQ_DAC0,true);
	    }else
	      AWG_IO::SetModulation(slot,AWG_IO::CORR_DAC1,true);
      }
      sts =LoadWaveform(slot,channel,it,interpolationRatio,lowSamplingMode);
      if(sts != NH_STS_OK)
	    return sts;

      PrepareMarkers(slot, it);
    }
  }
  return sts;

}
/**********************************************************
 * AWGNH_HARDWARE::Start
 *********************************************************/
NH_IO_STATUS AWGNH_HARDWARE::Start (unsigned int slot, bool triggered, bool upconversion)
{
  WaveformMap * wf;
  AWG_IO::DebugMessage("======......AWGNH_HARDWARE::Start");

  unsigned brick = SLOT_TO_BRICK(slot);
  if(false == IS_VALID_BRICK(brick))
    return NH_STS_ERROR;

  BRICK_INDEX idx = brick == 1 ? BRICK_1_IDX : BRICK_2_IDX;
  std::string me("IN: AWGNH_HARDWARE::Start");
  logStatus("    %s slot=%d ch=%d triggered=%d singleStep=%d",me.c_str(),slot,triggered);

  std::string wave;

  if(brick == 1){
    if(LastPrepareWave_Brick1 == NULL){
      logStatus("ERROR: Waveform was not prepared %s",me.c_str());
      return NH_STS_ERROR;
    }else
      wf=LastPrepareWave_Brick1;
  }else{
    if(LastPrepareWave_Brick2 == NULL){
      logStatus("ERROR: Waveform was not prepared %s",me.c_str());
      return NH_STS_ERROR;
    }else
      wf=LastPrepareWave_Brick2;
  }

  logStatus("   Starting waveform=%s",wf->waveformName.c_str());

  unsigned start=wf->startAddr;
  if(start==FPGA_ALLOC_ERROR){
    logStatus("ERROR: waveform memory not allocated %s",me.c_str());
    return NH_STS_ERROR;
  }
  start+=(wf->offset * 4);

  unsigned loopCount = wf->loopCount;

  unsigned len;
  if(wf->selectSamples == 0)
    len=wf->numPoints;
  else
    len=wf->selectSamples;
  
#ifdef BOB //Needs to change 0801
  if((wf->Isize>0) && (wf->Isize<len)){
    logStatus("ERROR: I array size too small %s",me.c_str());
    return NH_STS_ERROR;
  }
  if((wf->Qsize>0) && (wf->Qsize<len)){
    logStatus("ERROR: Q array size too small %s",me.c_str());
    return NH_STS_ERROR;
  }
#endif
  if(!wf->isRFModulation){
    AWG_IO::SetGainImbalanceCorrection(slot, 1.0);
    AWG_IO::DisableQuadraturePhaseCorrection(slot);
    if(upconversion==false)
      AWG_IO::SetAwgMode(slot,AWG_IO::DAC_NORMAL,AWG_IO::IQ_DAC0);
  }
  AWG_IO::StartWaveform(slot,start,len*wf->swInterpolationRatio[brick==1?BRICK_1_IDX:BRICK_2_IDX],loopCount);

  wf->isRunning[idx]=true;

  return NH_STS_ERROR;
}
  
/**********************************************************
 * AWGNH_HARDWARE::Stop
 *********************************************************/
NH_IO_STATUS AWGNH_HARDWARE::Stop	 (unsigned int slot, unsigned int pin, bool triggered, bool holdLastVal ){
  WaveformMap * wf;

  AWG_IO::DebugMessage("======......AWGNH_HARDWARE::Stop");
  std::string me("IN: AWGNH_HARDWARE::Stop");
  logStatus("    %s",me.c_str());
  std::string wave;
  
  if(pin==1 || pin==2){
    if(LastPrepareWave_Brick1 == NULL){
      logStatus("ERROR: Waveform was not prepared %s",me.c_str());
      return NH_STS_ERROR;
    }else
      wf=LastPrepareWave_Brick1;
  }else if(pin==5 || pin==6){
    if(LastPrepareWave_Brick2 == NULL){
      logStatus("ERROR: Waveform was not prepared %s",me.c_str());
      return NH_STS_ERROR;
    }else
      wf=LastPrepareWave_Brick2;
  }else{
    logStatus("ERROR: invalid ch number=%d %s",pin,me.c_str());
    return NH_STS_ERROR;
  }
  
  wf->isRunning[BRICK_1_IDX]=false;      

  AWG_IO::StopWaveform(slot,true);

  return NH_STS_OK;
}

/*******************************************************
 * AWGNH_HARDWARE::NeedNormalize
 ********************************************************/
bool AWGNH_HARDWARE::NeedNormalize(unsigned slot, unsigned chan, const char *waveName)
{
  unsigned brick = SLOT_TO_BRICK(slot);
  if(false == IS_VALID_BRICK(brick))
    return false;

  unsigned len=strlen(waveName);
  if( (strstr(waveName,"__I")) ||(strstr(waveName,"__Q")) )
    len -=3; //Remove __I or __Q from end of waveform name
  
  std::string name(waveName,len); 
  for(std::vector<WaveformMap>::iterator it=my_waveformMap.begin(); it!=my_waveformMap.end();++it){
    if(it->waveformName.compare(name) !=0)
      continue;
    else{
      unsigned chIndex = brick==1 ? chan -1 : chan+3;
      return  it->needNormalize[chIndex];
    }
  }
  return false;

}


/**********************************************************
 * AWGNH_HARDWARE::LoadWaveform
 *
 *  FPGA Memory arranged as follows
 *
 *   etc......
 *
 *   loc 8-11   Repeat for I[2] Q[2]  waveforms
 *
 *   loc 4 -7   Repeat for I[1] Q[1]  waveforms
 *
 *   loc 3 = Q correction data (currently always 0)
 *   loc 2 = Q[0] data
 *   loc 1 = I correction data (currently always 0)
 *   loc 0 = I[0] data
 *********************************************************/
NH_IO_STATUS  AWGNH_HARDWARE::LoadWaveform(unsigned int slot, std::vector<WaveformMap>::iterator it, unsigned interpolationRatio, bool lowSamplingMode){
  enum
    {
      IData = 0,
      QData,
      ICorrData,
      QCorrData
    };

  AWG_IO::DebugMessage("======......AWGNH_HARDWARE::LoadWaveform");
  std::string me("IN: AWGNH_HARDWARE::LoadWaveform");
  logStatus("          %s  Loading waveform:%s",me.c_str(),it->waveformName.c_str());

  unsigned brick = SLOT_TO_BRICK(slot);
  if(false == IS_VALID_BRICK(brick)){
    logStatus("ERROR: invalid brick");
    return NH_STS_ERROR;
  }
  unsigned firstChan = brick==1 ? IptrBrick1 : IptrBrick2;
  unsigned lastChan = brick ==1 ? QptrCorrBrick1 : QptrCorrBrick2;

  BRICK_INDEX idx = brick == 1?BRICK_1_IDX: BRICK_2_IDX;

  if(it->isWaveformLoaded[idx] && ( (it->interpolationRatio[idx] == interpolationRatio) || (it->interpolationRatio[idx]<=16 && interpolationRatio <=16) ))
    return NH_STS_OK;

  unsigned swRatio = (interpolationRatio>16 && lowSamplingMode==false) ? interpolationRatio/16 : 1;

  FloatS1D upsampledArray[4];
  double * data_ptr[4], * data_ptr_end;
  unsigned numPoints;
  
  if(swRatio>1)
    numPoints = it->numPoints*swRatio;
  else
    numPoints = it->numPoints;
  
  if(0==numPoints)
  {
    //UTL Exception
    std::stringstream err;
    err << "IN: AWGNH_HARDWARE::LoadWaveform: NightHawk brick " << brick << ", waveform name" << it->waveformName << " numPoints ==0 " << std::endl;
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, err.str().c_str());
    return NH_STS_ERROR;
  }
  
  unsigned * unsignedData[4];

  for(unsigned i=0; i<4; i++)
  {
    unsignedData[i]= new unsigned[numPoints]();
    if(0== unsignedData[i])  
    {
        //UTL Exception
        std::stringstream err;
        err << "IN: AWGNH_HARDWARE::LoadWaveform: NightHawk brick " << brick << ", waveform name" << it->waveformName << " failure allocating memory: unsignedData["<<i<<"]" << std::endl;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, err.str().c_str());
        for(unsigned ii=0; ii<i; ii++)
            delete [] unsignedData[ii];
        return NH_STS_ERROR;
    }
  }

  //Normalize channels that need it
  for(int boardChan=1, ch=firstChan; ch <= lastChan; boardChan++,ch++){
    if(it->chanDoubleData[ch] != UTL_VOID){
        if(it->needNormalize[ch]){
	        FloatS max = MATH.Max( MATH.Abs(MATH.Max(it->chanDoubleData[ch])), MATH.Abs(MATH.Min(it->chanDoubleData[ch])));
            if(max>0.0)
	            it->chanDoubleData[ch] /= max;
            else
                max=1.0;
                
	        if(it->DUTImpedance[ch]>0)
	          max *=(AWGNH_INTERNAL_IMPEDANCE + it->DUTImpedance[ch])/ it->DUTImpedance[ch] ;
              
	        AWG_IO::SetPeakOutputVoltage(slot,boardChan, max.GetScalarValue());
        }
    }
  }


  for(unsigned i=firstChan, index=IData; i<=lastChan; i++,index++)
  {
    if( it->chanDoubleData[i] == UTL_VOID){ //chanDoubleData contains waveform data for each brick. elements 0-3 = brick 1, 4-7 = brick 2
      data_ptr[index]=NULL;
      memset(unsignedData[index], 0, numPoints*sizeof(unsigned)); 
    } else if(swRatio>1){
      upsampledArray[index] = UTL_MATH::UpSample(it->chanDoubleData[i],UnsignedS((swRatio)),UP_SAMPLE_IDEAL);
      double maxVal = MATH.Max(upsampledArray[index]);
      double minVal = MATH.Min(upsampledArray[index]);
      if(fabs(minVal)>maxVal)
	    maxVal = fabs(minVal);
      if(maxVal >0.0)
        upsampledArray[index]/=maxVal;
        
      upsampledArray[index].GetPointers(data_ptr[index], data_ptr_end);
    } else {
      it->chanDoubleData[i].GetPointers(data_ptr[index], data_ptr_end);
    }
 
  }
  
  
#ifdef BOB
  for(unsigned i=firstChan, index=IData; i<=lastChan; i++,index++){
    if(data_ptr[index]!=NULL){
      for(int i=0; i<64; i++)
	printf("i=%d wf=%f\n",i,data_ptr[index][i]);
    }
  }
#endif

  AWG_IO::ConvertWaveformToUnsigned(numPoints, data_ptr[IData], unsignedData[IData], data_ptr[QData], unsignedData[QData], it->scaling, it->isRFModulation);
  AWG_IO::ConvertWaveformToUnsigned(numPoints, data_ptr[ICorrData], unsignedData[ICorrData], data_ptr[QCorrData], unsignedData[QCorrData], it->scaling, it->isRFModulation);

  unsigned *FPGAptr=new unsigned[numPoints*4]();
  for(unsigned i=0, fpgaAdd=0; i<numPoints; i++,fpgaAdd+=4){
    FPGAptr[fpgaAdd]     = unsignedData[IData][i];
    FPGAptr[fpgaAdd+1]   = unsignedData[ICorrData][i];
    FPGAptr[fpgaAdd+2]   = unsignedData[QData][i];
    FPGAptr[fpgaAdd+3]   = unsignedData[QCorrData][i];
  }
  NH_IO_STATUS sts = AWG_IO::LoadWaveform(slot,it->startAddr,numPoints*4,FPGAptr,true);
  delete [] FPGAptr;
  for(unsigned i=0; i<4; i++)
  {
    if(unsignedData[i])
        delete [] unsignedData[i];
  }

  it->interpolationRatio[idx] = interpolationRatio;
  it->isWaveformLoaded[idx] = true;

  //Mark all other waveforms for this brick as unloaded
  for(std::vector<WaveformMap>::iterator itMyWaves=my_waveformMap.begin(); itMyWaves!=my_waveformMap.end();++itMyWaves){
    if(it->waveformName.compare(itMyWaves->waveformName) ==0)//Don't mark current waveform we just loaded
      continue;
    itMyWaves->isWaveformLoaded[idx]=false;
  }


  it->swInterpolationRatio[idx]=swRatio;

  if(0){
    FILE * fd=fopen("/tmp/LoadWaveform", "w"); 
    if(fd != NULL){
      bool fstPass=true;
      for(int i=0; i<numPoints; i++){
	fprintf(fd,"i=%04d ",i);
	for(int j=0; j<4; j++){
	  if(data_ptr[j] !=NULL)
	    fprintf(fd,"%5.3f ",data_ptr[j][i]);
	}
	fprintf(fd,"\n");
      }
      fclose(fd);
    }
  }

  return sts;
}


/**********************************************************
 * AWGNH_HARDWARE::LoadWaveform
 *
 *  FPGA Memory arranged as follows
 *
 *   etc......
 *
 *   loc 8-11   Repeat for I[2] Q[2]  waveforms
 *
 *   loc 4 -7   Repeat for I[1] Q[1]  waveforms
 *
 *   loc 3 = Q correction data (currently always 0)
 *   loc 2 = Q[0] data
 *   loc 1 = I correction data (currently always 0)
 *   loc 0 = I[0] data
 *********************************************************/
NH_IO_STATUS  AWGNH_HARDWARE::LoadWaveform(unsigned int slot, unsigned int channel, std::vector<WaveformMap>::iterator it, unsigned interpolationRatio, bool lowSamplingMode){
  enum
    {
      IData = 0,
      QData,
      ICorrData,
      QCorrData
    };

  AWG_IO::DebugMessage("======......AWGNH_HARDWARE::LoadWaveform");
  std::string me("IN: AWGNH_HARDWARE::LoadWaveform");
  logStatus("          %s  Loading waveform:%s",me.c_str(),it->waveformName.c_str());

  unsigned brick = SLOT_TO_BRICK(slot);
  if(false == IS_VALID_BRICK(brick)){
    logStatus("ERROR: invalid brick");
    return NH_STS_ERROR;
  }
  unsigned firstChan = brick==1 ? IptrBrick1 : IptrBrick2;
  unsigned lastChan = brick ==1 ? QptrCorrBrick1 : QptrCorrBrick2;

  BRICK_INDEX idx = brick == 1?BRICK_1_IDX: BRICK_2_IDX;

  if(it->isWaveformLoaded[idx] && ( (it->interpolationRatio[idx] == interpolationRatio) || (it->interpolationRatio[idx]<=16 && interpolationRatio <=16) ))
    return NH_STS_OK;

  unsigned swRatio = (interpolationRatio>16 && lowSamplingMode==false) ? interpolationRatio/16 : 1;

  FloatS1D upsampledArray[4];
  double * data_ptr[4], * data_ptr_end;
  unsigned numPoints;
  
  if(swRatio>1)
    numPoints = it->numPoints*swRatio;
  else
    numPoints = it->numPoints;
  
  if(0==numPoints)
  {
    //UTL Exception
    std::stringstream err;
    err << "IN: AWGNH_HARDWARE::LoadWaveform: NightHawk brick " << brick << ", waveform name" << it->waveformName << " numPoints ==0 " << std::endl;
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, err.str().c_str());
    return NH_STS_ERROR;
  }
  
  unsigned * unsignedData[4];

  for(unsigned i=0; i<4; i++)
  {
    unsignedData[i]= new unsigned[numPoints]();
    if(0== unsignedData[i])  
    {
        //UTL Exception
        std::stringstream err;
        err << "IN: AWGNH_HARDWARE::LoadWaveform: NightHawk brick " << brick << ", waveform name" << it->waveformName << " failure allocating memory: unsignedData["<<i<<"]" << std::endl;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, err.str().c_str());
        for(unsigned ii=0; ii<i; ii++)
            delete [] unsignedData[ii];
        return NH_STS_ERROR;
    }
  }

  //Normalize channels that need it
  for(int boardChan=1, ch=firstChan; ch <= lastChan; boardChan++,ch++){
    if(it->chanDoubleData[ch] != UTL_VOID){
        if(it->needNormalize[ch]){
	        FloatS max = MATH.Max( MATH.Abs(MATH.Max(it->chanDoubleData[ch])), MATH.Abs(MATH.Min(it->chanDoubleData[ch])));
            if(max>0.0)
	            it->chanDoubleData[ch] /= max;
            else
                max=1.0;
                
	        if(it->DUTImpedance[ch]>0)
	          max *=(AWGNH_INTERNAL_IMPEDANCE + it->DUTImpedance[ch])/ it->DUTImpedance[ch] ;
              
	        AWG_IO::SetPeakOutputVoltage(slot,boardChan, max.GetScalarValue());
        }
    }
  }


  for(unsigned i=firstChan, index=IData; i<=lastChan; i++,index++)
  {
    if((2==channel) && (index != channel-1) && (index != channel+1)){
        data_ptr[index]=NULL;
        memset(unsignedData[index], 0, numPoints*sizeof(unsigned)); 
    }    
    else if( it->chanDoubleData[i] == UTL_VOID){ //chanDoubleData contains waveform data for each brick. elements 0-3 = brick 1, 4-7 = brick 2
      data_ptr[index]=NULL;
      memset(unsignedData[index], 0, numPoints*sizeof(unsigned)); 
    } else if(swRatio>1){
      upsampledArray[index] = UTL_MATH::UpSample(it->chanDoubleData[i],UnsignedS((swRatio)),UP_SAMPLE_IDEAL);
      double maxVal = MATH.Max(upsampledArray[index]);
      double minVal = MATH.Min(upsampledArray[index]);
      if(fabs(minVal)>maxVal)
	    maxVal = fabs(minVal);
      if(maxVal >0.0)
        upsampledArray[index]/=maxVal;
        
      upsampledArray[index].GetPointers(data_ptr[index], data_ptr_end);
    } else {
      it->chanDoubleData[i].GetPointers(data_ptr[index], data_ptr_end);
    }
 
  }
  
  
  AWG_IO::ConvertWaveformToUnsigned(numPoints, data_ptr[IData], unsignedData[IData], data_ptr[QData], unsignedData[QData], it->scaling, it->isRFModulation);
  AWG_IO::ConvertWaveformToUnsigned(numPoints, data_ptr[ICorrData], unsignedData[ICorrData], data_ptr[QCorrData], unsignedData[QCorrData], it->scaling, it->isRFModulation);

  unsigned *FPGAptr=new unsigned[numPoints*4]();
  for(unsigned i=0, fpgaAdd=0; i<numPoints; i++,fpgaAdd+=4){
    FPGAptr[fpgaAdd]     = unsignedData[IData][i];
    FPGAptr[fpgaAdd+1]   = unsignedData[ICorrData][i];
    FPGAptr[fpgaAdd+2]   = unsignedData[QData][i];
    FPGAptr[fpgaAdd+3]   = unsignedData[QCorrData][i];
  }
  NH_IO_STATUS sts = AWG_IO::LoadWaveform(slot,it->startAddr,numPoints*4,FPGAptr,true);

  delete [] FPGAptr;

  for(unsigned i=0; i<4; i++)
  {
    if(unsignedData[i])
        delete [] unsignedData[i];
  }

  it->interpolationRatio[idx] = interpolationRatio;
  it->isWaveformLoaded[idx] = true;

  //Mark all other waveforms for this brick as unloaded
  for(std::vector<WaveformMap>::iterator itMyWaves=my_waveformMap.begin(); itMyWaves!=my_waveformMap.end();++itMyWaves){
    if(it->waveformName.compare(itMyWaves->waveformName) ==0)//Don't mark current waveform we just loaded
      continue;
    itMyWaves->isWaveformLoaded[idx]=false;
  }


  it->swInterpolationRatio[idx]=swRatio;

  return sts;
}

/**********************************************************
 * AWGNH_HARDWARE::AllocateFPGAMemor
 *********************************************************/
unsigned int AWGNH_HARDWARE::AllocateFPGAMemory(unsigned int numPoints){
  std::string me("IN: AWGNH_HARDWARE::AllocateFPGAMemory");
  FPGAMemoryMap map;
  unsigned int newAddr=-1;
  bool done=false;

  for(std::vector<FPGAMemoryMap>::iterator it=my_memoryMap.begin(); it!=my_memoryMap.end(); ++it){
    if(it->inUse)
      continue;
    else if(it->size == numPoints){ //See if we can use a chunk that is no longer in use
      it->inUse=true;
      // ShowFPGAMemoryMap(true);
      done=true;
      return it->addr;
    }
  }
  if(!done){ //Go to last vector which contains remaining available memory and get chunk from it
    std::vector<FPGAMemoryMap>::iterator it=my_memoryMap.end();
    it--; //Get last map ..contains remeining memory
    map.addr=newAddr=it->addr;
    map.size=numPoints;
    map.inUse=true;
    it->addr+=numPoints*2*4;//2 bytes per point + room for other vectors
    it->size-=numPoints;
    //Insert new chunk at last vector -1. This keeps chunks in vector by increasing address so they can be 
    //combined by CleanupFPGAMemory function when adjacent chunks are n o longer in use
    my_memoryMap.insert(it,map); 
    // ShowFPGAMemoryMap(true);
    return newAddr;
  }
  logStatus("ERROR: Unable to allocate AWG memory %s",me.c_str());
  return FPGA_ALLOC_ERROR;
}
/**********************************************************
 * AWGNH_HARDWARE::UnallocateFPGAMemory
 *********************************************************/
NH_IO_STATUS AWGNH_HARDWARE::UnallocateFPGAMemory(unsigned int addr){
  std::string me("IN: AWGNH_HARDWARE::UnallocateFPGAMemor");
  FPGAMemoryMap temp;
  bool done =false;
  for(std::vector<FPGAMemoryMap>::iterator it=my_memoryMap.begin(); it!=my_memoryMap.end(); ++it){
    if(it->addr ==addr){
      it->inUse=false;
      done=true;
      break;
    }
  }
  if(done){
    CleanupFPGAMemory();
    // ShowFPGAMemoryMap(false);
    return NH_STS_OK;
  }
  logStatus("ERROR: Could not find FPGA memory segment to unallocate %s",me.c_str());
  return NH_STS_ERROR;
}
/**********************************************************
 * AWGNH_HARDWARE::CleanupFPGAMemory
 *********************************************************/
void AWGNH_HARDWARE::CleanupFPGAMemory(void){
  std::vector<FPGAMemoryMap> temp;
  bool didCombine;
  
  while(1){
    didCombine=false;
    for(std::vector<FPGAMemoryMap>::iterator it=my_memoryMap.begin(); it!=my_memoryMap.end(); ++it){
      std::vector<FPGAMemoryMap>::iterator itNext=it;
      itNext++;
      if(itNext ==my_memoryMap.end()){//If we are at last vector, always save it and exit
	temp.push_back(*it);
	my_memoryMap=temp;
	break;;
      }
      
      //See if we can combine two adjacent unused chunks
      if( (it->inUse == true) || (itNext->inUse == true)){
	temp.push_back(*it);//Cannot
	continue;
      }
      
      //Combine it & itNext
      didCombine=true;
      itNext->addr=it->addr;
      itNext->size += it->size;
      temp.push_back(*itNext); //Save new vector
      it++;  //and skip over the next vector in the for loop
      if(++itNext == my_memoryMap.end()){//We were processing last two vectors
	my_memoryMap=temp;
	break;;
      }
    }
    if(didCombine)
      temp.clear();
    else
      break;
  }
}

/**********************************************************
 * AWGNH_HARDWARE::AddHardware
 *********************************************************/
void AWGNH_HARDWARE::AddHardware(short slot){
  std::string me("IN: AWGNH_HARDWARE::AddHardware");
  logStatus("    %s slot=%d",me.c_str(),slot);
  Cosmos::BitMask const &nhSlots = Core::TesterBus::InstrumentTable::getInstrumentTable().getLabeledSlots(BOARD_NAME_NIGHTHAWK); // available only after testerBusIf.initBus()
  unsigned brick((slot % 2) + 1);
  bool isFirstBrick(brick == 1);

  if (!nhSlots[slot])
    logStatus("ERROR: Invalid slot number=%d for NIGHTHAWK AWG hardware",slot);
  else {
    SetNHBrickSlot(brick,slot);
    if(isFirstBrick) SetFPGAMode(slot);
  }
  if(isFirstBrick)
    AWG_IO::Initialize(slot, UTL_NH_IUNAME_AWGNH, true);//true = pwrUp
}
