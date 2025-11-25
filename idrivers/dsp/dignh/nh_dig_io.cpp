/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "nh_dig_io.h"
#include <math.h>
#include <UnisonDriverDiag.h>
#include <pthread.h>
#include <time.h>

unsigned    DIG_IO::regCache[MAX_DIG_REGISTERS];
//unsigned    DIG_DAC::IFOffsetFactors[4]={0x89ff, 0x89ff, 0x87ff, 0x89ff};
bool        DIG_IO::dumpWaveform=false;
bool        DIG_IO::debugLog=false;
bool        DIG_IO::enableDelay=false;
unsigned *  DIG_IO::WaveBuf[2]={NULL,NULL};
unsigned    DIG_IO::WaveBufSize[2]={0,0};
unsigned    DIG_DAC::IfDcOffsetCalfactors[MAX_DIGNH_BRICKS][MAX_DIGNH_CHANNELS_PER_BRICK]= 
  {{0x89ff, 0x89ff, 0x87ff, 0x89ff},
   {0x89ff, 0x89ff, 0x87ff, 0x89ff}};
bool        DIG_DAC::CalFactorsLoaded[MAX_DIGNH_BRICKS];
bool        DIG_IO::waveformComplete = true;
FloatS      cache_SamplingRate = 77.75879e6;   //Default power up value set by hardware

DigBBCalfactors DIG_IO::BBCalFactors[MAX_DIGNH_BRICKS][MAX_DIGNH_CHANNELS_PER_BRICK][DIG_IO::BB_MAX_GAIN][DIG_IO::BB_MAX_Z];


extern bool IOLogOn;

/*********************************************************
 ******************************************************
 ******************************************************
 *
 * DIG_IO class
 *
 ******************************************************
 ******************************************************
*********************************************************/

/***********************************************
 * Misc functions
 *************************************************/
void DIG_IO::setDumpWaveform(bool onOff){
  dumpWaveform=onOff;
}
bool DIG_IO::DumpWaveformIsOn(void){
  return dumpWaveform;
}
void DIG_IO::EnableLog(bool enable){
  debugLog=enable;
}
/************************************************
 *   DIG_DAC::StoreIfDcNullCalFactors
 ***********************************************/
NH_IO_STATUS DIG_DAC::StoreIfDcNullCalFactors(unsigned brick, unsigned * factors, unsigned NumElements){

  if(NumElements != 4)
    return NH_STS_ERROR;
  if(brick !=1 && brick !=2)
    return NH_STS_ERROR;
  
  for(int i=0; i<4; i++)
    IfDcOffsetCalfactors[brick-1][i] = factors[i];
  
  CalFactorsLoaded[brick-1]=true;
  
#ifdef SHOW_CALFACTORS
    printf("DIGNH CALFACTORS:IFDcNull factors brick=%d\n",brick);
    printf("Chan 1     Chan 2     Chan 3     Chan 4     \n");
    for(int i=0; i<4; i++)
      printf("0x%08x ",factors[i]);
    printf("\n\n");
#endif

  return NH_STS_OK;
}
/****************************************************
 * DIG_IO::LoadDefaultBBCalFactors
 *****************************************************/
void DIG_IO::LoadDefaultBBCalFactors(void){

  int bricks[MAX_DIGNH_BRICKS];
  bricks[0]=GetNHBrickSlot(1);
  bricks[1]=GetNHBrickSlot(2);

  double off_gain, off_off, gain;
  std::string Gain, Imped;

  for(int brick = 0; brick<MAX_DIGNH_BRICKS; brick++){
    if(bricks[brick] == -1)
      continue;
    for( unsigned chan=0; chan<4; chan++){
      for(unsigned gain =BB_GAIN_16; gain <BB_MAX_GAIN; gain ++){
	for(unsigned z = BB_50_OHMS; z < BB_MAX_Z; z++){
	  BBCalFactors[brick][chan][gain][z].oDacGain       = 0; //BOB Not used. Not sure what default will be
	  BBCalFactors[brick][chan][gain][z].oDacIntercept       = 0; //BOB Not used. Not sure what default will be 
	  BBCalFactors[brick][chan][gain][z].oDacGainCodePerVolt = 1/32768;
	  BBCalFactors[brick][chan][gain][z].oDacNullCode        = 32768;
	  BBCalFactors[brick][chan][gain][z].pathGain            = gain == BB_GAIN_16 ? 16 : gain == BB_GAIN_4 ? 4 : 1.55;
	  BBCalFactors[brick][chan][gain][z].pathOffset          = 0;
#ifdef SHOW_CALFACTORS
	  printf("DIG Default calfactors for: Brick=%d chan=%d Gain=%d Impedance=%d\n",brick+1,gain,z);
	  printf("      oDacGainCodePerVolt=%f oDacNullCode=%f pathGain=%f pathOffset=%f\n",
		 BBCalFactors[brick-1][chan][gain][z].oDacGain,
		 BBCalFactors[brick-1][chan][gain][z].oDacNullCode,
		 BBCalFactors[brick-1][chan][gain][z].pathGain  ,
		 BBCalFactors[brick-1][chan][gain][z].pathOffset);
#endif
	}
      }
    }
  }
}
/************************************************
 * DIG_IO::StoreBBCalFactors
 ************************************************/
NH_IO_STATUS DIG_IO::StoreBBCalFactors(unsigned brick, unsigned z, unsigned gain, unsigned chan, double * BBCalStruct){

  BBCalFactors[brick-1][chan][gain][z].oDacGain            = BBCalStruct[0];
  BBCalFactors[brick-1][chan][gain][z].oDacIntercept       = BBCalStruct[1];
  BBCalFactors[brick-1][chan][gain][z].oDacGainCodePerVolt = BBCalStruct[2];
  BBCalFactors[brick-1][chan][gain][z].oDacNullCode        = BBCalStruct[3];
  BBCalFactors[brick-1][chan][gain][z].pathGain            = BBCalStruct[4];
  BBCalFactors[brick-1][chan][gain][z].pathOffset          = BBCalStruct[5];
#ifdef SHOW_CALFACTORS
  printf("DIG Cal factors: brick=%d chan=%d z=%d gain=%d\n",brick, chan, z, gain);
  printf("         oDacGain=%f oDacIntercept=%f oDacGainCodePerVolt=%f oDacNullCode=%f pathGain=%f pathOffset=%f\n",
	 BBCalStruct[0],BBCalStruct[1],BBCalStruct[2],BBCalStruct[3],BBCalStruct[4],BBCalStruct[5]);
#endif
  return NH_STS_OK;
}
/************************************************
 * DIG_IO::GetBBGainCalFactor
 *************************************************/
double DIG_IO::GetBBGainCalFactor(unsigned slot, unsigned chan, double z, double range){
  unsigned brick=SLOT_TO_BRICK(slot);
  BB_INPUT_Z zIndex;
  BB_INPUT_GAIN gainIndex;

  if (brick == 0)
    return 1;
  brick--;

  if(z == 50.0)
    zIndex = BB_50_OHMS;
  else
    zIndex=BB_HIZ;

  if(GetResolvedBBRange(range) == MAX_GAIN_16_VOLTAGE)
    gainIndex=BB_GAIN_16;
  else if (GetResolvedBBRange(range) == MAX_GAIN_4_VOLTAGE)
    gainIndex = BB_GAIN_4;
  else
    gainIndex=BB_GAIN_1_55;

  return (BBCalFactors[brick][chan-1][gainIndex][zIndex].pathGain);
}

/********************************************************
 * _IO::DiagWrite
 *******************************************************/
void DIG_IO::DiagWrite(unsigned slot, unsigned reg, unsigned value){
   WriteDigCpld(slot,(DIG_CPLD_REGISTER) reg,value);
}
unsigned DIG_IO::DiagRead(unsigned slot, unsigned reg){
   if(reg>=MAX_DIG_REGISTERS)
     return 0xffffffff;;
  return ReadDigCpld(slot, (DIG_CPLD_REGISTER) reg,reg);
}
/************************************************
 * DIG_IO::WriteDigCpld
 *
 *   Called by all functions in this file to write to the DIG CPLD registers
 ************************************************/
void DIG_IO::WriteDigCpld(unsigned slot, DIG_CPLD_REGISTER reg, unsigned value,bool log){
  if (IOLogOn)
    logStatus("    IO::WriteDigCpld  reg=0x%04x data=0x%04x",reg,value);
  regCache[reg]=value;
  WriteFPGARegister(slot,FPGA_DIG_DIN,(unsigned)(((reg&0x1f)<<16)+(value & 0xffff)),enableDelay);
}
/************************************************
 * DIG_IO::ReadDigCpld
 *
 *   Called by all functions in this file to read from the DIG CPLD registers
 ************************************************/
unsigned DIG_IO::ReadDigCpld(unsigned slot, DIG_CPLD_REGISTER reg,unsigned simData,bool log){
  unsigned value;

  WriteFPGARegister(slot,FPGA_DIG_DIN,(unsigned)((reg|0x20)<<16));
  //We need to add some time here. If we do write immediately followed
  //by read, we get intermittent data. Doing virtually anything between the 
  //two operations will resolve the problem.
  //So...do following to wait 100ns. Probably takes longer than that to
  // make calls to clock_gettime

  //#ifdef BOB //Temp remove for "Push Back" change to FPGA
  struct timespec start,end;
  clock_gettime(CLOCK_MONOTONIC, &start);
  do{
    clock_gettime(CLOCK_MONOTONIC, &end);
  }while((end.tv_nsec-start.tv_nsec)<100);
  //#endif
  value=ReadFPGARegister(slot,FPGA_DIG_DOUT,regCache[reg]);

  if (IOLogOn)
    logStatus("    IO::ReadDigCpld  reg=0x%04x data=0x%04x",reg,value);
  return value;
}

/****************************************************
 * DIG_IO::GetOverRangeFlag
 ****************************************************/
bool DIG_IO::GetOverRangeFlag(unsigned slot, unsigned chan){

  unsigned status=ReadFPGARegister(slot, FPGA_STATUS,0);
  switch(chan)
    {
    case 1:
      return (status & DIG_OVER_RANGE_CH1 ? true:false);
      break;
    case 2:
      return (status & DIG_OVER_RANGE_CH2 ? true:false);
      break;
    case 3:
      return (status & DIG_OVER_RANGE_CH3 ? true:false);
      break;
    case 4:
      return (status & DIG_OVER_RANGE_CH4 ? true:false);
      break;
    default:
      return false;
      break;
    }
}

void DIG_IO::SetTriggerDelayRegister(unsigned slot, unsigned channel, int delay)
{
    unsigned uDelay;
    unsigned negReg, posReg;
    unsigned chanMask = 0xff << (8*(channel-1));
    
    posReg = ReadFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_POS, 0);
    negReg = ReadFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_NEG, 0);
    
    //clear channel of interest
    posReg &= ~chanMask; 
    negReg &= ~chanMask; 
    
    if(delay>=0)
    {
        uDelay = (unsigned)((delay) & 0xff);

        uDelay <<= 8*(channel-1);
        posReg |= uDelay; 
        
        WriteFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_NEG, negReg);
        WriteFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_POS, posReg);
    }
    else
    {
        uDelay = (unsigned)((-1*delay) & 0xff);

        uDelay <<= 8*(channel-1);
        negReg |= uDelay; 

        WriteFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_POS, posReg);
        WriteFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_NEG, negReg);
    }
}

int DIG_IO::GetTriggerDelayRegister(unsigned slot, unsigned channel)
{
    int delay = 0;
    unsigned negReg, posReg;
    unsigned chanMask = 0xff << (8*(channel-1));
    
    posReg = ReadFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_POS, 0);
    negReg = ReadFPGARegister(slot, FPGA_ADC_TRIG_OFFSET_NEG, 0);

    //clear all but the channel of interest
    posReg &= chanMask;
    posReg >>= (8*(channel-1)) & 0xff;
     
    negReg &= chanMask; 
    negReg >>= (8*(channel-1)) & 0xff;

    if(posReg > 0)
    {
        delay = (int) posReg;
    }
    else
    {
        delay = -1 *((int)negReg);
    }
  
    return delay;
}

/************************************************
 * DIG_IO::WriteDigDDS
 *   ddsReg is 13 bits
 *      write hi-order 5 bits
 *         write csr
 *      then low-order 8 bits
 *         write csr
 *      then write data
 *         write csr
 *
 *   csr: bit 2 is WE
 *        bit [1:0] is
 *          0 = Write 1 byte
 *          1 = Read 1 Byte
 *          2 = Write final byte
 *          3 = Read Final Byte
 ****************************************************/
void DIG_IO::WriteDigDDS(unsigned slot, unsigned ddsReg, unsigned value){

  if(IOLogOn)
    logStatus("    IO::WriteDigDDS reg=0x%03x value=0x%02x",ddsReg,value);

  WriteDigCpld(slot,ADC_9912_DAT,((ddsReg & 0x1f00)>>8));
  WriteDigCpld(slot,ADC_9912_CSR, 0x4);

  WriteDigCpld(slot,ADC_9912_DAT,((ddsReg & 0xff)));
  WriteDigCpld(slot,ADC_9912_CSR, 0x4);

  WriteDigCpld(slot,ADC_9912_DAT,(value & 0xff));
  WriteDigCpld(slot,ADC_9912_CSR, 0x6);
}
/**************************************************************
 * DIG_IO::WriteDIGDevice
 *
 *   Called by all functions in this file to write to 
 *     a register inside one of the DIG devices (DAC, ADC, etc..)
 *    
 *       csrReg is CSR register associated with the device
 *       dataReg is DATA register associated with the device
 *       data is 3 bytes written to the device
 *          
 *        d d d d d d d d d d d d d d d d d d d d d d d d
 *        2 2 2 2 1 1 1 1 1 1 1 1 1 1 0 0 0 0 0 0 0 0 0 0
 *        3 2 1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0
 *        |   | |       |               | |       |     |
 *  ADC   |cmd| |<----13-bit address--->| |<---value--->| cmd =R/W #bytes
 *        |   | |       |                         |     | see datasheet
 *              |       |                         |     |
 *              |       |                         |     |
 *  DAC   |-cmd>|<addr> |<0 0 0 0 0 0 0 0 0 0 0 0 |span |
 *        |     |    or |                         |     |
 *        |     |       |                         |     |
 *        <-cmd>|<-addr>|<--------16-bit dac value------>
 *              0 = -2.048V   
 *         0xffff = +2.048V
 *        
 *   csr data for 1st two bytes is the same. 
 *   csr data for last byte needs to define Final Write
 ***************************************************************/
void DIG_IO::WriteDIGDevice(unsigned slot, DIG_CPLD_REGISTER csrReg, 
			      unsigned csrData,unsigned csrLastByte,
			      DIG_CPLD_REGISTER dataReg, unsigned int data){

  bool log=true;
  if(IOLogOn)
    logStatus("    IO::WriteDIGDevice csrReg=0x%02x dataReg=0x%02x data = 0x%06x",csrReg, dataReg, data);

  WriteDigCpld(slot, dataReg,(data & 0xff0000)>>16,log);
  WriteDigCpld(slot, csrReg, csrData,log);

  WriteDigCpld(slot, dataReg,(data & 0xff00)>>8,log);
  WriteDigCpld(slot, csrReg, csrData,log);

  WriteDigCpld(slot, dataReg,(data & 0xff),log);
  WriteDigCpld(slot, csrReg, csrLastByte,log);
}
/***********************************************
 * IsPowerOfTwo (from James)
 ***********************************************/
bool IsPowerOfTwo(const unsigned& value)
{
    unsigned valuLoc = value;
    unsigned bits = sizeof(valuLoc)*8;

    unsigned num = 0;
    for(int i = 0;i<bits;i++)
    {
        num+=(valuLoc&1);
        if(num>1)
            return(false);
        valuLoc>>=1;
    }
    return(true);

}

/****************************************************
 * DIG_IO::GetDigSampleClockFreq
 **********************************************************/
NH_IO_STATUS DIG_IO::GetDigSampleClockFreq(unsigned slot, double sampleRate, unsigned& deciRatio, double& sampleClockFreq){

  unsigned maxDecimation = 256; //We have 8 stages of FPGA decimation
  double minUserFs = MIN_NH_DIG_CLOCK_FREQ/(double)maxDecimation; //Minimum Sample Rate  the user is allowed to program

  if( (sampleRate>MAX_NH_DIG_CLOCK_FREQ) || (sampleRate < minUserFs) )
    return NH_STS_ERROR;

  if(deciRatio>1){//User specifies decimation ration and Sample Clock Rate
    if(sampleRate < MIN_NH_DIG_CLOCK_FREQ)
      return NH_STS_ERROR;
    else {
      sampleClockFreq = sampleRate;//if deciRatio >1, then sampleRate contains ConverterRate
      return NH_STS_OK;
    }
  }


  double minDigFs = MIN_NH_DIG_CLOCK_FREQ_WO_DECIMATION;   //ADC clock will run above 62.5MHz (up to 125MHz) octave when possible. At or below 62.5Mhz  we decimate
   
  if(sampleRate>MIN_NH_DIG_CLOCK_FREQ_WO_DECIMATION ){
    sampleClockFreq=sampleRate;
    return NH_STS_OK;
  }else if (sampleRate == MIN_NH_DIG_CLOCK_FREQ_WO_DECIMATION ){ //Special case of 62.5 Mhz force decimation ratio of 2
    deciRatio=2;
    sampleClockFreq = sampleRate*2;
    return NH_STS_OK;
  }

  //Calculate decimation ratio and sample clock freq
  double deciRatioFrac=0;
  double deciStagesFrac =0;
  double deciStages=0;
  double Ratio=1;
  
  deciRatioFrac = minDigFs/sampleRate;
  deciStagesFrac = log2(deciRatioFrac);
  deciStages = ceil(deciStagesFrac);
  Ratio = pow(2, deciStages);
  unsigned URatio=(unsigned)Ratio;
  sampleClockFreq = sampleRate*URatio;
  deciRatio=URatio;

  return NH_STS_OK;

}
/**************************************************************
 * DIG_IO::SetDDC_NCOFreq
 **********************************************************/
NH_IO_STATUS DIG_IO::SetDigDDC_NCOFreq(unsigned slot, double NCOFreq, double sampleClockFreq){
  if(isLogOn())
    logStatus("IN: DIG_IO::SetDigDDC_NCOFreq freq=%9.3fMhz",NCOFreq/1000000);
  if(debugLog)
    printf("    DIG_IO::SetDigDDC_NCOFreq slot=%d freq=%9.3fMhz\n",slot,NCOFreq/1000000);

  uint64_t ncoTuningWord;
  double absNcoFreq = fabs(NCOFreq);
  double remainder = fmod(absNcoFreq, sampleClockFreq);//sampleRate);
  double ncoWordFloat = round(pow(2, 48) * (remainder/sampleClockFreq));//sampleRate));
  ncoTuningWord = static_cast< uint64_t >(ncoWordFloat);
  //If frequency is negative, flip tuning word around so spectrum will be inverted
  // if(NCOFreq<0.0) ncoTuningWord =static_cast< uint64_t >( pow(2, 48)) - ncoTuningWord;
  if(NCOFreq>0.0) {
    ncoTuningWord =static_cast< uint64_t >( pow(2, 48)) - ncoTuningWord;

#ifdef SHOW_CALFACTORS
      printf("      Downconverter LO Freq = %f\n", NCOFreq);
      printf("      Downconverter Remainder Value = %f\n", remainder);
      printf("      Downconverter WordFloat = %f\n", ncoWordFloat);
      printf("      Downconverter Tuning Word = %llu\n", ncoTuningWord);
#endif
  }


  WriteFPGARegister(slot,FPGA_ADC_DDS_DIN_LO , ncoTuningWord&0xFFFFFFFF);
  WriteFPGARegister(slot,FPGA_ADC_DDS_DIN_HI , (ncoTuningWord>>32)&0xFFFF);

  return NH_STS_OK;
 }
/******************************************************
 * DIG_IO::SetDigDecimationStages
 ********************************************************/
NH_IO_STATUS  DIG_IO::SetDigDecimationStages(unsigned slot, unsigned deciRatio){

//  unsigned decimationStages = (unsigned)(log10(deciRatio)/log10(2.0));
  unsigned decimationStages = (unsigned)(log2(deciRatio));

  if(isLogOn())
    logStatus("IN: DIG_IO::SetDigDecimationStages deciRatio=%d  deciStages=%d",deciRatio,decimationStages);

  if(debugLog)
    printf("    DIG_IO::SetDigDecimationStages slot=%d deciRatio=%d deciStages=%d\n",slot,deciRatio, decimationStages);


  if(!IsPowerOfTwo(deciRatio))
    return NH_STS_ERROR;

  if(decimationStages>8)
    return NH_STS_ERROR;

  WriteFPGARegister(slot, FPGA_ADC_RATE_SEL, decimationStages);
  return NH_STS_OK;

}
 /*********************************************************
 *  DIG_IO::StartWaveform 
 *    Fmt#4:  Down conversion with DecimationRatio and NCOFreq specified
 ***********************************************************/
void DIG_IO::StartWaveform(unsigned slot, unsigned startAddr, unsigned nPts, unsigned averages,unsigned deciRatio, double sampleRate, double NCOFreq ){
  bool complexCapture = false;
  
  if(isLogOn())
    logStatus("IN DIG_IO::StartWaveform (Fmt#4) startAddr=0x%08x nPts=%d averages=%d deciRatio=%d sampleRate=%9.3fMhz NCOFreq=%9.3fMhz",
	      startAddr, nPts, averages,deciRatio, sampleRate/1000000, NCOFreq/1000000 );
  if(debugLog){
    printf("    DIG_IO::StartWaveform (Fmt#4) startAddr=0x%08x nPts=%d averages=%d deciRatio=%d sampleRate=%9.3fMhz NCOFreq=%9.3fMhz\n",
	      startAddr, nPts, averages,deciRatio, sampleRate/1000000, NCOFreq/1000000 );
  }
  if(NCOFreq != 0.0)    {
      nPts*=2;        //If NCOfreq is set to something, we are complex and must retrieve 2x num points 
      complexCapture = true;
    }

  SetSampleRate(slot, sampleRate);
  WriteFPGARegister(slot, FPGA_ADC_MODE_SEL, complexCapture == false ? 0 : 1);



  ////////////////////////////////////////////
  //Compute and set the NCO freq
  ////////////////////////////////////////////
  uint64_t ncoTuningWord;
  double absNcoFreq = fabs(NCOFreq);
  double remainder = fmod(absNcoFreq, sampleRate);
  double ncoWordFloat = round(pow(2, 48) * (remainder/sampleRate));
  ncoTuningWord = static_cast< uint64_t >(ncoWordFloat);
  //If frequency is negative, flip tuning word around so spectrum will be inverted
  // if(NCOFreq<0.0) ncoTuningWord =static_cast< uint64_t >( pow(2, 48)) - ncoTuningWord;
  if(NCOFreq>0.0) {
    ncoTuningWord =static_cast< uint64_t >( pow(2, 48)) - ncoTuningWord;

    if(debugLog){
      printf("      nPts=%d\n",nPts);
      printf("      Downconverter LO Freq = %f\n", NCOFreq);
      printf("      Downconverter Remainder Value = %f\n", remainder);
      printf("      Downconverter WordFloat = %f\n", ncoWordFloat);
      printf("      Downconverter Tuning Word = %lu\n", ncoTuningWord);
    }
  }


  WriteFPGARegister(slot,FPGA_ADC_DDS_DIN_LO , ncoTuningWord&0xFFFFFFFF);
  WriteFPGARegister(slot,FPGA_ADC_DDS_DIN_HI , (ncoTuningWord>>32)&0xFFFF);

  //////////////////////////////////////////////
  //Set the decimation stages
  ////////////////////////////////////////////
  //unsigned decimationStages = (unsigned)(log10(deciRatio)/log10(2.0));
  unsigned decimationStages = (unsigned)(log2(deciRatio));
  if(debugLog)
    printf("     deciRatio=%d decimationStages=%d\n",deciRatio,decimationStages);

  if(!IsPowerOfTwo(deciRatio)){
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Decimation ratio not power of 2", UTL_VOID, NO_SITES, "ratio", IntS(deciRatio), __FILE__, __LINE__);
    return;
  }
  if(decimationStages>8){
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Decimation Stages > 8", UTL_VOID, NO_SITES, "ratio", IntS(deciRatio), __FILE__, __LINE__);
    return;
  }

  WriteFPGARegister(slot, FPGA_ADC_RATE_SEL, decimationStages);

  FPGA_DMA_CTL mode;
  if(averages<2){
    averages=1;
    if(complexCapture)
      mode=DIG_DMA_IQ_DEMODULATION;
    else
      mode=DIG_SAMPLE_TRANSPARENT;
  }else{
    if(complexCapture)
      mode=DIG_DMA_IQ_DEMODE_AND_ACCUM;
    else
      mode=DIG_DMA_SAMPLE_ACCUMULATION;
  }
  //Reset the DMA engine
  WriteFPGARegister(slot,FPGA_DIG_DMA_CTRL, (unsigned)DIG_DMA_RESET);

  WriteFPGARegister(slot, FPGA_ADC_TRIG_DLY_RESET,1); //Reset Trigger Delay Registers 
  WriteFPGARegister(slot, FPGA_ADC_TRIG_DLY_RESET,0);

  //Set start address in FPGA memory and Len(nPts)decimationStages
  WriteFPGARegister(slot,DIG_WAVEFORM_SADDR,startAddr&0x0fffffff);
  WriteFPGARegister(slot,DIG_WAVEFORM_LEN, nPts&0x0fffffff);

  //Set averages
  WriteFPGARegister(slot,DIG_WAVEFORM_AVERAGES, averages);

  //Set dma mode and start aquiring waveform  
  WriteFPGARegister(slot,FPGA_DIG_DMA_CTRL,(unsigned)mode);
  ClearWaveformBuffer(slot);
  waveformComplete=false;
}
/****************************************************************************
 * DIG_IO::StartWaveform
 ******************************************************************************/
void DIG_IO::StartWaveform(unsigned slot, unsigned startAddr, unsigned nPts, unsigned averages, bool ddc,bool lowPrecision){
  unsigned count;
  FPGA_DMA_CTL mode;
  enum precisionMode{
    DIG_IO_LOW_PRECISION = 0,
    DIG_IO_HI_PRECISION  = 1
  };

  if(isLogOn())
    logStatus("IN DIG_IO::StartWaveform startAddr=0x%08x nPts=%d averages=%d ",startAddr, nPts, averages);
  if(debugLog)
    printf("    DIG_IO::StartWaveform slot=%d startAddr=0x%08x nPts=%d averages=%d ddc=%d\n",slot,startAddr, nPts, averages,ddc);

  if(averages==1){
    if(ddc)
      mode=DIG_DMA_IQ_DEMODULATION;
    else
    mode = DIG_SAMPLE_TRANSPARENT;
  }else{
    if(ddc)
      mode=DIG_DMA_IQ_DEMODE_AND_ACCUM;
    else
      mode =DIG_DMA_SAMPLE_ACCUMULATION;
  }

  if(ddc)
    nPts *=2;
    
  // SPR 152991 - the LCRF FPGA uses the number of points as the number of words to write to DDR3 memory before declaring capture done.
  //              When in low precision mode it is packing 2 samples per word into the DDR 3 so it ends up capturing 2x the desired number
  //              of samples.
  if(lowPrecision)  
    nPts /=2;

  unsigned LPmode = lowPrecision ? DIG_IO_LOW_PRECISION : DIG_IO_HI_PRECISION;
  WriteFPGARegister(slot, FPGA_ADC_PRECISION,LPmode);//Set the digitizer precision

  WriteFPGARegister(slot, FPGA_ADC_MODE_SEL, ddc);

  WriteFPGARegister(slot,FPGA_DIG_DMA_CTRL, (unsigned)DIG_DMA_RESET);
  
  WriteFPGARegister(slot, FPGA_ADC_TRIG_DLY_RESET,1); //Reset Trigger Delay Registers 
  WriteFPGARegister(slot, FPGA_ADC_TRIG_DLY_RESET,0);

  WriteFPGARegister(slot,DIG_WAVEFORM_SADDR,startAddr&0x0fffffff);
  WriteFPGARegister(slot,DIG_WAVEFORM_LEN, nPts&0x0fffffff);
 
  WriteFPGARegister(slot,DIG_WAVEFORM_AVERAGES, averages);
  WriteFPGARegister(slot,FPGA_DIG_DMA_CTRL,(unsigned)mode);

  ClearWaveformBuffer(slot);
  waveformComplete=false;
}  
/**************************************************************
 * DIG_IO::ClearWaveformBuffer
 *
 *    FPGA Waveform buffer contains 4 channels of data. We read 
 *    the data once for each brick and then if we  iterate through 
 *    ReadWaveform we use the same buffer (eliminates dma time
 *    for each channel read.
 *    
 *    We delete the buffer whenever we start a new waveform
 *    on that brick wich causes ReadWaveform to get new 4 channel buffer.
 ***************************************************************/
void DIG_IO::ClearWaveformBuffer(unsigned slot){

  unsigned brickIdx;
  if(slot == GetNHBrickSlot(1))
    brickIdx=0;
  else if(slot == GetNHBrickSlot(2))
    brickIdx=1;
  else
    return;
  
  if(WaveBuf[brickIdx] != NULL){   //Causes ReadWaveform to get new buffer
    delete [] WaveBuf[brickIdx];
    WaveBuf[brickIdx]=NULL;
  }
}


/********************************************************
 * DIG_IO::SetTriggerConnection
 * By convention, Trigger circuit A is associated with channle 1
 *  FPGA_ADC_TRIG_SEL        -------------------      xx=0 use trigger circuit a 
 *                          |CH3 |CH2 |CH1 |CH0 |       =1 use trigger circuit b
 *                          |xxyy|xxyy|xxyy|xxyy|       =2 use trigger circuit c 
 *                           -------------------        =3 use trigger circuit d 
 *                         
 *                                                    yy=0 CPU trigger
 *                                                       1 DUT trigger
                                                         2 RSSI trigger
 *********************************************************/
void DIG_IO::SetTriggerConnection(unsigned slot,  NH_DIG_TRIGGER_SRC type, NH_DIG_TRIGGER_POLARITY polarity){
  switch(type)
    {
    case NH_TRIGGER_CPU: //Trigger all channels on CPU_0 trigger 
      WriteFPGARegister(slot, FPGA_ADC_TRIG_SEL,0);
      WriteFPGARegister(slot, FPGA_ADC_TRIG_CPU_ENABLE,1);
      break;
    case  NH_TRIGGER_ENVELOP_DET://Each channel on it's own RSSI detector
      WriteFPGARegister(slot, FPGA_ADC_TRIG_SEL,0xea62);
      WriteFPGARegister(slot, FPGA_ADC_TRIG_CPU_ENABLE,0);
      break;
    case NH_TRIGGER_DUT://Trigger all channels on their associated DUT Trigger signal
      WriteFPGARegister(slot, FPGA_ADC_TRIG_SEL,0xd951);
      WriteFPGARegister(slot, FPGA_ADC_TRIG_CPU_ENABLE,0);
      if(polarity ==NH_TRIGGER_RISING)
	WriteFPGARegister(slot, FPGA_ADC_DUT_TRIG_POLARITY ,0xf);
      else
	WriteFPGARegister(slot, FPGA_ADC_DUT_TRIG_POLARITY ,0);

      break;
    case NH_TRIGGER_ALL_DUT_SIGNAL://Trigger all channels on DUT A Trigger signal
      WriteFPGARegister(slot, FPGA_ADC_TRIG_SEL,0x1111);
      WriteFPGARegister(slot, FPGA_ADC_TRIG_CPU_ENABLE,0);
      if(polarity ==NH_TRIGGER_RISING)
	WriteFPGARegister(slot, FPGA_ADC_DUT_TRIG_POLARITY ,0xf);
      else
	WriteFPGARegister(slot, FPGA_ADC_DUT_TRIG_POLARITY ,0);
      break;
    case NH_TRIGGER_DISCONNECT://Connect all to CPU_0
      WriteFPGARegister(slot, FPGA_ADC_TRIG_SEL,0);
      WriteFPGARegister(slot, FPGA_ADC_TRIG_CPU_ENABLE,1);
      break;
    case NH_TRIGGER_AWG_START:
      WriteFPGARegister(slot, FPGA_ADC_TRIG_SEL,0x3333);
      WriteFPGARegister(slot, FPGA_ADC_TRIG_CPU_ENABLE,0);
    default:
      break;
    }
}

/*****************************************************************
 * DIG_IO::SetEnvelopeThreshold
 *****************************************************************/
void DIG_IO::SetEnvelopeThreshold(unsigned slot, unsigned channel, bool edgeRising, unsigned threshold1, unsigned threshold2, 
                                   unsigned filterLength1, unsigned filterLength2)
{
  logStatus("IN: DIG_IO::SetEnvelopeThreshold channel=%d edge=%d threshold1=%d, threshold2=%d, filter1 %d, filter2 %d",
             channel, edgeRising, threshold1, threshold2, filterLength1, filterLength2);

    unsigned rssiEdge = 0;
    
    rssiEdge = 0x0f & ReadFPGARegister(slot, FPGA_ADC_RSSI_EDGE, 0);    //4 bit register.
     
  switch(channel > 4 ? channel-4: channel)
  {
    case 1:
      if(edgeRising)
        rssiEdge |= 0x1; //set bit 1
      else
        rssiEdge &= ~0x1; // clear bit 1
        
      WriteFPGARegister(slot,FPGA_ADC_RSSI_EDGE,          rssiEdge);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD1_0, threshold1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN1_LEN_0,filterLength1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD2_0, threshold2);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN2_LEN_0,filterLength2);
      break;
    case 2:
      if(edgeRising)
        rssiEdge |= 0x2; //set bit 2
      else
        rssiEdge &= ~0x2; // clear bit 2
        
      WriteFPGARegister(slot,FPGA_ADC_RSSI_EDGE,          rssiEdge);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD1_1,threshold1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN1_LEN_1,filterLength1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD2_1,threshold2);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN2_LEN_1,filterLength2);
      break;
    case 3:
      if(edgeRising)
        rssiEdge |= 0x4; //set bit 3
      else
        rssiEdge &= ~0x4; // clear bit 3
        
      WriteFPGARegister(slot,FPGA_ADC_RSSI_EDGE,          rssiEdge);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD1_2,threshold1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN1_LEN_2,filterLength1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD2_2,threshold2);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN2_LEN_2,filterLength2);
      break;
    case 4:
      if(edgeRising)
        rssiEdge |= 0x8; //set bit 3
      else
        rssiEdge &= ~0x8; // clear bit 3
        
      WriteFPGARegister(slot,FPGA_ADC_RSSI_EDGE,          rssiEdge);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD1_3,threshold1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN1_LEN_3,filterLength1);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_THRESHOLD2_3,threshold2);
      WriteFPGARegister(slot,FPGA_ADC_RSSI_WIN2_LEN_3,filterLength2);
      break;
    default:
      break;
 };

}
/*********************************************************
 * DIG_IO::GetTriggerSkewRegister
 ********************************************************/
unsigned DIG_IO::GetTriggerSkewRegister(unsigned slot, unsigned channel){

  switch(channel > 4 ? channel-4 : channel)
    {
    case 1:
      return ReadFPGARegister(slot, FPGA_ADC_TRIG_DLY_0,0);
      break;
    case 2:
      return ReadFPGARegister(slot, FPGA_ADC_TRIG_DLY_1,0);
      break;
    case 3:
      return ReadFPGARegister(slot, FPGA_ADC_TRIG_DLY_2,0);
      break;
    case 4:
      return ReadFPGARegister(slot, FPGA_ADC_TRIG_DLY_3,0);
      break;
    default:
      return 0;
      break;
    };
}
/***********************************************
 * DIG_IO::Initialize
 ********************************************/
void  DIG_IO::Initialize(unsigned slot, bool pwrup){

  if(pwrup){
    WriteFPGARegister(slot,FPGA_DIG_CLK_WAIT_REG,RFNH_FPGA_CLK_WAIT_VALUE);//Standard value used for all cpld interfaces
    WriteDigDDS(slot, /*RESET*/ 0x12, 1);
    WriteFPGARegister(slot, FPGA_ADC_PRECISION, 1); //Set the digitizer to high precision - SPR 153925
  }

}
/*************************************************************************************
 *  DIG_IO::ReadWaveform 
 *     This function was replaced by DIG_IO::ProcessWaveform in dignh driver when we added low-precision and threaded processing of the waveform data.
 *     But is still called from rfnh_diag.cpp. When we add newRFDIAG API to support low-precision, this function will go away and rfnh_diag
 *       will call DIG_IO::AcquireWaveform and DIG_IO::ProcessWaveform
 ***************************************************************************************/
NH_IO_STATUS DIG_IO::ReadWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, double *data, unsigned averages, 
				  bool downConversion, bool readBB, double gainCalfactor, double invalidMeasValue,bool lowPrecision, bool raw){

  unsigned arySize;
  int num;
  double fnum;
  NH_IO_STATUS sts = NH_STS_OK;;

  if(isLogOn())
     logStatus("IN: DIG_IO::ReadWaveformDouble sampleOffset=%d points=%d chan=%d averages=%d raw=%d",sampleOffset, numPoints,chan, averages, raw);
  if(debugLog)
     printf("    DIG_IO::ReadWaveformDouble slot=%d chan=%d sampleOffset=%d points=%d chan=%d averages=%d downConversion=%d readBB=%d lowPrecision=%d raw=%d\n",
	    slot, chan,sampleOffset, numPoints,chan, averages, downConversion, readBB, lowPrecision, raw);

  if(lowPrecision)
    arySize=numPoints/2*4; //We read back 16-bit integers in this mode
  else
    arySize=numPoints*4; //DMA returns all 4 channels. We pick out the one we want. Read back 32-bit integers in this ode
 
  unsigned brickIdx;
  if(slot == GetNHBrickSlot(1))
    brickIdx=0;
  else if(slot == GetNHBrickSlot(2))
    brickIdx=1;
  else
    return NH_STS_ERROR;

  if(Wait(slot,0, chan) == true){ //If channel timed out
    for(unsigned i=0; i<numPoints; i++)
      data[i]=invalidMeasValue;
    return NH_STS_OK;
  }

  unsigned * tempBuf=WaveBuf[brickIdx];
  unsigned oldSize=WaveBufSize[brickIdx];

  if((tempBuf != NULL) && (oldSize != arySize)){
    delete [] tempBuf;
    tempBuf=NULL;
  }
  if(tempBuf==NULL){
    tempBuf=WaveBuf[brickIdx]=new unsigned[arySize]();
    WaveBufSize[brickIdx]=arySize;
    sts = readDMA(slot,DIG_MEM,sampleOffset*4,arySize,tempBuf);
  }

  memset(data,0,sizeof(unsigned)*numPoints);
  //StartTimer(1);
  //readDMA(slot,DIG_MEM,sampleOffset*4,arySize,tempBuf);
  //logStatus("          DMA time =%fms",StopTimer(1));

  unsigned dataIndex=0;
  dataIndex=0;
  unsigned index;
  index=4-chan;//New order =chan 4, 3, 2, 1....Old format = chan 1, 3, 2, 4
  double scale;

  if(lowPrecision)
    scale=pow(2,15)-1;
  else{
    if(averages==1)
      scale=pow(2,31)-1;
    else
      scale=(pow(2,19)-1)*averages;
  }

  
  double multFactor = (downConversion ?2 : 1)/( ( raw == true ? 1 : scale)  * (readBB ? gainCalfactor : 1) );
  if(lowPrecision){//2 chans/32-bits
    /***********************************
     * Data format
     *             -------------
     *    buf [1] | ch 2 | ch 1 |
     *             -------------
     *    buf [0] | ch 4 | ch 3 |
     *             -------------
     ***********************************/
    unsigned dataIndex=0;
    unsigned index=chan < 3? 1 : 0;
    bool low16 = chan &  1 ? true : false;

    if(low16){
      for(int i=index; i<arySize; i+=2){
	    fnum=(short)(tempBuf[i] & 0xffff);
	    if(fnum<0)
	        fnum++;
	    data[dataIndex++]= fnum * multFactor;
      }
    }else{
      for(int i =index; i<arySize; i+=2){
	    fnum=(short)(tempBuf[i] >>16);
	    if(fnum<0)
	        fnum++;
	    data[dataIndex++]= fnum * multFactor;
      }
    }
  }else{
    for(int i=index;i<arySize; i+=4){  //We need to pick out the data for our channel
      fnum=(double)((int)tempBuf[i]);//num;
      if(fnum<0)
	    fnum+=1;
      data[dataIndex++]= fnum*multFactor;
    }
  }


#ifdef DUMP_WAVEFORM
  //Save in file for Rich
  if(DumpWaveformIsOn()){
    if(arySize>=4){
      FILE * fd=fopen("/tmp/digDataDouble", "w"); 
      if(fd != NULL){
	if(lowPrecision=false){
	  //    for(unsigned i=0; i<numPoints;i++){
	  //      fprintf(fd,"%06d   %f\n",i ,data[i] );
	  for(unsigned i=0, j=0; i<(arySize-4);i+=4,j++){
	    fprintf(fd,"%06d   0x%08x 0x%08x  0x%08x  0x%08x (%6.3f)\n",i ,tempBuf[i], tempBuf[i+1], 
		    tempBuf[i+2], tempBuf[i+3], data[j] );
	  }
	}else{
	  unsigned j=0;
	  for(unsigned i=0; i<(arySize);i++){
	    if((i&1) ==0)
	      fprintf(fd,"%06d   0x%04x 0x%04x  (%6.3f) \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff), 
		      data[j++]);
	    else
	      fprintf(fd,"%06d   0x%04x 0x%04x  \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff));
	    if(i&1)
	      fprintf(fd,"\n");
	  }
	  fclose(fd);
	}
      }
    }
  }
#endif

  return sts;
}

/*************************************************************************************
 *  DIG_IO::AcquireWaveform 
 ***************************************************************************************/
NH_IO_STATUS DIG_IO::AcquireWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, bool lowPrecision){

  unsigned arySize;
  NH_IO_STATUS sts = NH_STS_OK;;

  if(lowPrecision)
    arySize=numPoints*2;
  else
    arySize=numPoints*4; //DMA returns all 4 channels. 
 
  unsigned brickIdx;
  if(slot == GetNHBrickSlot(1))
    brickIdx=0;
  else if(slot == GetNHBrickSlot(2))
    brickIdx=1;
  else
    return NH_STS_ERROR;

  if(Wait(slot,0, chan) == true) //If channel timed out
    return NH_STS_ERROR;
 
  if(WaveBuf[brickIdx] != NULL)//DMA was done already
    return NH_STS_OK;

  unsigned * tempBuf=WaveBuf[brickIdx]=new unsigned[arySize]();
  WaveBufSize[brickIdx]=arySize;
  sts = readDMA(slot,DIG_MEM,sampleOffset*4,arySize,WaveBuf[brickIdx]);
  

#ifdef DUMP_WAVEFORM
  //Save in file for Rich
  if(DumpWaveformIsOn()){
    if(arySize>=4){
      FILE * fd=fopen("/tmp/digDataDouble", "w"); 
      if(fd != NULL){
	if(lowPrecision=false){
	  for(unsigned i=0, j=0; i<(arySize-4);i+=4,j++){
	    fprintf(fd,"%06d   0x%08x 0x%08x  0x%08x  0x%08x \n",i ,tempBuf[i], tempBuf[i+1], 
		    tempBuf[i+2], tempBuf[i+3] );
	  }
	}else{
	  unsigned j=0;
	  for(unsigned i=0; i<(arySize);i++){
	    if((i&1) ==0)
	      fprintf(fd,"%06d   0x%04x 0x%04x   \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff)); 
	    else
	      fprintf(fd,"%06d   0x%04x 0x%04x  \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff));
	    if(i&1)
	      fprintf(fd,"\n");
	  }
	  fclose(fd);
	}
      }
    }
  }
#endif

  return sts;
}

/*************************************************************************************
 *  DIG_IO::ProcessWaveformThread
 *     start point in pthread create. Gets parameters out of ProcessWaveformParams
 *     and calls ProcessWaveform 
 ***************************************************************************************/
void * DIG_IO::ProcessWaveformThread(void* param){

  NH_IO_STATUS sts;

  ProcessWaveformParams * params =(ProcessWaveformParams*) param;
  if(params->data != NULL)
    sts=ProcessWaveform(params->slot, params->sampleOffset, params->numPoints, params->chan, params->data,
			params->averages, params->downConversion, params->readBB, params->gainCalfactor, params->invalidMeasValue,
			params->lowPrecision, params->acquireFailed,params->raw);
  else
    sts=ProcessWaveform(params->slot, params->sampleOffset, params->numPoints, params->chan, params->Idata,
			params->averages, params->downConversion, params->readBB, params->gainCalfactor, params->invalidMeasValue,
			params->lowPrecision, params->acquireFailed,params->scaleFactor);

  if(sts == NH_STS_OK)
    return NULL;
  else
    return (void*) 1;
}

/*************************************************************************************
 *  DIG_IO::ProcessWaveform 
 *     AcquireWaveform must be called first to get the waveform via DMA from FPGA
 *    NOTE:
 *       This code is executed as a pthread and is called once for each channel
 *       So anything you do must be thread safe
 *
 ***************************************************************************************/

/********************
 * Integer version
 *********************/
NH_IO_STATUS DIG_IO::ProcessWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, int *data, unsigned averages, 
				  bool downConversion, bool readBB, double gainCalfactor, double invalidMeasValue,bool lowPrecision, bool acquireFailed,int scaleFactor){
  //Need to implement this code 
  unsigned arySize;
  int num;
  unsigned Unum;
  NH_IO_STATUS sts = NH_STS_OK;;
  //printf("DIG_IO::ProcessWaveform integer scaleFactor=%d\n",scaleFactor);

  if(lowPrecision)
    arySize=numPoints*2;
  else
    arySize=numPoints*4; //DMA returns all 4 channels. We pick out the one we want
 
  unsigned brickIdx;
  if(slot == GetNHBrickSlot(1))
    brickIdx=0;
  else if(slot == GetNHBrickSlot(2))
    brickIdx=1;
  else
    return NH_STS_ERROR;

  if(acquireFailed == true){ //If channel timed out when we tried to do DMA
    for(unsigned i=0; i<numPoints; i++)
      data[i]=(int)invalidMeasValue;
    return NH_STS_OK;
  }

  unsigned * tempBuf=WaveBuf[brickIdx];


  memset(data,0,sizeof(unsigned)*numPoints);

  unsigned dataIndex=0;
  dataIndex=0;
  unsigned index;
  index=4-chan;//New order =chan 4, 3, 2, 1....Old format = chan 1, 3, 2, 4
  
    if(lowPrecision)
    {
        if(scaleFactor > 15) scaleFactor=15;  // lowPrecision is 16 bits, so can't shift right more than 15
    }
    else
    {
        if(scaleFactor > 31) scaleFactor=31;  // normal Precision is 32 bits, so can't shift right more than 31
    }

    // SPR 153655
    // For what ever reason, even/odd data samples in low-precision are swapped in the incoming data buffer.
    // So there is some slightly more complex data indexing required to move the data into the correct order
    // in the outgoing buffer.
  
  if(lowPrecision){//2 chans/32-bits
    /***********************************
     * Data format for low-precision
     *
     *             <---32 bits-->
     *
     *                Sample 0
     *             -------------
     *    buf [3] | ch 2 | ch 1 |
     *             -------------
     *    buf [2] | ch 4 | ch 3 |
     *             -------------
     *
     *                Sample 1
     *             -------------
     *    buf [1] | ch 2 | ch 1 |
     *             -------------
     *    buf [0] | ch 4 | ch 3 |
     *             -------------
     *
     * Data format for hi-precision 
     *
     *             -------------
     *    buf [3] |    ch 1     |
     *             -------------
     *    buf [2] |    ch 2     |
     *             -------------
     *    buf [1] |    ch 3     |
     *             -------------
     *    buf [0] |    ch 4     |
     *             -------------
     ***********************************/
    unsigned dataIndex=0;
    unsigned index=chan < 3? 1 : 0;
    bool low16 = chan &  1 ? true : false;

    if(low16)
    {   //channels 1 & 3
        if(scaleFactor)
        {
            for(int i =index+2, j=index; i<arySize; i+=4, j+=4)
            {
                data[dataIndex]= (int)((short)(tempBuf[i] & 0xffff));
                data[dataIndex++] >>= scaleFactor; //need to do the shift after casting to int to enable sign extend
                data[dataIndex]= (int)((short)(tempBuf[j] & 0xffff));
                data[dataIndex++] >>= scaleFactor; //need to do the shift after casting to int to enable sign extend
            }
        }
        else
        {
            for(int i =index+2, j=index; i<arySize; i+=4, j+=4)
            {
                data[dataIndex++]= (int)((short)(tempBuf[i] & 0xffff));
                data[dataIndex++]= (int)((short)(tempBuf[j] & 0xffff));
            }
        }
    }
    else
    {   //channels 2 & 4
        if(scaleFactor)
        {
            for(int i =index+2, j=index; i<arySize; i+=4, j+=4)
            {
                data[dataIndex]= (int)((short)(tempBuf[i] >> 16));
                data[dataIndex++] >>= scaleFactor; //need to do the shift after casting to int to enable sign extend
                data[dataIndex]= (int)((short)(tempBuf[j] >> 16));
                data[dataIndex++] >>= scaleFactor; //need to do the shift after casting to int to enable sign extend
            }
        }
        else
        {
            for(int i =index+2, j=index; i<arySize; i+=4, j+=4)
            {
                data[dataIndex++]= (int)((short)(tempBuf[i] >> 16));
                data[dataIndex++]= (int)((short)(tempBuf[j] >> 16));
            }
        }
    }
  }
  else  //Normal 32 bit precision
  {
    if(scaleFactor)
    {
        int tempData;
        for(int i=index; i<arySize; i+=4)
        {  //We need to pick out the data for our channel
            tempData = (int)(tempBuf[i]);
            tempData >>= scaleFactor;
            data[dataIndex++]=tempData;
        }
    }
    else
    {
        for(int i=index; i<arySize; i+=4)
        {  //We need to pick out the data for our channel
            data[dataIndex++] = (int)(tempBuf[i]);
        }
    }
  }


#ifdef DUMP_WAVEFORM
  //Save in file for Rich
  if(DumpWaveformIsOn()){
    if(arySize>=4){
      char fName[1000];
      //Need to do this so each thread opens different file although all files will
      //contain the same data
      sprintf(fName,"/tmp/digData%d",chan);
      FILE * fd=fopen(fName, "w"); 
      if(fd != NULL){
	if(lowPrecision=false){
	  for(unsigned i=0, j=0; i<(arySize-4);i+=4,j++){
	    fprintf(fd,"%06d   0x%08x 0x%08x  0x%08x  0x%08x (%6.3f)\n",i ,tempBuf[i], tempBuf[i+1], 
		    tempBuf[i+2], tempBuf[i+3], data[j] );
	  }
	}else{
	  unsigned j=0;
	  for(unsigned i=0; i<(arySize);i++){
	    if((i&1) ==0)
	      fprintf(fd,"%06d   0x%04x 0x%04x  (%6.3f) \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff), 
		      data[j++]);
	    else
	      fprintf(fd,"%06d   0x%04x 0x%04x  \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff));
	    if(i&1)
	      fprintf(fd,"\n");
	  }
	  fclose(fd);
	}
      }
    }
  }
#endif
  return sts;
}
/********************
 * Double version
 *********************/
NH_IO_STATUS DIG_IO::ProcessWaveform(unsigned slot, unsigned sampleOffset ,unsigned numPoints, unsigned chan, double *data, unsigned averages, 
				  bool downConversion, bool readBB, double gainCalfactor, double invalidMeasValue,bool lowPrecision, bool acquireFailed,bool raw){

  unsigned arySize;
  int num;
  double fnum;
  NH_IO_STATUS sts = NH_STS_OK;;
  //	delayMgr->QueueSystemDelay( 0.050 );
  logStatus("DIG_IO::ProcessWaveform slot=%d  sampleOffset=%d points=%d chan=%d averages=%d downConversion=%d readBB=%d calFac=%f invalid=%f lowPrecision=%d raw=%d",
	    slot, sampleOffset, numPoints,chan, averages, downConversion, readBB, gainCalfactor, invalidMeasValue,lowPrecision,raw);


  if(lowPrecision)
    arySize=numPoints/2*4;
  else
    arySize=numPoints*4; //DMA returns all 4 channels. We pick out the one we want
 
  unsigned brickIdx;
  if(slot == GetNHBrickSlot(1))
    brickIdx=0;
  else if(slot == GetNHBrickSlot(2))
    brickIdx=1;
  else
    return NH_STS_ERROR;

  if(acquireFailed == true){ //If channel timed out when we tried to do DMA
    for(unsigned i=0; i<numPoints; i++)
      data[i]=invalidMeasValue;
    return NH_STS_OK;
  }

  unsigned * tempBuf=WaveBuf[brickIdx];


  memset(data,0,sizeof(unsigned)*numPoints);

  unsigned dataIndex=0;
  dataIndex=0;
  unsigned index;
  index=4-chan;//New order =chan 4, 3, 2, 1....Old format = chan 1, 3, 2, 4
  double scale;

  if(lowPrecision)
    scale=pow(2,15)-1;
  else{
    if(averages==1)
      scale=pow(2,31)-1;
    else
      scale=(pow(2,19)-1)*averages;
  }

  
  double multFactor = (downConversion ?2 : 1)/( ( raw == true ? 1 : scale)  * (readBB ? gainCalfactor : 1) );
  if(lowPrecision){//2 chans/32-bits

    // SPR 153655
    // For what ever reason, even/odd data samples in low-precision are swapped in the incoming data buffer.
    // So there is some slightly more complex data indexing required to move the data into the correct order
    // in the outgoing buffer.
    /***********************************
     * Data format for low-precision
     *             <---32 bits-->
     *
     *                 Sample 0  
     *             -------------
     *    buf [3] | ch 2 | ch 1 |
     *             -------------
     *    buf [2] | ch 4 | ch 3 |
     *             -------------
     *
     *                Sample 1
     *             -------------
     *    buf [1] | ch 2 | ch 1 |
     *             -------------
     *    buf [0] | ch 4 | ch 3 |
     *             -------------
    *
     * Data format for hi-precision 
     *
     *             -------------
     *    buf [3] |    ch 1     |
     *             -------------
     *    buf [2] |    ch 2     |
     *             -------------
     *    buf [1] |    ch 3     |
     *             -------------
     *    buf [0] |    ch 4     |
     *             -------------
     ***********************************/
    unsigned dataIndex=0;
    unsigned index=chan < 3? 1 : 0;
    bool low16 = chan &  1 ? true : false;

    if(low16){
      for(int i =index+2, j=index; i<arySize; i+=4, j+=4){
	    fnum=(short)(tempBuf[i] & 0xffff);
	    if(fnum<0)
	        fnum++;
	    data[dataIndex++]= fnum * multFactor;

	    fnum=(short)(tempBuf[j] & 0xffff);
	    if(fnum<0)
	        fnum++;
	    data[dataIndex++]= fnum * multFactor;
      }
    }else{
      for(int i =index+2, j=index; i<arySize; i+=4, j+=4){
	    fnum=(short)(tempBuf[i] >>16);
	    if(fnum<0)
	        fnum++;
	    data[dataIndex++]= fnum * multFactor;

	    fnum=(short)(tempBuf[j] >>16);
	    if(fnum<0)
	        fnum++;
	    data[dataIndex++]= fnum * multFactor;
      }
    }
  }else{
    for(int i=index;i<arySize; i+=4){  //We need to pick out the data for our channel
      fnum=(double)((int)tempBuf[i]);//num;
      if(fnum<0)
	    fnum+=1;
      data[dataIndex++]= fnum*multFactor;
    }
  }

#ifdef DUMP_WAVEFORM
  //Save in file for Rich
  if(DumpWaveformIsOn()){
    if(arySize>=4){
      char fName[1000];
      //Need to do this so each thread opens different file although all files will
      //contain the same data
      sprintf(fName,"/tmp/digData%d",chan);
      FILE * fd=fopen(fName, "w"); 
      if(fd != NULL){
	if(lowPrecision=false){
	  for(unsigned i=0, j=0; i<(arySize-4);i+=4,j++){
	    fprintf(fd,"%06d   0x%08x 0x%08x  0x%08x  0x%08x (%6.3f)\n",i ,tempBuf[i], tempBuf[i+1], 
		    tempBuf[i+2], tempBuf[i+3], data[j] );
	  }
	}else{
	  unsigned j=0;
	  for(unsigned i=0; i<(arySize);i++){
	    if((i&1) ==0)
	      fprintf(fd,"%06d   0x%04x 0x%04x  (%6.3f) \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff), 
		      data[j++]);
	    else
	      fprintf(fd,"%06d   0x%04x 0x%04x  \n",i ,
		      (unsigned short)(tempBuf[i]>>16), 
		      (unsigned short)(tempBuf[i]& 0xffff));
	    if(i&1)
	      fprintf(fd,"\n");
	  }
	  fclose(fd);
	}
      }
    }
  }
 #endif
  return sts;
}


/***************************************************
 * DIG_IO::StopWaveform
 ****************************************************/
void DIG_IO::StopWaveform(unsigned slot, bool log){
  if(log)
    logStatus("IN: DIG_IO::StopWaveform");
  WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL,(unsigned)DIG_DMA_RESET); //Stop waveform
  WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL,0); 
}
/*******************************************
 * DIG_IO::SetSampleRate
 *******************************************/
void DIG_IO::SetSampleRate(unsigned slot, double sampleRate){
  double ref=pow(2,30);
  double ftw;
  uint64_t ftwHex;

  if(isLogOn())
    logStatus("IN: DIG_IO::SetSampleRate sample rate=%9.4fMhz",sampleRate/1000000);
  if(debugLog)
    printf("    DIG_IO::SetSampleClockRate slot=%d freq=%9.4fMhz\n",slot,sampleRate/1000000);
  if(sampleRate<40e6)
    return;

//SPR165079. Large changes in smapling clock causes the digitizers to get out of sync.
//Adding an intermediate step solves the issue.
//std::cout<<"Cache Sampling Rate: "<< cache_SamplingRate <<std::endl;
FloatS sampleStep = 10e6;

   if (((cache_SamplingRate- sampleRate) < 0) && (cache_SamplingRate + sampleStep < sampleRate))
      for (FloatS tempFreq = cache_SamplingRate; tempFreq < sampleRate; tempFreq = tempFreq + sampleStep) 
      {
        //std::cout<<"DIG_IO::SetSampleRate.Setting intermediate freq up: " << tempFreq << std::endl;
        ftw=round(pow(2,48)*tempFreq/ref);
        ftwHex=static_cast<unsigned long long>(ftw);
        WriteDigDDS(slot,  0x1a6 ,ftwHex & 0xff);
        WriteDigDDS(slot,  0x1a7,(ftwHex & 0xff00)>>8);
        WriteDigDDS(slot,  0x1a8,(ftwHex & 0xff0000)>>16);
        WriteDigDDS(slot,  0x1a9 ,(ftwHex & 0xff000000)>>24);
        ftwHex=ftwHex>>32;
        WriteDigDDS(slot, 0x1aa,ftwHex & 0xff);
        WriteDigDDS(slot, 0x1ab,(ftwHex & 0xff00)>>8);
        WriteDigDDS(slot,  0x5,1);
      }

   if (((cache_SamplingRate- sampleRate) > 0) && (cache_SamplingRate - sampleStep > sampleRate))
      for (FloatS tempFreq = cache_SamplingRate; tempFreq > sampleRate; tempFreq = tempFreq - sampleStep) 
      {

         //std::cout<<"DIG_IO::SetSampleRate.Setting intermediate freq down: " << tempFreq << std::endl;
        ftw=round(pow(2,48)*tempFreq/ref);
        ftwHex=static_cast<unsigned long long>(ftw);
        WriteDigDDS(slot,  0x1a6 ,ftwHex & 0xff);
        WriteDigDDS(slot, 0x1a7,(ftwHex & 0xff00)>>8);
        WriteDigDDS(slot,  0x1a8,(ftwHex & 0xff0000)>>16);
        WriteDigDDS(slot,  0x1a9 ,(ftwHex & 0xff000000)>>24);
        ftwHex=ftwHex>>32;
        WriteDigDDS(slot,  0x1aa,ftwHex & 0xff);
        WriteDigDDS(slot,  0x1ab,(ftwHex & 0xff00)>>8);
        WriteDigDDS(slot, 0x5,1);
      }



      cache_SamplingRate = sampleRate;




  ftw=round(pow(2,48)*sampleRate/ref);
  ftwHex=static_cast<uint64_t>(ftw);

  WriteDigDDS(slot, /*FTW_BYTE0*/ 0x1a6 ,ftwHex & 0xff);
  WriteDigDDS(slot, /*FTW_BYTE1*/ 0x1a7,(ftwHex & 0xff00)>>8);
  WriteDigDDS(slot, /*FTW_BYTE2*/ 0x1a8,(ftwHex & 0xff0000)>>16);
  WriteDigDDS(slot, /*FTW_BYTE3*/ 0x1a9 ,(ftwHex & 0xff000000)>>24);
  ftwHex=ftwHex>>32;
  WriteDigDDS(slot, /*FTW_BYTE4*/ 0x1aa,ftwHex & 0xff);
  WriteDigDDS(slot, /*FTW_BYTE5*/ 0x1ab,(ftwHex & 0xff00)>>8);
  
  WriteDigDDS(slot, /*UPDATE_REG*/ 0x5,1);
 
  TIME.Wait(1e-6);

//SPR165079
  WriteFPGARegister(slot,FPGA_ADC_FIFO_RESET,1);//Reset FPGA FIFO Pointers

 
}
/**************************************************
 * DIG_IO::WaitDiag
 *  Support for original version of WaitNighthawkDig
 ************************************************/
bool DIG_IO::WaitDiag(unsigned slot, double timeoutInSeconds){
  unsigned sampleTime=50000;//50 usec
  unsigned ctr=(unsigned)(timeoutInSeconds/.000050 /*50us*/);


  if(waveformComplete == false){
    for(unsigned i=0; i<=ctr; i++){
      if(ReadFPGARegister(slot, FPGA_STATUS,DIG_WAVEFORM_COMPLETE) & DIG_WAVEFORM_COMPLETE){
	waveformComplete=true;
	return false;
      }
      
      nanoWait(sampleTime);
    }
  }
  return true;
}
/**************************************************
 * DIG_IO::Wait
 ************************************************/
bool DIG_IO::Wait(unsigned slot, double timeoutInSeconds, unsigned chan){
  unsigned sampleTime=50000;//50 usec
  unsigned ctr=(unsigned)(timeoutInSeconds/.000050 /*50us*/);

  if(waveformComplete == false){
    for(unsigned i=0; i<=ctr; i++){
      if(ReadFPGARegister(slot, FPGA_STATUS,DIG_WAVEFORM_COMPLETE) & DIG_WAVEFORM_COMPLETE){
	waveformComplete=true;
	break;
      }
      nanoWait(sampleTime);
    }
  }
  if(waveformComplete == false)
    return true; //Timeout

  switch(chan)
    {
    case 1:
      if(ReadFPGARegister(slot,FPGA_ADC_TRIG_DLY_0,0) == 0x3ff)
	return true;;
    break;
    case 2:
      if(ReadFPGARegister(slot,FPGA_ADC_TRIG_DLY_1,0) == 0x3ff)
	return true;;
      break;
    case 3:
      if(ReadFPGARegister(slot,FPGA_ADC_TRIG_DLY_2,0) == 0x3ff)
	return true;;
      break;
    case 4:
      if(ReadFPGARegister(slot,FPGA_ADC_TRIG_DLY_3,0) == 0x3ff)
	return true;;
      break;
    default:
      return true; //Should never get here
      break;
    };
    return false; //No Timeout;

}
/*******************************************************
 * DIG_IO::SetBBRange
 *    Range is assumed to be peak-to-peak 
 *    Output of ADC is +- 1.024v
 *
 * BOB need to add cal factors
 ***************************************************/
NH_IO_STATUS DIG_IO::SetBBRange(unsigned slot, unsigned chan, double termImpedance, double range){

  double maxADCInput=1.024;
  unsigned brick=SLOT_TO_BRICK(slot);
  BB_INPUT_Z z = termImpedance == 50.0 ? BB_50_OHMS : BB_HIZ;
  if(brick=0)
    return NH_STS_ERROR;
  if(range <= MAX_GAIN_16_VOLTAGE)
    DIG_CONNECT::ConnectBBGain(slot, chan, BB_GAIN_16);
  else if(range <= MAX_GAIN_4_VOLTAGE)
    DIG_CONNECT::ConnectBBGain(slot, chan, BB_GAIN_4);
  else if( range <=  MAX_GAIN_1_55_VOLTAGE)
    DIG_CONNECT::ConnectBBGain(slot, chan, BB_GAIN_1_55);
  else
    return NH_STS_ERROR;

  return NH_STS_OK;
}
/********************************************************
 * 
 *********************************************************/
double DIG_IO::GetResolvedBBRange(double range){

  if(range <= MAX_GAIN_16_VOLTAGE)
    return MAX_GAIN_16_VOLTAGE;
  else if(range <= MAX_GAIN_4_VOLTAGE)
    return MAX_GAIN_4_VOLTAGE;
  else if( range <=  MAX_GAIN_1_55_VOLTAGE)
    return MAX_GAIN_1_55_VOLTAGE;

  return 0.0;
}


/*******************************************************
 * DIG_IO::DigIsBusy
 ********************************************************/
bool DIG_IO::DigIsBusy(unsigned slot){

unsigned status=ReadFPGARegister(slot, FPGA_STATUS,DIG_WAVEFORM_COMPLETE);
 return( (status & DIG_WAVEFORM_COMPLETE) ? false : true);
}

/*********************************************************
 *  DIG_IO::SetBBOffsetVoltage
 ********************************************************/
NH_IO_STATUS DIG_IO::SetBBOffsetVoltage(unsigned slot, unsigned chan,  double impedance, double range, double CommonModeOffset){
  unsigned brick=SLOT_TO_BRICK(slot);
  if(brick==0)
    return NH_STS_ERROR;

  unsigned chanIndex=chan -1;
  unsigned zIndex= impedance == 50.0 ? DIG_IO::BB_50_OHMS: DIG_IO::BB_HIZ;
  unsigned gainIndex;
  unsigned  brickIndex = brick--;
 

  double resolvedRange=GetResolvedBBRange(range);
  
  if(resolvedRange == MAX_GAIN_16_VOLTAGE)
    gainIndex=DIG_IO::BB_GAIN_16;
  else if(resolvedRange == MAX_GAIN_4_VOLTAGE)
    gainIndex=DIG_IO::BB_GAIN_4;
  else if(resolvedRange == MAX_GAIN_1_55_VOLTAGE)
    gainIndex=DIG_IO::BB_GAIN_1_55;
  else
    return NH_STS_ERROR;


  double oDacGainCodePerVolt = BBCalFactors[brick][chan-1][gainIndex][zIndex].oDacGainCodePerVolt;
  double oDacNullCode = BBCalFactors[brick][chan-1][gainIndex][zIndex].oDacNullCode;
  double pathGain = BBCalFactors[brick][chan-1][gainIndex][zIndex].pathGain;
  double pathOffset = BBCalFactors[brick][chan-1][gainIndex][zIndex].pathOffset;


  //DacCode
  //      0   = -4.096V
  //    32767 = 0V
  //    65535 = +4.096V
  double ov=CommonModeOffset*pathGain;
  unsigned dacCode =(unsigned) (oDacNullCode + ov *  oDacGainCodePerVolt);
  DIG_DAC::SetOffsetVoltage(slot, dacCode, chan);

  return NH_STS_OK;
}
/**********************************************************
**********************************************************
**********************************************************
*
*       DIG_ADC Class Members
*
**********************************************************
**********************************************************
**********************************************************/

void DIG_ADC::DisableADCOutput(unsigned slot){
  return;
  WriteADCRegister(slot,OUTPUT_REG,1,0x51);
  WriteADCRegister(slot,TRANSFER_REG,1,1);

  WriteADCRegister(slot,OUTPUT_REG,2,0x51);
  WriteADCRegister(slot,TRANSFER_REG,2,1);

  WriteADCRegister(slot,OUTPUT_REG,3,0x51);
  WriteADCRegister(slot,TRANSFER_REG,3,1);

  WriteADCRegister(slot,OUTPUT_REG,4,0x51);
  WriteADCRegister(slot,TRANSFER_REG,4,1);

}
void DIG_ADC::EnableADCOutput(unsigned slot){
  return;
  WriteADCRegister(slot,OUTPUT_REG,1,0x41);
  WriteADCRegister(slot,TRANSFER_REG,1,1);

  WriteADCRegister(slot,OUTPUT_REG,2,0x41);
  WriteADCRegister(slot,TRANSFER_REG,2,1);

  WriteADCRegister(slot,OUTPUT_REG,3,0x41);
  WriteADCRegister(slot,TRANSFER_REG,3,1);

  WriteADCRegister(slot,OUTPUT_REG,4,0x41);
  WriteADCRegister(slot,TRANSFER_REG,4,1);

}
/**************************************************
 * DIG_ADC::DiagWriteADCReg
 ***************************************************/
void DIG_ADC::DiagWriteADCReg(unsigned slot, unsigned chan, unsigned dacAddr, unsigned value){
  WriteADCRegister(slot, (ADC_REGISTERS) dacAddr, chan, value);
  WriteADCRegister(slot,TRANSFER_REG,chan,1);
}
/****************************************************
 * DIG_ADC::WriteADCRegister
 *     Write to an ADC register
 *************************************************/
void DIG_ADC::WriteADCRegister(unsigned slot, ADC_REGISTERS adcReg,unsigned channel,unsigned short value){
  DIG_CPLD_REGISTER ADC_DataReg;

  logStatus("IN: DIG_ADC::WriteADCRegister, chan=%d reg=0x%04x value=0x%02x",channel,(unsigned)adcReg,value);

  unsigned csrData;
  unsigned csrLastByte;
  unsigned long data;
  bool log = true;


  switch (channel) 
    {

  case 0:  //Broadcast ADC Write
     
         data=((adcReg & 0x1fff) | (ADC_WRITE_ONE_BYTE)) <<8;
         data |= (value & 0xff);

         TIME.Wait(1e-3);
         WriteDigCpld(slot, ADC_AD9255_DAT1,(data & 0xff0000)>>16,log);
         WriteDigCpld(slot, ADC_AD9255_DAT2,(data & 0xff0000)>>16,log);
         WriteDigCpld(slot, ADC_AD9255_DAT3,(data & 0xff0000)>>16,log);
         WriteDigCpld(slot, ADC_AD9255_DAT4,(data & 0xff0000)>>16,log);
         WriteDigCpld(slot, ADC_AD9255_CSR, 0x4444,log);

         TIME.Wait(1e-3);
         WriteDigCpld(slot, ADC_AD9255_DAT1,(data & 0xff00)>>8,log);
         WriteDigCpld(slot, ADC_AD9255_DAT2,(data & 0xff00)>>8,log);
         WriteDigCpld(slot, ADC_AD9255_DAT3,(data & 0xff00)>>8,log);
         WriteDigCpld(slot, ADC_AD9255_DAT4,(data & 0xff00)>>8,log);
         WriteDigCpld(slot, ADC_AD9255_CSR, 0x4444,log);

         TIME.Wait(1e-3);
         WriteDigCpld(slot, ADC_AD9255_DAT1,(data & 0xff),log);
         WriteDigCpld(slot, ADC_AD9255_DAT2,(data & 0xff),log);
         WriteDigCpld(slot, ADC_AD9255_DAT3,(data & 0xff),log);
         WriteDigCpld(slot, ADC_AD9255_DAT4,(data & 0xff),log);

         WriteDigCpld(slot, ADC_AD9255_CSR,  0x6666,log);
         return;
         break;
    case 1:
      ADC_DataReg=ADC_AD9255_DAT1;
      break;
    case 2:
      ADC_DataReg=ADC_AD9255_DAT2;
      break;
    case 3:
      ADC_DataReg=ADC_AD9255_DAT3;
      break;
    case 4:
      ADC_DataReg=ADC_AD9255_DAT4;
      break;
    default:
      return;
      break;
    }
   csrData=0x4 <<((channel-1)*4);
   csrLastByte=0x6 <<((channel-1)*4);

   data=((adcReg & 0x1fff) | (ADC_WRITE_ONE_BYTE)) <<8;
  data |= (value & 0xff);

   WriteDIGDevice(slot, ADC_AD9255_CSR, csrData, csrLastByte, ADC_DataReg, data);

}

/*********************************************
 * DIG_ADC::Initialize
 *
 *  Should only be called from dignh module
 ********************************************/
void DIG_ADC::Initialize(unsigned slot, bool pwrup){

  if(pwrup){
    for (unsigned channel=1; channel <=4; channel++){
      WriteADCRegister(slot, OUTPUT_REG,   channel, 0x41); //lvds mode & 2's compliment
      WriteADCRegister(slot,VREF_SEL_REG,channel,0xc0); //Range =@ * ref..ref=1.024..range = +/- 1.024
      WriteADCRegister(slot,DCO_OUTPUT_DELAY , channel, 10);//10); // Set by James ..trial & error to minimize noise floor
      WriteADCRegister(slot,TEST_MODE_REG,channel,0);
      WriteADCRegister(slot,TRANSFER_REG,channel,0x1); //Transfer
    }
    EnableADCOutput(slot);
  }
}

/*********************************************************
**********************************************************
**********************************************************
*       DIG_CONNECTIONS Class Members
**********************************************************
**********************************************************
**********************************************************/


/****************************************
 * DIG_CONNECT::Initialize
 ****************************************/
void DIG_CONNECT::Initialize(unsigned slot, bool pwrup){
  if(pwrup){
    logStatus("IN: DIG_CONNECT::InitializeChannel");

    //Open user offset
    WriteDigCpld(slot, ADC_SW0, 0xaa);
    //Connect offset to gnd
    WriteDigCpld(slot, ADC_SW0, 0xff00);
    
    //------------Disconnect BB input and BB path to ADC
    WriteDigCpld(slot, ADC_SW6, 0xaaaa);
    
    //------------Disconnect BB cal dac and connect BB input circuit to gnd
    //First disconnect cal dac
    WriteDigCpld(slot, ADC_SW1, 0xaa00);
    //Then connect gnd
    WriteDigCpld(slot, ADC_SW1, 0xff);
    //Then connect to BB input
    WriteDigCpld(slot, ADC_SW5, 0xff );
    
    //--------------Set BB input to HIZ & Set INT_REF_ON To 
    //    select Ext Ref for ADC0
    WriteDigCpld(slot, ADC_SW7, 0xc0aa);
    
    //Set gain to 1.55
    WriteDigCpld(slot, ADC_SW4, 0xaaaa);

    //------------Disconnect both IF input relays
    //This will terminate both IF signal and ADC + input to 50ohms
    WriteDigCpld(slot, ADC_SW3, 0xeeee);
    
    //-----------Disconnect ADC Cal dac & connect ADC - input to gnd
    //First disconnect cal dac
    WriteDigCpld(slot, ADC_SW2, 0xaa00);
    //Then connect to circuit to gnd
    WriteDigCpld(slot, ADC_SW2, 0xaa);

    //Connect ADCx_SENSE signals
    //Selects Ext Ref for all ADC's
    WriteDigCpld(slot,ADC_SW8, 0xff);
  }
}
/****************************************
 *  DIG_CONNECT::Disconnect
 ****************************************/
void DIG_CONNECT::Disconnect( unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  logStatus("IN: DIG_CONNECT::Disconnect");

  WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW1,( SW_08_CLOSED | SW_12_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW2,( SW_16_OPEN   | SW_20_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW3,( SW_24_ZERO   | SW_25_ZERO)   <<shiftSW3);
  WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_OPEN   | SW_52_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)                  <<shift);
}


/****************************************
 *  DIG_CONNECT::ConnectIFOutput
 ****************************************/
void DIG_CONNECT::ConnectIFOutput(unsigned slot, unsigned channel){
	unsigned shift=(channel -1)*2;
	unsigned shiftSW3=(channel -1)*4;

	logStatus("IN: DIG_CONNECT::ConnectIFOutput");

	#if 1	//channelized
	WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
	WriteDigCpld(slot, ADC_SW1,( SW_08_CLOSED | SW_12_OPEN)   <<shift);
	WriteDigCpld(slot, ADC_SW2,( SW_16_CLOSED | SW_20_OPEN)   <<shift);
	WriteDigCpld(slot, ADC_SW3,( SW_24_ONE    | SW_25_ZERO)   <<shiftSW3);
	WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_OPEN   | SW_52_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)                  <<shift);
	#else // James's code - all 4 channels at once
	WriteDigCpld(slot, ADC_SW0, 0xFFAA);
	WriteDigCpld(slot, ADC_SW1, 0xAAFF);
	WriteDigCpld(slot, ADC_SW2, 0xAAFF);
	WriteDigCpld(slot, ADC_SW3, 0xBBBB);
	WriteDigCpld(slot, ADC_SW4, 0xAAAA);
	WriteDigCpld(slot, ADC_SW5, 0xAAFF);
	WriteDigCpld(slot, ADC_SW6, 0xAAAA);
	WriteDigCpld(slot, ADC_SW7, 0xEAAA);
	WriteDigCpld(slot, ADC_SW8, 0xAAFF);
	#endif

}

/****************************************
 *  DIG_CONNECT::DisconnectIFOutput
 ****************************************/
void DIG_CONNECT::DisconnectIFOutput(unsigned slot, unsigned channel){
	logStatus("IN: DIG_CONNECT::DisconnectIFOutput");
	ConnectIF(slot, channel);
}

/*********************************************************
 * DIG_CONNECT::ConnectBB
 ******************************************************/
NH_IO_STATUS DIG_CONNECT::ConnectBB( unsigned slot, unsigned channel, double range, double  z,BB_DC_OFFSET offsetMode){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  logStatus("IN: DIG_CONNECT::ConnectBB");

  WriteDigCpld(slot, ADC_SW1,( SW_08_OPEN   | SW_12_OPEN)   <<shift);  //BB Calibration input open
  WriteDigCpld(slot, ADC_SW5,( SW_40_OPEN)                  <<shift);

  WriteDigCpld(slot, ADC_SW2,( SW_16_OPEN   | SW_20_CLOSED) <<shift);  //ADC Input - to GND

  WriteDigCpld(slot, ADC_SW3,( SW_24_ZERO   | SW_25_ONE)    <<shiftSW3); //IF inputs open

  WriteDigCpld(slot, ADC_SW6,( SW_48_CLOSED | SW_52_CLOSED) <<shift);  //BB input relays closed

  if(z == 50.0)
    WriteDigCpld(slot, ADC_SW7,( SW_56_CLOSED)  <<shift);
  else
    WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)  <<shift);

  double rangeVoltage = GetResolvedBBRange(range);

  if(rangeVoltage == MAX_GAIN_16_VOLTAGE)
    WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_CLOSED) <<shift); //Gain 16
  else if(rangeVoltage == MAX_GAIN_4_VOLTAGE)
    WriteDigCpld(slot, ADC_SW4,( SW_32_CLOSED | SW_36_OPEN)   <<shift); //Gain 4
  else if(rangeVoltage == MAX_GAIN_1_55_VOLTAGE)
    WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
  else
    return NH_STS_ERROR;

  switch(offsetMode)
    {
    case BB_USER_DC :
      WriteDigCpld(slot, ADC_SW0,( SW_00_CLOSED | SW_04_OPEN)   <<shift);
      break;
    case BB_GND :
      WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
      break;
    };
  return NH_STS_OK;

}
/****************************************
 *  DIG_CONNECT::ConnectBBDiag
 ****************************************/
void DIG_CONNECT::ConnectBBDiag( unsigned slot, unsigned channel, BB_INPUT_GAIN gain, BB_INPUT_Z z, BB_DC_OFFSET offset){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  logStatus("IN: DIG_CONNECT::ConnectBBDiag");

  WriteDigCpld(slot, ADC_SW1,( SW_08_OPEN   | SW_12_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW2,( SW_16_OPEN   | SW_20_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW3,( SW_24_ZERO   | SW_25_ONE)    <<shiftSW3);
  WriteDigCpld(slot, ADC_SW5,( SW_40_OPEN)                  <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_CLOSED | SW_52_CLOSED) <<shift);

  if(z == BB_HIZ)
    WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)  <<shift);
  else //50 ohms
    WriteDigCpld(slot, ADC_SW7,( SW_56_CLOSED)  <<shift);

  switch(gain)
    {
    case BB_GAIN_1_55:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_4:
      WriteDigCpld(slot, ADC_SW4,( SW_32_CLOSED | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_16:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_CLOSED) <<shift);
      break;
    };

  switch(offset)
    {
    case BB_USER_DC :
      WriteDigCpld(slot, ADC_SW0,( SW_00_CLOSED | SW_04_OPEN)   <<shift);
      break;
    case BB_GND :
    case BB_INTERNAL:
      WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
      break;
    };
}
/****************************************
 *  DIG_CONNECT::ConnectBBDForCalibration
 ****************************************/
void DIG_CONNECT::ConnectBBForCalibration( unsigned slot, unsigned channel, BB_INPUT_GAIN gain, BB_INPUT_Z z, BB_DC_OFFSET offset){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  logStatus("IN: DIG_CONNECT::ConnectBBForCalibration");

  WriteDigCpld(slot, ADC_SW1,( SW_08_OPEN   | SW_12_CLOSED)   <<shift);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                  <<shift);

  WriteDigCpld(slot, ADC_SW2,( SW_16_OPEN   | SW_20_CLOSED) <<shift);

  WriteDigCpld(slot, ADC_SW3,( SW_24_ZERO   | SW_25_ONE)    <<shiftSW3);

  WriteDigCpld(slot, ADC_SW6,( SW_48_CLOSED | SW_52_CLOSED) <<shift);

  if(z == BB_HIZ)
    WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)  <<shift);
  else //50 ohms
    WriteDigCpld(slot, ADC_SW7,( SW_56_CLOSED)  <<shift);

  switch(gain)
    {
    case BB_GAIN_1_55:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_4:
      WriteDigCpld(slot, ADC_SW4,( SW_32_CLOSED | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_16:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_CLOSED) <<shift);
      break;
    };

  switch(offset)
    {
    case BB_USER_DC :
      WriteDigCpld(slot, ADC_SW0,( SW_00_CLOSED | SW_04_OPEN)   <<shift);
      break;
    case BB_GND :
    case BB_INTERNAL:
      WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
      break;
    };
}
/****************************************
 *  DIG_CONNECT::ConnectIF
 ****************************************/
void DIG_CONNECT::ConnectIF(unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  logStatus("IN: DIG_CONNECT::ConnectIF chan=%d",channel);
 
  WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW1,( SW_08_CLOSED | SW_12_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW2,( SW_16_CLOSED | SW_20_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW3,( SW_24_ONE    | SW_25_ONE)    <<shiftSW3);
  WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_OPEN   | SW_52_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)                  <<shift);
 
  DIG_DAC::SetIFOffsetVoltage(slot, channel);
}
/**************************************************
 * DIG_CONNECT::ConnectCalIF
 *****************************************************/
void DIG_CONNECT::ConnectCalIF(unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW1,( SW_08_CLOSED | SW_12_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW2,( SW_16_CLOSED | SW_20_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW3,( SW_24_ONE    | SW_25_ONE)   <<shiftSW3);
  WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_OPEN   | SW_52_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)                  <<shift);
}
/**************************************************
 * DIG_CONNECT:ConnectCalBBOffset:
 *****************************************************/
void DIG_CONNECT::ConnectCalBBOffset(unsigned slot, unsigned channel, BB_INPUT_GAIN gain, BB_INPUT_Z z,BB_DC_OFFSET off ){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  switch(gain)
    {
    case BB_GAIN_1_55:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_4:
      WriteDigCpld(slot, ADC_SW4,( SW_32_CLOSED | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_16:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_CLOSED) <<shift);
      break;
    };
  if(off == BB_GND || off == BB_INTERNAL)
    WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
  else
    WriteDigCpld(slot, ADC_SW0,( SW_00_CLOSED   | SW_04_OPEN) <<shift);
  WriteDigCpld(slot, ADC_SW1,( SW_08_CLOSED | SW_12_OPEN)   <<shift);
  WriteDigCpld(slot, ADC_SW2,( SW_16_OPEN   | SW_20_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW3,( SW_24_ZERO   | SW_25_ONE)    <<shiftSW3);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_OPEN   | SW_52_CLOSED) <<shift);
  if (z == BB_HIZ)
    WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)                  <<shift);
  else
    WriteDigCpld(slot, ADC_SW7,( SW_56_CLOSED)                  <<shift);
}
/**************************************************
 * DIG_CONNECT::ConnectCalBBGain
 *****************************************************/
void DIG_CONNECT::ConnectCalBBGain(unsigned slot, unsigned channel, BB_INPUT_GAIN gain){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  switch(gain)
    {
    case BB_GAIN_1_55:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_4:
      WriteDigCpld(slot, ADC_SW4,( SW_32_CLOSED | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_16:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_CLOSED) <<shift);
      break;
    };
  WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW1,( SW_08_OPEN   | SW_12_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW2,( SW_16_OPEN   | SW_20_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW3,( SW_24_ZERO   | SW_25_ONE)    <<shiftSW3);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_OPEN   | SW_52_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)                  <<shift);
}
/**************************************************
 * DIG_CONNECT::ConnectCalBBGainZ
 *****************************************************/
void DIG_CONNECT::ConnectCalBBGainZ(unsigned slot, unsigned channel, BB_INPUT_GAIN gain, BB_INPUT_Z z, BB_DC_OFFSET off){
  unsigned shift=(channel -1)*2;
  unsigned shiftSW3=(channel -1)*4;

  switch(gain)
    {
    case BB_GAIN_1_55:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_4:
      WriteDigCpld(slot, ADC_SW4,( SW_32_CLOSED | SW_36_OPEN)   <<shift);
      break;
    case BB_GAIN_16:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_CLOSED) <<shift);
      break;
    };
  if(off == BB_GND || off == BB_INTERNAL)
    WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
  else
    WriteDigCpld(slot, ADC_SW0,( SW_00_CLOSED   | SW_04_OPEN) <<shift);
  WriteDigCpld(slot, ADC_SW1,( SW_08_OPEN   | SW_12_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW2,( SW_16_OPEN   | SW_20_CLOSED) <<shift);
  WriteDigCpld(slot, ADC_SW3,( SW_24_ZERO   | SW_25_ONE)    <<shiftSW3);
  WriteDigCpld(slot, ADC_SW5,( SW_40_CLOSED)                <<shift);
  WriteDigCpld(slot, ADC_SW6,( SW_48_OPEN   | SW_52_CLOSED) <<shift);
  if (z == BB_HIZ)
    WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)                  <<shift);
  else
    WriteDigCpld(slot, ADC_SW7,( SW_56_CLOSED)                  <<shift);
}

/****************************************
 * DIG_CONNECT::ConnectBBTermination
 ****************************************/
void DIG_CONNECT::ConnectBBTermination(unsigned slot, unsigned channel,double z){
  unsigned shift=(channel -1)*2;
  
  logStatus("IN: ConnectBBTermination z=%d",z);
  if(z == 50.0)
    WriteDigCpld(slot, ADC_SW7,( SW_56_CLOSED)  <<shift);
  else
    WriteDigCpld(slot, ADC_SW7,( SW_56_OPEN)  <<shift);

}

/****************************************
 * DIG_CONNECT::ConnectBBGain
 ****************************************/
void DIG_CONNECT::ConnectBBGain(unsigned slot, unsigned channel, BB_INPUT_GAIN gain){
  unsigned shift=(channel -1)*2;

  logStatus("IN: ConnectBBGain gain=%d",gain);

  switch(gain)
    {
    case BB_GAIN_1_55:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_OPEN)   <<shift); //Gain 1.55
      break;
    case BB_GAIN_4:
      WriteDigCpld(slot, ADC_SW4,( SW_32_CLOSED | SW_36_OPEN)   <<shift); //Gain 4
      break;
    case BB_GAIN_16:
      WriteDigCpld(slot, ADC_SW4,( SW_32_OPEN   | SW_36_CLOSED) <<shift); //Gain 16
      break;
    }
}


/**************************************************
 * DIG_CONNECT::ConnectOffset
 ************************************************/
void DIG_CONNECT::ConnectBBOffsetMode(unsigned slot, unsigned channel, BB_DC_OFFSET mode){
  unsigned shift=(channel -1)*2;
  if(mode ==  BB_USER_DC )
    WriteDigCpld(slot, ADC_SW0,( SW_00_CLOSED   | SW_04_OPEN) <<shift);
  else
    WriteDigCpld(slot, ADC_SW0,( SW_00_OPEN   | SW_04_CLOSED) <<shift);
}
/***********************************************
 * DIG_CONNECT::DumpConnections
 ***********************************************/
void DIG_CONNECT::DumpConnections(unsigned slot){
  unsigned sw0=ReadDigCpld(slot,ADC_SW0,0);
  unsigned sw1=ReadDigCpld(slot,ADC_SW1,0);
  unsigned sw2=ReadDigCpld(slot,ADC_SW2,0);
  unsigned sw3=ReadDigCpld(slot,ADC_SW3,0);
  unsigned sw4=ReadDigCpld(slot,ADC_SW4,0);
  unsigned sw5=ReadDigCpld(slot,ADC_SW5,0);
  unsigned sw6=ReadDigCpld(slot,ADC_SW6,0);
  unsigned sw7=ReadDigCpld(slot,ADC_SW7,0);
  unsigned sw8=ReadDigCpld(slot,ADC_SW8,0);

  unsigned shift;
  unsigned shiftSW3;
  bool sw_0, /*sw_04,*/ sw_08, /*sw_12,*/ sw_16, /*sw_20,*/ sw_24, sw_25;
  bool sw_32, sw_36, /*sw_40,*/ sw_48, sw_52, sw_56;
  bool bb;
  printf("DIG CONNECTIONS:\n");
  printf("           CONN        Z        GAIN     OFFSET\n");
  printf("           -------     ----     ------   --------\n");
  for(int i=0; i<4; i++){
    shift =i*2;
    shiftSW3=i*4;
    printf("chan: %d    ",SLOT_TO_BRICK(slot) == 1 ?i+1:i+5);
    sw_0=  sw0 &(SW_00_CLOSED<<shift);
    //sw_04= sw0 &(SW_04_CLOSED<<shift);
    sw_08= sw1 &(SW_08_CLOSED<<shift);
    //sw_12= sw1 &(SW_12_CLOSED<<shift);
    sw_16= sw2 &(SW_16_CLOSED<<shift);
    //sw_20= sw2 &(SW_20_CLOSED<<shift);
    sw_24= sw3 &(SW_24_ONE<<shiftSW3);
    sw_25= sw3 &(SW_25_ONE<<shiftSW3);
    sw_32= sw4 &(SW_32_CLOSED<<shift);
    sw_36= sw4 &(SW_36_CLOSED<<shift);
    //sw_40= sw5 &(SW_40_CLOSED<<shift);
    sw_48= sw6 &(SW_48_CLOSED<<shift);
    sw_52= sw6 &(SW_52_CLOSED<<shift);
    sw_56 =sw7 &(SW_56_CLOSED<<shift);


    if(sw_16 && sw_24 && sw_25)
      printf("IF             \n");
    else if( sw_48 && sw_52){
	printf("BB          ");
      if(sw_56)
	printf("LOW Z    ");
      else
	printf("HI Z     ");
      if(!sw_32 && !sw_36)
	printf("1.5X     ");
      else if(sw_32  && !sw_36)
	printf("4X       ");
      else if(!sw_32 && sw_36)
	printf("16X      ");
      else
	printf("UNKNOWN   ");
      if(sw_0)
	printf("USR_OFFSET\n");
      else
	printf("GND       \n");
    }else if( !sw_48 && sw_52){
	printf("BB_CAL_");
	if(sw_08)
	  printf("OFF  ");
	else
	  printf("GAIN ");
      if(sw_56)
	printf("LOW Z    ");
      else
	printf("HI Z     ");
      if(!sw_32 && !sw_36)
	printf("1.5X     ");
      else if(sw_32  && !sw_36)
	printf("4X       ");
      else if(!sw_32 && sw_36)
	printf("16X      ");
      else
	printf("UNKNOWN   ");
      if(sw_0)
	printf("USR_OFFSET\n");
      else
	printf("GND       \n");
    }else if(!sw_16 & !sw_52 & !sw_48)
      printf("DISCONN       \n");
  }

  if(SLOT_TO_BRICK(slot) ==1)
    printf("\n                        %s\t\t%s\t\t%s\t\t%s\n","CH 1","CH 2","CH 3","CH 4");
  else
    printf("\n                        %s\t\t%s\t\t%s\t\t%s\n","CH 5","CH 6","CH 7","CH 8");
  printf("           SW_48:\t");
  printf("%s\t\t",(sw6 &(SW_48_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw6 &(SW_48_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw6 &(SW_48_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw6 &(SW_48_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_56:\t");
  printf("%s\t\t",(sw7 &(SW_56_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw7 &(SW_56_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw7 &(SW_56_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw7 &(SW_56_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_32:\t");
  printf("%s\t\t",(sw4 &(SW_32_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw4 &(SW_32_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw4 &(SW_32_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw4 &(SW_32_CLOSED<<6)) ? "CLOSED" : "OPEN");

  printf("           SW_36:\t");
  printf("%s\t\t",(sw4 &(SW_36_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw4 &(SW_36_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw4 &(SW_36_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw4 &(SW_36_CLOSED<<6)) ? "CLOSED" : "OPEN");

  printf("           SW_04:\t");
  printf("%s\t\t",(sw0 &(SW_04_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw0 &(SW_04_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw0 &(SW_04_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw0 &(SW_04_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_00:\t");
  printf("%s\t\t",(sw0 &(SW_00_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw0 &(SW_00_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw0 &(SW_00_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw0 &(SW_00_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_52:\t");
  printf("%s\t\t",(sw6 &(SW_52_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw6 &(SW_52_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw6 &(SW_52_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw6 &(SW_52_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_20:\t");
  printf("%s\t\t",(sw2 &(SW_20_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw2 &(SW_20_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw2 &(SW_20_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw2 &(SW_20_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_16:\t");
  printf("%s\t\t",(sw2 &(SW_16_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw2 &(SW_16_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw2 &(SW_16_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw2 &(SW_16_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_24:\t");
  printf("%s\t\t",(sw3 &(SW_24_ONE<<0)) ? "Logic 1" : "Logic 0");
  printf("%s\t\t",(sw3 &(SW_24_ONE<<4)) ? "Logic 1" : "Logic 0");
  printf("%s\t\t",(sw3 &(SW_24_ONE<<8)) ? "Logic 1" : "Logic 0");
  printf("%s\n",(sw3 &(SW_24_ONE<<12)) ? "Logic 1" : "Logic 0");
  
  printf("           SW_25:\t");
  printf("%s\t\t",(sw3 &(SW_25_ONE<<0)) ? "Logic 1" : "Logic 0");
  printf("%s\t\t",(sw3 &(SW_25_ONE<<4)) ? "Logic 1" : "Logic 0");
  printf("%s\t\t",(sw3 &(SW_25_ONE<<8)) ? "Logic 1" : "Logic 0");
  printf("%s\n",(sw3 &(SW_25_ONE<<12)) ? "Logic 1" : "Logic 0");
  
  printf("           SW_40:\t");
  printf("%s\t\t",(sw5 &(SW_40_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw5 &(SW_40_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw5 &(SW_40_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw5 &(SW_40_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_12:\t");
  printf("%s\t\t",(sw1 &(SW_12_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw1 &(SW_12_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw1 &(SW_12_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw1 &(SW_12_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_08:\t");
  printf("%s\t\t",(sw1 &(SW_08_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw1 &(SW_08_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw1 &(SW_08_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw1 &(SW_08_CLOSED<<6)) ? "CLOSED" : "OPEN");
  
  printf("           SW_63:\t");
  printf("%s\t\t",(sw7 & SW_63_CLOSED) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw7 & SW_63_CLOSED) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw7 & SW_63_CLOSED) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw7 & SW_63_CLOSED) ? "CLOSED" : "OPEN");
  
  printf("           SW_64:\t");
  printf("%s\t\t",(sw8 &(SW_64_CLOSED<<0)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw8 &(SW_64_CLOSED<<2)) ? "CLOSED" : "OPEN");
  printf("%s\t\t",(sw8 &(SW_64_CLOSED<<4)) ? "CLOSED" : "OPEN");
  printf("%s\n",(sw8 &(SW_64_CLOSED<<6)) ? "CLOSED" : "OPEN");

//}

}

/********************************************
 * Private functions
 ********************************************/
#ifdef BOB_OBS
void DIG_CONNECT::ADCn_ToGnd(unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*2;

  WriteDigCpld(slot, ADC_IN_REGISTER ,ADC_IN_CAL_RELAY_OPEN <<shift);
  WriteDigCpld(slot, ADC_IN_REGISTER ,ADC_IN_GND_RELAY_CLOSE <<shift);
}

void DIG_CONNECT::ADC_IFOpen(unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*4;

  WriteDigCpld(slot, ADC_IF_REGISTER, ADC_IF_RELAY_OPEN <<shift);
}
void DIG_CONNECT::ADC_BBClosed(unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*2;

  WriteDigCpld(slot,BB_IN_REGISTER,ADC_BB_RELAY_CLOSE <<shift);
}
void DIG_CONNECT::BB_ToCal(unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*2;

  WriteDigCpld(slot, BB_IN_REGISTER,      BB_IN_RELAY_OPEN<<shift);
  WriteDigCpld(slot, BB_GND_CAL_REGISTER, BB_GND_CAL_RELAY_CLOSE<<shift);
  WriteDigCpld(slot, BB_GND_REGISTER,     BB_GND_RELAY_OPEN<<shift);
  WriteDigCpld(slot, BB_CAL_REGISTER,     BB_CAL_RELAY_CLOSE<<shift);
}

void DIG_CONNECT::BB_ToHIZ(unsigned slot, unsigned channel){
  unsigned shift=(channel -1)*2;

  WriteDigCpld(slot, BB_TERM_REGISTER ,BB_50_OHM_RELAY_OPEN<<shift);
}
#endif
/***********************************************************************
**************************************************************************
*************************************************************************
*
*       DIG_DAC Class Members
*
**************************************************************************
***************************************************************************
*************************************************************************/

void DIG_DAC::SetOffsetRange(unsigned slot, DAC_RANGE range, unsigned chan){

  logStatus("IN: DIG_DAC::WriteRange slot=%d range=%d chan=%d",slot,range,chan);
  unsigned cmd=0x2;  //Write to B1 span DAC
  unsigned address;

  if(chan==0xff) //Write all channels
    address=0xf; //Select all 4 DAC's
  else if(chan <1 ||chan>4)
    return;
  else
    address=(chan-1)<<1;

  
  unsigned writeData=0;
  writeData=(cmd<<20) + (address <<16) + range;
  //Set LDAC signal on chip. This causes B1 to automatically 
  //be written to B2. Eliminates need to do Update B1->B2 
  WriteDigCpld(slot,DAC_2704_CSR, 0x30);

  WriteDIGDevice(slot,DAC_2704_CSR, 0x4, 0x6, DAC_2704_DATA,writeData); 


  WriteDigCpld(slot,DAC_2704_CSR, 0x20); //Turn off LDAC signal
}

/*****************************************************************
 *  DIG_DAC::SetOffsetVoltage
 ***************************************************************/
void DIG_DAC::SetOffsetVoltage(unsigned slot, unsigned value, unsigned chan){

  logStatus("IN: DIG_DAC::WriteValue slot=%d value=0x%05x chan=%d",slot,value,chan);
  unsigned cmd=0x3;  //Write to B1 DAC
  unsigned address;

  if(chan==0xff) //Write all channels
    address=0xf; //Select all 4 DAC's
  else if(chan <1 ||chan>4)
    return;
  else
    address=(chan-1)<<1;

  /*Data word is:****
   * 23 22 21 20 19 18 17 16 15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00
   *  C  C  C  C  A  A  A  A  D  D  D  D  D  D  D  D  D  D  D  D  D  D  D  D
   *                          1  1  1  1  1  1  0  0  0  0  0  0  0  0  0  0 
   *                          5  4  3  2  1  0  9  8  7  6  5  4  3  2  1  0
   *
   * where C is cmd, A is address, D is data value
   */
  
  unsigned writeData=0;
  writeData=(cmd<<20) + (address <<16) + (value& 0xffff);

  //Set LDAC signal on chip. This causes B1 to automatically 
  //be written to B2. Eliminates need to do Update B1->B2 
  WriteDigCpld(slot,DAC_2704_CSR, 0x30);

  WriteDIGDevice(slot, DAC_2704_CSR, 0x4, 0x6, DAC_2704_DATA,writeData); 

  WriteDigCpld(slot,DAC_2704_CSR, 0x20); //Turn off LDAC signal
}

 void DIG_DAC::Initialize(unsigned slot, bool pwrup){
   if(pwrup){
     logStatus("IN: DIG_DAC::Initialize slot=%d",slot);
     //Set range to default
     SetOffsetRange(slot, DEFAULT_RANGE);
     SetOffsetVoltage(slot, 0);
   }
} 

DIG_DAC::DAC_RANGE DIG_DAC::ConvertOffsetVoltageToRange(float offsetValue){
  if(offsetValue<-4 || offsetValue >4)
    return INVALID_RANGE;
  if(offsetValue<-2 || offsetValue >2)
    return BIPOLAR_4V;
  if(offsetValue<-1 || offsetValue >1)
    return BIPOLAR_2V;
  return BIPOLAR_1V;
}

void DIG_DAC::WriteDacValue(unsigned slot, unsigned value, unsigned chan){
  SetOffsetVoltage(slot, value, chan);
}

void DIG_DAC::SetIFOffsetVoltage(unsigned slot,  unsigned chan)
{
  unsigned brick = GetBrickNum(slot);
  if(brick==0)
    return;  //Should never get here
  SetOffsetVoltage(slot,IfDcOffsetCalfactors[brick-1][chan-1], chan);
}

/*************************************************************
 * RFNH_DIG_MODULE::SetDevice
 ***************************************************
 * For 9912 & 9255:
 *     1st byte =
 *      7 6 5 4  3  2  1  0
 *      | | | |           |
 *      | | | |<-A12 - A8>|
 *      | | |
 *      | 0 0 = write 1 byte
 *      | 0 1 = write 2 bytes
 *      | 1 0 = Write 3 bytes
 *      | 1 1 = Burst mode
 *      |
 *      WE=0
 *      RD=1
 *    2nd Byte  = A7 - A0
 *    3rd Byte  = Data
 ***************************************************
 * For 2704:
 *    1st byte =
 *     7 6 5 4 3 2 1 0
 *     |<cmd>| |<add>|
 *    2nd byte = MSByte of data
 *    3rd byte = LSByte of data
 ************************************************************/
void DIG_IO::WriteDevice(unsigned slot,NH_DIG_DEVICE device, unsigned chan, unsigned cmdAddr, unsigned data){
  DIG_CPLD_REGISTER dataReg;
  unsigned writeCmd;
  unsigned lastWriteCmd;


  switch(device){

  case DDS_9912:
    logStatus("IN: DIG_IO::SetDevice device= 9912DDS  Addr=0x%04x data=0x%2x",chan,cmdAddr&0x1fff,data&0xff);
    WriteDigDDS(slot,  cmdAddr ,data & 0xff);
#ifdef OBS
    WriteReg16(ADC_9912_DAT,(cmdAddr&0x1f00)>>8);  //write 1st byte
    WriteReg16(ADC_9912_CSR,0x4);      //write 1 byte

    WriteReg16(ADC_9912_DAT,(cmdAddr&0xff));       //write low 8 addr bits
    WriteReg16(ADC_9912_CSR,0x4);      //write 1 byte

    WriteReg16(ADC_9912_DAT ,(data&0xff));          //write 8 data bits
    WriteReg16(ADC_9912_CSR,0x6);  //write last byte to selected ADC
#endif
    break;

  case ADC_9255:
    logStatus("IN: DIG_IO::SetDevice device= 9255ADC  chan=%d Addr=0x%04x data=0x%02x",chan,cmdAddr&0x1fff,data&0xff);
    switch(chan){
    case 1:
      dataReg=ADC_AD9255_DAT1;
      writeCmd=0x4;
      lastWriteCmd=0x6;
      break;
    case 2:
      dataReg=ADC_AD9255_DAT2;
      writeCmd=0x40;
      lastWriteCmd=0x60;
      break;
    case 3:
      dataReg=ADC_AD9255_DAT3;
      writeCmd=0x400;
      lastWriteCmd=0x600;
      break;
    case 4:
      dataReg=ADC_AD9255_DAT4;
      writeCmd=0x4000;
      lastWriteCmd=0x6000;
      break;
    default:
      return;
    }
    WriteDigCpld(slot,dataReg,(cmdAddr&0x1f00)>>8);  //write 1st byte
    WriteDigCpld(slot,ADC_AD9255_CSR,writeCmd);      //write to selected ADC

    WriteDigCpld(slot,dataReg,(cmdAddr&0xff));       //write low 8 addr bits
    WriteDigCpld(slot,ADC_AD9255_CSR,writeCmd);      //write to selected ADC

    WriteDigCpld(slot,dataReg,(data&0xff));          //write 8 data bits
    WriteDigCpld(slot,ADC_AD9255_CSR,lastWriteCmd);  //write last byte to selected ADC

    if(cmdAddr>=0x8 || cmdAddr<=0x18){//Need to write 0x1 to reg 0xff to do "transfer cmd"

      WriteDigCpld(slot,dataReg,0);  //write 1st byte
      WriteDigCpld(slot,ADC_AD9255_CSR,writeCmd);      //write to selected ADC

      WriteDigCpld(slot,dataReg,0xff);       //write low 8 addr bits
      WriteDigCpld(slot,ADC_AD9255_CSR,writeCmd);      //write to selected ADC

      WriteDigCpld(slot,dataReg,0x1);          //write 8 data bits
      WriteDigCpld(slot,ADC_AD9255_CSR,lastWriteCmd);  //write last byte to selected ADC
    }

    break;
    }

}
/*****************************************************
 *  DIG_IO::WriteMemory
 *  data = unsigned array pointer with 16-bit values
 ******************************************************/
NH_IO_STATUS DIG_IO::WriteMemory(unsigned slot,unsigned numElements,unsigned * data, unsigned startAddr){

  NH_IO_STATUS sts;
  if(numElements & 1)
    numElements++;
  logStatus("IN: DIG_IO::WriteMemory32 nel=%d",numElements);

  unsigned * ptr=new unsigned[(numElements/2)]();
  unsigned j=0;
  unsigned temp;
  for(unsigned i=0; i<numElements; i+=2){
    temp=data[i]&0xffff;
    temp+=((data[i+1]&0xffff)<<16);
    ptr[j++]=temp;
  }
  sts=writeDMA(slot,DIG_MEM,startAddr,numElements/2,ptr);
  if(ptr != NULL) 
    delete [] ptr;
  return sts;


}
/*****************************************************
 * DIG_IO::ReadMemory
 ******************************************************/
NH_IO_STATUS DIG_IO::ReadMemory(unsigned slot,unsigned numElements,unsigned * dmaData,unsigned startAddr){

  NH_IO_STATUS sts;
  /*if(numElements & 1)
    numElements;*/
  logStatus("IN: DIG_IO::ReadMemory nel=%d",numElements);

  numElements/=2;
  unsigned * ptr=new unsigned[numElements]();
  sts=readDMA(slot,DIG_MEM,startAddr,numElements,ptr);

  unsigned j=0;

  for(unsigned i=0; i<numElements*2; i++){
    if((i &1)==0)
      dmaData[i]=ptr[j]&0xffff;
    else
      dmaData[i]=(ptr[j++]&0xffff0000)>>16;
  }
  if(ptr != NULL) 
    delete [] ptr;
  return sts;
  
}


