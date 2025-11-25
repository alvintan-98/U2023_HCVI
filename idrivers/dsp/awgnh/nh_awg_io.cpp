/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "nh_awg_io.h"
#include <math.h>
#include <vector>
#include <string.h>

extern  int  using_sim;

unsigned AWG_IO::I_OffsetCode;
unsigned AWG_IO::Q_OffsetCode;
unsigned AWG_IO::I_CorrOffsetCode;
unsigned AWG_IO::Q_CorrOffsetCode;
AWG_IO::DAC_MODE AWG_IO::AwgModeMain=AWG_IO::DAC_UNKNOWN;
AWG_IO::DAC_MODE AWG_IO::AwgModeCorr=AWG_IO::DAC_UNKNOWN;
double   AWG_IO::OffsetV[DAC_CHAN_END];
unsigned AWG_IO::OffsetCode[DAC_CHAN_END];
double   AWG_IO::GainV[DAC_CHAN_END];
unsigned AWG_IO::GainCode[DAC_CHAN_END];
double   AWG_IO::DCOutV[DAC_CHAN_END];
unsigned AWG_IO::DCOutCode[DAC_CHAN_END];

static bool IOLog=true;

bool AWG_IO::debugLog=false;

unsigned AWG_IO::AmpCodeCache[DAC_CHAN_END];
double AWG_IO::OffsetVoltageCache[DAC_CHAN_END];
double AWG_IO::OffsetCodeCache[DAC_CHAN_END];

double AWG_IO::AWGAdcSlope[MAX_AWGNH_BRICKS];
double AWG_IO::AWGAdcIntercept[MAX_AWGNH_BRICKS];
double AWG_IO::myCalFactors[MAX_AWGNH_BRICKS][DAC_CHAN_END][CAL_FACTORS_END];
double AWG_IO::AWGIQSkewFactors[MAX_AWGNH_BRICKS][2];
bool   AWG_IO::CalFileLoaded=false;
unsigned AWG_IO::CalFileVersion[MAX_AWGNH_BRICKS]={0,0};;
std::vector<double> AWG_IO::AWGCurrentDacCoefficients[MAX_AWGNH_BRICKS][DAC_CHAN_END];

typedef struct CACHE
{
  //  double            PeakVoltage[AWG_IO::MAX_AWGNH_BRICKS][AWG_IO::DAC_CHAN_END];
  double            OffsetVoltage[AWG_IO::NUM_DACS][AWG_IO::DAC_CHAN_END];
  double            NCOFrequency[AWG_IO::NUM_DACS][AWG_IO::DAC_CHAN_END];
  AWG_IO::DAC_MODE          DacMode[AWG_IO::NUM_DACS][AWG_IO::DAC_CHAN_END];
  AWG_IO::UPCONVERTER_MODE  UPconverterMode[AWG_IO::NUM_DACS][AWG_IO::DAC_CHAN_END];
}_CACHE;

char dac_chan[4][30]={"DAC_I","DAC_Q","DAC_I_CORR","DAC_Q_CORR"};
char dac_mode[3][30]={"DAC_NORMAL","DAC_UPCONVERSION","DAC_DC"};
char dac_sel[3][30]={"IQ_DAC0","CORR_DAC1","BOTH_DACS"};
char upconv_mode[5][30]={" ","POS_USB","POS_LSB","NEG_USB","NEG_LSB"};
CACHE cache;

FILE * debugFD=NULL;
/*************************************************************
 * AWG_IO::  misc functions
 **************************************************/
bool AWG_IO::isCalFileLoaded(void){
  return CalFileLoaded;
}
void AWG_IO::EnableLog(bool enable){
  if(enable){
    if(debugFD)
      fclose(debugFD);
    debugFD = fopen("/tmp/AWGDebugLog", "w");
    if(debugFD == NULL)
      debugLog=false;
    else
      debugLog=enable;
  }else{
    if(debugFD)
      fclose(debugFD);
    debugLog=false;
  }
}
void AWG_IO::OnProgramStart(void){
  if(debugLog)
    fprintf(debugFD,"********************New Test***********************\n");
}
void AWG_IO::OnEndTest(void){
  if(debugLog)
    fflush(debugFD);
}
void AWG_IO::DebugMessage(std::string message){
  if(debugLog)
    fprintf(debugFD,"%s\n",message.c_str());
}

/*************************************************************
 * AWG_IO::GetCalFactor double
 *   expected order of CalFactors is
 *     I dac; Q dac; I corr dac; Q corr dac
 *     order of cal factors within each dac is defined in CAL_FACTORS enum
 *
 *   BOB for now load corr dac's with same cal factors as main I/Q dac
 * CalFactors are array of 4 values:
 *   [0] = DAC_I cal factors
 *   [1] = DAC_Q
 *   [2] = DAC_I_CORR
 *   [3] = DAC_Q_CORR
 *************************************************/
NH_IO_STATUS AWG_IO::StoreAwgCalFactors(unsigned brick, unsigned numElements, unsigned CalVersion, double AdcSlope, double AdcIntercept,
				double * mDacOffsetSlope, double * mDacOffsetIntercept,double * mDacAmpSlope, double *mDacAmpIntercept, 
			      double * oDacSlopez, double * oDacInterceptz, double * AWGSkewIQ){

  
  if(numElements != DAC_CHAN_END)
    return NH_STS_ERROR;
  AWGAdcSlope[brick-1] = AdcSlope;
  AWGAdcIntercept[brick-1] = AdcIntercept;
  CalFileVersion[brick-1]=CalVersion;
  for(unsigned dac = DAC_I; dac<=DAC_Q_CORR; dac++)
    {
    myCalFactors[brick-1][dac][OFFSET_SLOPE]     = mDacOffsetSlope[dac];
    myCalFactors[brick-1][dac][OFFSET_INTERCEPT] = mDacOffsetIntercept[dac];
    myCalFactors[brick-1][dac][AMP_SLOPE]        = mDacAmpSlope[dac];
    myCalFactors[brick-1][dac][AMP_INTERCEPT]    = mDacAmpIntercept[dac];
    myCalFactors[brick-1][dac][ODAC_SLOPE]       = oDacSlopez[dac];
    myCalFactors[brick-1][dac][ODAC_INTERCEPT]   = oDacInterceptz[dac];
    }
  unsigned index;

  //Initial values
  AmpCodeCache[DAC_I]                 = 768;
  OffsetCodeCache[DAC_I]              = 633;
  OffsetVoltageCache[DAC_I]           = 0.0;

  AmpCodeCache[DAC_Q]                 = 768;
  OffsetCodeCache[DAC_Q]              = 633;
  OffsetVoltageCache[DAC_Q]           = 0.0;

  AmpCodeCache[DAC_I_CORR]                 = 768;
  OffsetCodeCache[DAC_I_CORR]              = 633;
  OffsetVoltageCache[DAC_I_CORR]           = 0.0;
  
  AmpCodeCache[DAC_Q_CORR]                 = 768;
  OffsetCodeCache[DAC_Q_CORR]              = 633;
  OffsetVoltageCache[DAC_Q_CORR]           = 0.0;
  AWGIQSkewFactors[brick-1][0] = AWGSkewIQ[0];
  AWGIQSkewFactors[brick-1][1] = AWGSkewIQ[1];
  CalFileLoaded=true;

#ifdef BOB
  printf("AWGNH CALFACTORS: brick=%d AWGAdcSlope=%f AWGAdcIntercept=%f\n",brick,AWGAdcSlope[brick-1],AWGAdcIntercept[brick-1]);
  printf("               OFFSET        OFFSET         AMP             AMP          ODAC             ODAC\n");
  printf("               SLOPE        INTERCEPT      SLOPE          INTERCEPT      SLOPE          INTERCEPT\n");
  for(unsigned dac = DAC_I; dac<=DAC_Q_CORR; dac++){
    printf("%s",dac==0?"I_DAC:      " : dac==1 ? "Q_DAC:      ": dac==2 ? "I_CORR_DAC: ": "IQ_CORR_DAC:");
    for(unsigned factor = OFFSET_SLOPE; factor< CAL_FACTORS_END; factor++)
      printf("%14.6f ",myCalFactors[brick-1][dac][factor]);
    printf("\n");
  }
  printf("\n\n");
#endif
  return NH_STS_OK;
}
/***********************************************
 * AWG_IO::StoreCurrentDacCoefficients
 ***********************************************/
void AWG_IO::StoreCurrentDacCoefficients(unsigned brick, DAC_CHANNEL dac, std::vector<double> calFactors){

  if(calFactors.size() == 0){
     CalFileVersion[brick-1] = 2;//Force SetPeakOutputVoltage to use old calfactors
     return;
  }
  AWGCurrentDacCoefficients[brick-1][dac] = calFactors;

#ifdef BOB
  printf("StoreCurrentDacCoefficients DAC=%d\n",dac);
  for(std::vector<double>::iterator it = AWGCurrentDacCoefficients[brick-1][dac].begin(); it != AWGCurrentDacCoefficients[brick-1][dac].end(); ++it)
    printf("     factor=%f\n", *it);
#endif
}
/**********************************************
 * AWG_IO::PolyValue
 * 
 *  This function os copied from DetectorCalfactor.cpp in rf/rfnh directory
 ***********************************************/
double AWG_IO::PolyValue(std::vector<double> coefficients,  double xValue)
{
  double result = 0;
    
  if(coefficients.size()>0)
    {
      result+=coefficients[0];
      if(coefficients.size()>1)
        {
	  for(int i = 0;i<coefficients.size()-1;i++)
            {
	      result+=pow(xValue, (double)i+1)*coefficients[i+1];
            }
        }
    }  
  return result;  
}
/*********************************************************
 *  AWG_IO::GetDefaultFactor
 ***********************************************************/
void AWG_IO::LoadDefaultCalFactors(void){

  double defaults[6] = {8.157529e-07,-9.955297e-03,1886.178997,-326.134629, -3.434499e+03,4.811012e+02};

  for(int brick = 0; brick <2; brick++)
    for(unsigned dac = DAC_I; dac<DAC_CHAN_END; dac++)
      for(unsigned factor= OFFSET_SLOPE; factor < CAL_FACTORS_END; factor++)
        myCalFactors[brick][dac][factor]=defaults[factor];

  OffsetVoltageCache[DAC_I]      = 0.0;
  OffsetVoltageCache[DAC_Q]      = 0.0;
  OffsetVoltageCache[DAC_I_CORR] = 0.0;
  OffsetVoltageCache[DAC_Q_CORR] = 0.0;

#ifdef BOB

  factors[0] = 8.157529e-07;    //I_Off_S
  factors[1] = -9.955297e-03;    //I_Off_I
  factors[2] = 1886.178997;      //I_AMP_S
  factors[3] = -326.134629;      //I_AMP_I
  factors[4] =  -3.434499e+03;   //I_ODAC_S
  factors[5] = 4.811012e+02;     //I_ODAC_I
  
  factors[6] =  3.438342e-07;    //I_Off_S
  factors[7] =  6.889979e-03;    //I_Off_I
  factors[8] =  1893.865643;     //I_AMP_S
  factors[9] =  -324.538067;     //I_AMP_I
  factors[10] =  -3.407575e+03;  //I_ODAC_S
  factors[11] =  5.371203e+02;   //I_ODAC_I
#endif

}

/**********************************************************
 * AWGNH_IO::ConnectAWGDUTTrigger
 * - Selects DUT triggering
 * - Sets trig polarity
 *********************************************************/
void AWG_IO::ConnectAWGDUTTrigger(unsigned int slot, unsigned int polarity){

  WriteFPGARegister(slot,FPGA_AWG_TRIG_SEL, 1); 			// Select DUT trigger
  if(DSP_TRIGGER_RISING == polarity)
  {
      WriteFPGARegister(slot,FPGA_AWG_DUT_TRIG_POLARITY, 1); 	// Select rising edge trigger
  }
  else
  {
      WriteFPGARegister(slot,FPGA_AWG_DUT_TRIG_POLARITY, 0); 	// Select falling edge trigger
  }
  
 			      
}						

/**********************************************************
 * AWGNH_IO::DisconnectAWGDUTTrigger
 * - Selects CPU trigger
 * - Enables CPU trigger
 *********************************************************/
void AWG_IO::DisconnectAWGDUTTrigger(unsigned int slot) {

  WriteFPGARegister(slot,FPGA_AWG_TRIG_SEL,0); 		// Select CPU trigger
  WriteFPGARegister(slot,FPGA_AWG_TRIG_CPU_ENABLE,1); 	// Enable CPU trigger

}


/**************************************************************
 **************************************************************
 * AWG_IO class members
 ***************************************************************
 **************************************************************/

/*************************************************
 * AWG_IO::WriteDac
 ************************************************/
void AWG_IO::DiagWrite(unsigned slot, DAC_SELECT sel,unsigned page, unsigned reg, unsigned value){
  unsigned dacReg=((reg<<8)&REG_MASK)+(page&PAGE_MASK);
  WriteDac(slot,sel,(AWG_DAC_REGISTER) dacReg,value);
}
/************************************************/
unsigned AWG_IO::DiagRead(unsigned slot, DAC_SELECT sel, unsigned page, unsigned reg){
  unsigned dacReg=((reg<<8)&REG_MASK)+(page&PAGE_MASK);
  return ReadDac(slot,sel,(AWG_DAC_REGISTER) dacReg,0xb0b);
}
/*****************************************************/
void AWG_IO::WriteDac(unsigned slot,  DAC_SELECT dac, AWG_DAC_REGISTER reg, unsigned value,bool log){
  unsigned page=reg & PAGE_MASK;
  if(log==true)
    logStatus("  IN: AWG_IO::WriteDac  reg=0x%02x value=0x%02x", reg>>8, value);

  //NOTE: Same for both CPIx & CPIn
  if(dac==IQ_DAC0 || dac==BOTH_DACS){
    WriteFPGARegister(slot,FPGA_DAC0_SPI_DIN, PAGE_ADD + page); //Write page number to PAGERegister
    WriteFPGARegister(slot,FPGA_DAC0_SPI_DIN, (reg & REG_MASK) + (value & DATA_MASK));
  }
  if(dac == CORR_DAC1 || dac == BOTH_DACS){
    WriteFPGARegister(slot,FPGA_DAC1_SPI_DIN, PAGE_ADD + page); //Write page number to PAGERegister
    WriteFPGARegister(slot,FPGA_DAC1_SPI_DIN, (reg & REG_MASK) + (value & DATA_MASK));
  }
}
/*************************************************
 * AWG_IO::ReadDac
 *   Request to read both dacs will return BAD1
 ************************************************/
unsigned short AWG_IO::ReadDac(unsigned slot,  DAC_SELECT dac, AWG_DAC_REGISTER reg, unsigned sim_data,bool log){
  unsigned short value=0xBAD1;
  unsigned page=reg & PAGE_MASK;

  if(log==true)
    logStatus("IN: AWG_IO::ReadDac page=%d reg=0x%02x ",page, reg>>8);

  //NOTE: Same for both CPIx & CPIn
  if(dac==IQ_DAC0){
    WriteFPGARegister(slot,FPGA_DAC0_SPI_DIN, PAGE_ADD + page); //Write page number to PAGERegister
    WriteFPGARegister(slot,FPGA_DAC0_SPI_DIN, (unsigned)((reg & REG_MASK) + READ_BIT));
    value=ReadFPGARegister(slot, FPGA_DAC0_SPI_DOUT, (unsigned short)sim_data);
  }
  if(dac==CORR_DAC1){
    WriteFPGARegister(slot,FPGA_DAC1_SPI_DIN, PAGE_ADD + page); //Write page number to PAGERegister
    WriteFPGARegister(slot,FPGA_DAC1_SPI_DIN, (unsigned)((reg & REG_MASK) + READ_BIT));
    value=ReadFPGARegister(slot, FPGA_DAC1_SPI_DOUT, (unsigned short)sim_data);
  }
  return value;
}
/******************************************************
 * AWG_IO::Initialize
 * AWG_IO::GetInitializeSampleRate
 * AWG_IO::GetInitialNCOFreq
 ****************************************************/
void AWG_IO::Initialize(unsigned slot, const char * driverName,bool pwrUp){

  logStatus("IN: AWG_IO::Initialize Cal file loaded=%d",isCalFileLoaded());
  //	printf("IN: AWG_IO::Initialize, drvr name %s, Cal file loaded=%d, slot %d, pwrUp %d\n",driverName, isCalFileLoaded(), slot, pwrUp);

  if(pwrUp){
    //printf("pwrUp\n");
    if(strcmp(driverName, "awgnh") ==0){
      //	printf("awgnh drver: calling LoadDefaultCalFactors\n");
      LoadDefaultCalFactors();
      return; ///rfnh driver takes care of hardware init
    }
    
    WriteFPGARegister(slot,FPGA_AWG_CNTL,(unsigned)0x10); //Reset DAC BOB Not sure if it restes both
    WriteFPGARegister(slot,FPGA_AWG_CNTL,(unsigned)0x0);
  }
  double SampleRate=GetInitialSampleRate();
  double NCOFreq=GetInitialNCOFreq();
  double DacRate=SampleRate*NCOFreq;
  
  InitCache();
  SetSampleRate(slot,SampleRate); 
  SetupDac(slot,IQ_DAC0,DAC_NORMAL);
  SetupDac(slot,CORR_DAC1,DAC_NORMAL);
  SetNCOFreq(slot,IQ_DAC0, NCOFreq,SampleRate);
  SetNCOFreq(slot,CORR_DAC1, NCOFreq,SampleRate);

  //SetClockDelays
  WriteFPGARegister(slot, FPGA_DAC0_DATA_DELAY,  (unsigned) DAC0_DATA_DELAY_VALUE);
  WriteFPGARegister(slot, FPGA_DAC0_CLOCK_DELAY,  (unsigned)DAC0_CLOCK_DELAY_VALUE);

  WriteFPGARegister(slot, FPGA_DAC1_DATA_DELAY,  (unsigned) DAC1_DATA_DELAY_VALUE);
  WriteFPGARegister(slot, FPGA_DAC1_CLOCK_DELAY,  (unsigned)DAC1_CLOCK_DELAY_VALUE);

  SetStaticOutput(slot,DAC_I,0.0);
  SetStaticOutput(slot,DAC_Q,0.0);
  SetStaticOutput(slot,DAC_I_CORR,0.0);
  SetStaticOutput(slot,DAC_Q_CORR,0.0);

  //Sets gain & offset
  SetPeakOutputVoltage(slot, DAC_I, 0.200);
  SetPeakOutputVoltage(slot, DAC_Q, 0.200);
  SetPeakOutputVoltage(slot, DAC_I_CORR, 0);
  SetPeakOutputVoltage(slot, DAC_Q_CORR, 0);

  SetFullscaleCode(slot,DAC_I, 0);
  SetFullscaleCode(slot,DAC_Q, 0);
  SetFullscaleCode(slot,DAC_I_CORR, 0);
  SetFullscaleCode(slot,DAC_Q_CORR, 0);

  WriteDac(slot, BOTH_DACS, PH_CORR_CTL1_ADD,0x80);//Turn off Phase correction control

  WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL,AWG_DMA_RESET);
  WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL,0);
  WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL,DIG_DMA_RESET);
  WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL,0);

  DisconnectAWGDUTTrigger(slot);
  
  SetInterpolation(slot, 1,false);

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);

}

/**************************************************/
double AWG_IO::GetInitialSampleRate(void){
  return INITIALIZE_SAMPLE_RATE;
}
double AWG_IO::GetInitialNCOFreq(void){
  return INITIALIZE_NCO_FREQ;
}
 unsigned AWG_IO::GetInitialIntFr(void){
   return INT_FR;
 }


 double AWG_IO::GetIQSkew(unsigned slot, AWGNH_IQ_FILTER filter){
   unsigned brick = SLOT_TO_BRICK(slot);
   unsigned filter_num = 0; // default IQ_FILTER_BYPASS
   if (filter == IQ_FILTER_50MHZ)
     filter_num = 1;
   return AWGIQSkewFactors[brick-1][filter_num];
 }

/***********************************************************
 * AWG_IO::GetAdc
 *********************************************************/
unsigned AWG_IO::GetAdc(unsigned slot,NH_AWG_ADC_SEL sel, unsigned average){

  static bool firstPassBrick1=true;
  static bool firstPassBrick2=true;
  unsigned thisBrick=0;

  unsigned tot=0,temp;
  unsigned Usel=(unsigned)sel;
  logStatus("IN: AWG_IO::GetAdc sel=%d average=%d",Usel,average);
  unsigned j;

  if(slot == GetNHBrickSlot(1))
     thisBrick=1;
  else if(slot == GetNHBrickSlot(2))
    thisBrick=2;

  unsigned cfg_register =0x3c18;
  cfg_register |= Usel<<7;
  //  for(int i =0; i<average; i++){
    //JAMES thinks we need to do this to allow time & clk cycles for conversion
    //Wait after write may not be needed but there was a problem in FPGA 
    //with back to back  writes and logging off    
    
    WriteFPGARegister(slot, FPGA_DAC_ADC_SPI_DIN,cfg_register);
    usecWait(100);

    WriteFPGARegister(slot, FPGA_DAC_ADC_SPI_DIN,cfg_register);
    usecWait(100);

    // If this is the first ADC access after power-up there needs to be a long delay
    // after the second ADC config write to allow the config to take effect before reading the
    // data
    if( ( (thisBrick == 1) && firstPassBrick1) ||  ((thisBrick==2) && firstPassBrick2))
    {
//      msecWait(40);   //40mS appears to work, 20mS fails. 
        msecWait(200);  // making this delay 200mS for margin
    }

    WriteFPGARegister(slot, FPGA_DAC_ADC_SPI_DIN,cfg_register);
    usecWait(120);
 
    temp=ReadFPGARegister(slot, FPGA_DAC_ADC_SPI_DOUT0 , 0xC000+(Usel*2000));
    tot+=temp&0x3fff;
    //  }
    if(thisBrick == 1) 
      firstPassBrick1=false;
    if(thisBrick == 2) 
      firstPassBrick2=false;

  return (tot);
}

/***************************************************
 * AWG_IO::SetSampleRate
 * 
 *   Sets DDS (AD9912) FTW registers
 **************************************************/
void AWG_IO::SetSampleRate(unsigned slot,double freq)
{
  if((freq < 100000000) || (freq > 200000000)){
    logStatus("ERROR: AWG_IO::SetDDSFreq Frequency must be  100mhz-200mhz\n");
    return;
  }
  if(debugLog)
  {
    fprintf(debugFD,"AWG SampleRate: brick=%d freq=%f\n",SLOT_TO_BRICK(slot),freq);
  }

  logStatus("IN:  AWG_IO::SetSampleRate Freq=%f",freq);
  uint64_t reg;
  double dds=round(pow(2,48)*freq/1073741824);
  reg=static_cast<uint64_t>(dds);

  WriteFPGARegister(slot,FPGA_DAC0_DDS_DIN,(unsigned)((0x1a6<<8)+ (reg&0xff)) );
  WriteFPGARegister(slot,FPGA_DAC0_DDS_DIN,(unsigned)((0x1a7<<8)+((reg&0xff00)>>8)));
  WriteFPGARegister(slot,FPGA_DAC0_DDS_DIN,(unsigned)((0x1a8<<8)+((reg&0xff0000)>>16)) );
  WriteFPGARegister(slot,FPGA_DAC0_DDS_DIN,(unsigned)((0x1a9<<8)+ ((reg&0xff000000)>>24)) );
  reg=reg>>32;
  WriteFPGARegister(slot,FPGA_DAC0_DDS_DIN,(unsigned)((0x1aa<<8)+ (reg&0xff)) );
  WriteFPGARegister(slot,FPGA_DAC0_DDS_DIN,(unsigned)((0x1ab<<8)+ ((reg&0xff00)>>8)));
  WriteFPGARegister(slot,FPGA_DAC0_DDS_DIN,(unsigned)((5<<8)+0x1)  );//pulse update pin
  
 }
/****************************************************
 * AWG_IO::SetAwgMode
 ***************************************************/
void AWG_IO::SetAwgMode(unsigned slot, DAC_MODE mode, DAC_SELECT dac)
{
  if(debugLog)
    fprintf(debugFD,"AWG Mode: brick=%d dac=%s mode=%s\n",SLOT_TO_BRICK(slot),dac_sel[dac],dac_mode[mode]);

  logStatus("IN: AWG_IO::SetAwgMode  mode=%s dac=%s AwgModeMain=%s AwgModeCorr=%s",
	    mode==DAC_NORMAL ?"DAC_NORMAL" : mode == DAC_DC ? "DAC_DC" : mode == DAC_UPCONVERSION? "DAC_UPCONVERSION":"DAC_UNKNOWN",
	    dac==IQ_DAC0?"MAIN":dac==CORR_DAC1?"CORR_DAC":"BOTH",
	    AwgModeMain==DAC_NORMAL ?"DAC_NORMAL" : AwgModeMain == DAC_DC ? "DAC_DC" : AwgModeMain == DAC_UPCONVERSION? "DAC_UPCONVERSION":"DAC_UNKNOWN",
	    AwgModeCorr==DAC_NORMAL ?"DAC_NORMAL" : AwgModeCorr == DAC_DC ? "DAC_DC" : AwgModeCorr == DAC_UPCONVERSION? "DAC_UPCONVERSION":"DAC_UNKNOWN");

  switch(mode)
    {
    case(DAC_NORMAL):
      logStatus("IN: AWG_IO::SetAwgMode DAC_NORMAL");
      WriteDac(slot,dac, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation 
      WriteDac(slot,dac, MISC_CNTRL_ADD,     0x01);  //CDI Mode 1, normal operation, 
      break;
    case(DAC_UPCONVERSION):
      logStatus("IN: AWG_IO::SetAwgMode DAC_UPCONVERSION");
      WriteDac(slot,dac, TXCFG_ADD,          0x86);
      WriteDac(slot,dac, MISC_CNTRL_ADD,     0x01);
      break;
    case(DAC_DC):
      logStatus("IN: AWG_IO::SetAwgMode DAC_DC");
      WriteDac(slot,dac, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
      WriteDac(slot,dac, MISC_CNTRL_ADD,     0x3d);  //CDI Mode 1, normal operation, 
      break;
    default:
      break;
    }

    ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/*******************************************************
 * AWG_IO::SetupDac
 *******************************************************/
void AWG_IO::SetupDac(unsigned slot,DAC_SELECT dac,DAC_MODE mode)
{
  logStatus("IN:  AWG_IO::SetupDac dac=%d mode=%d",dac,mode);

  if(debugLog)
    fprintf(debugFD,"AWG SetupDac: brick=%d dac=%s mode=%s\n",SLOT_TO_BRICK(slot),dac_sel[dac],dac_mode[mode]);

  WriteDac(slot, dac, COMMON_ADD, 0x43);  //GAP_ON, IC_ON, 2's complement coding, spi-reset, 4-wire spi
 
  switch(mode)
    {
    
    case(DAC_NORMAL):
      WriteDac(slot,dac, TXCFG_ADD,        0x02,IOLog);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
      WriteDac(slot,dac, PLLCFG_ADD,       0xA0,IOLog);  //PLL Bypassed, PLL test buffer off, CKGEN enabled, PLL osc power-down
      WriteDac(slot,dac, FREQNCO_B0_ADD,      0x00,IOLog);  //Default NCO to 0    //0x5a);
      WriteDac(slot,dac, FREQNCO_B1_ADD,       0x00,IOLog);                     //0x55);
      WriteDac(slot,dac, FREQNCO_B2_ADD,       0x00,IOLog);                     //0x55);
      WriteDac(slot,dac, FREQNCO_B3_ADD,       0x00,IOLog);                     //0xd5);
      WriteDac(slot,dac, FREQNCO_B4_ADD,       0x00,IOLog);                     //0x14);
      WriteDac(slot,dac, DAC_OUT_CTRL_ADD, 0x00,IOLog);   //DAC A/B digital gain control disable, Unity gain, output clipping disabled 
      WriteDac(slot,dac, LD_CNTRL_ADD,     0x33,IOLog);  //Interleaved IQ format, Rising edge of LD clock, no AB swap, LVDS data enable
      WriteDac(slot,dac,MISC_CNTRL_ADD,   0x01,IOLog);  //CDI Mode 1, normal operation, 
      //AwgMode=DAC_NORMAL;
      break;
    case(DAC_UPCONVERSION):
      WriteDac(slot,dac, TXCFG_ADD,        0x86,IOLog);
      WriteDac(slot,dac, PLLCFG_ADD,       0xA0,IOLog);
      WriteDac(slot,dac, FREQNCO_B0_ADD,       0x00,IOLog);      //Default NCO to 0     
      WriteDac(slot,dac, FREQNCO_B1_ADD,       0x00,IOLog);                      
      WriteDac(slot,dac, FREQNCO_B2_ADD,       0x00,IOLog);                      
      WriteDac(slot,dac, FREQNCO_B3_ADD,       0x00,IOLog);                      
      WriteDac(slot,dac, FREQNCO_B4_ADD,       0x00,IOLog);  
      WriteDac(slot,dac, DAC_OUT_CTRL_ADD, 0x02,IOLog);     //-3dB Gain enabled, digital gain dis
      WriteDac(slot,dac, LD_CNTRL_ADD,     0x33,IOLog); //Interleaved IQ format, Rising edge of LD clock, no AB swap 
      WriteDac(slot,dac,MISC_CNTRL_ADD,   0x01,IOLog);
      //AwgMode=DAC_UPCONVERSION;
      break;
    case(DAC_DC):
      WriteDac(slot,dac, TXCFG_ADD,        0x02,IOLog);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
      WriteDac(slot,dac, PLLCFG_ADD,       0xA0,IOLog);  //PLL Bypassed, PLL test buffer off, CKGEN enabled, PLL osc power-down
      WriteDac(slot,dac, FREQNCO_B0_ADD,       0x00,IOLog);  //Default NCO to 0    //0x5a);
      WriteDac(slot,dac, FREQNCO_B1_ADD,       0x00,IOLog);                     //0x55);
      WriteDac(slot,dac, FREQNCO_B2_ADD,       0x00,IOLog);                     //0x55);
      WriteDac(slot,dac, FREQNCO_B3_ADD,       0x00,IOLog);                     //0xd5);
      WriteDac(slot,dac, FREQNCO_B4_ADD,       0x00,IOLog);                     //0x14);
      WriteDac(slot,dac, DAC_OUT_CTRL_ADD, 0x00,IOLog);   //DAC A/B digital gain control disable, Unity gain, output clipping disabled 
      WriteDac(slot,dac, LD_CNTRL_ADD,     0x33,IOLog);  //Interleaved IQ format, Rising edge of LD clock, no AB swap, LVDS data enable
      WriteDac(slot,dac,MISC_CNTRL_ADD,   0x3D,IOLog);  //CDI Mode 1, normal operation, 
      
      WriteDac(slot,dac,I_DC_LVL_LSB_ADD, 0x00,IOLog);       //DCOUT
      WriteDac(slot,dac,I_DC_LVL_MSB_ADD, 0x80,IOLog);       //DCOUT
      WriteDac(slot,dac,Q_DC_LVL_LSB_ADD, 0xFF,IOLog);       //DCOUT
      WriteDac(slot,dac,Q_DC_LVL_MSB_ADD, 0x7F,IOLog);       //DCOUT
      //AwgMode=DAC_DC;
      break;
    default:
      
      break;
    }
    
  //Set default digital gain values
  
  WriteDac(slot,dac, DCMSU_PREDIV_ADD,       0xFF,IOLog);
  WriteDac(slot,dac, MAN_LDCLKDEL_ADD,       0x00,IOLog);
  
  WriteDac(slot,dac, MAIN_CNTRL_ADD, 0x03,IOLog);
  WriteDac(slot,dac, MAIN_CNTRL_ADD, 0x04,IOLog); 
  
    
  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}

/**************************************************
 * AWG_IO::SetNCOFreq
 ************************************************/
void AWG_IO::SetNCOFreq(unsigned slot, DAC_SELECT dac, double freq, double SampleRate)
{   

  if(debugLog)
    fprintf(debugFD,"AWG NCO: brick=%d dac=%s freq=%f\n",SLOT_TO_BRICK(slot),dac_sel[dac],freq);
  double DacRate = SampleRate * GetInitialIntFr();
  double TargetCode   =   0.0;
  uint64_t BigCode;
  uint64_t Mask;
  double ActualFreq = 0.0;
  //James code had these cached.
  //Do they need to be cached????
  unsigned char R4Code,R5Code,R6Code,R7Code,R8Code;

  if(freq == 0)
    BigCode=0;
  else{
    TargetCode=(pow(2, 40)*freq)/DacRate   ;
    BigCode = (uint64_t)TargetCode;
    ActualFreq = (DacRate/pow(2,40))*(double)BigCode; 
  }
  
  logStatus("IN: AWG_IO::SetNCOFreq TargetCode=%f BigCode=%llu Desired freq=%f actual Freq=%f",
	    TargetCode,BigCode,freq,ActualFreq);
    
  Mask = BigCode&0x00000000FF;
  R4Code = (unsigned char)Mask;
  
  Mask = (BigCode&0x000000FF00)>>8;
  R5Code = (unsigned char)Mask;  
  
  Mask = (BigCode&0x0000FF0000)>>16;
  R6Code = (unsigned char)Mask;  
  
  Mask = (BigCode&0x00FF000000)>>24;
  R7Code = (unsigned char)Mask; 
  
  Mask = (BigCode>>32)&0xFF;
  R8Code = (unsigned char)Mask; 
  
  logStatus("    R8C=%u  R7C=%u  R6C=%u  R5C=%u  R4C=%u ",
	    R8Code,R7Code,R6Code,R5Code,R4Code);
  
  
  WriteDac(slot, dac,  FREQNCO_B0_ADD, R4Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
  WriteDac(slot, dac,  FREQNCO_B1_ADD, R5Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
  WriteDac(slot, dac,  FREQNCO_B2_ADD, R6Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
  WriteDac(slot, dac,  FREQNCO_B3_ADD, R7Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
  WriteDac(slot, dac,   FREQNCO_B4_ADD, R8Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/*************************************************
 * AWG_IO::SetPath
 **************************************************/
void AWG_IO::SetPath(unsigned slot, AWG_PATH path){
  unsigned relayCtl;

  logStatus("IN: AWG_IO::SetPath path=%d",path);
  switch(path)
    {
    case BB_OUTPUT:
      relayCtl=1;
      break;
    case SRC_MOD_OUTPUT:
      relayCtl=2;
      break;
    case CAL_OUTPUT:
      relayCtl=4;
      break;
    }
  WriteFPGARegister(slot, FPGA_AWG_CNTL, relayCtl);
}
/**************************************************
 * AWG_IO::SetStaticOutput
 ***************************************************/
void AWG_IO::SetStaticOutput(unsigned slot, unsigned chan, double staticLevel){
  DAC_CHANNEL dc;
  if(chan==1)
    dc=DAC_I;
  else if(chan==2)
    dc=DAC_Q;
  else//BOB not supporting correction yet
    return;

  SetStaticOutput(slot, dc, staticLevel);
}
/********************************************
 *  AWG_IO::ConvertWaveformToUnsigned
 ********************************************/
NH_IO_STATUS AWG_IO::ConvertWaveformToUnsigned(unsigned numPoints, double * Iptr, unsigned * IptrUnsigned, 
					       double * Qptr, unsigned * QptrUnsigned, bool scaling, bool isRFModulated){

  double value=0.0;
  double IMax=0.0, QMax=0.0, max=0.0;
  if(scaling)
  {
    if(Iptr){
      double * ptr=Iptr;
      for(unsigned i=0; i<numPoints; i++){
	    max=fabs(*ptr++);
	    if(max>IMax)
	        IMax=max;
      }
    }
    
    if(Qptr){
      double * ptr=Qptr;
      for(unsigned i=0; i<numPoints; i++){
	    max=fabs(*ptr++);
	    if(max>QMax)
	        QMax=max;
      }
    }
    
    if(isRFModulated){
      if(IMax>QMax)
	    QMax=IMax;
      else
	    IMax=QMax;
    }
    
    if(Iptr && (0.0 != IMax)){
      double * ptr=Iptr;
      for(unsigned i=0; i<numPoints; i++){
	    *ptr++/=IMax;
      }
    }
  
    if(Qptr && (0.0 != QMax)){
      double * ptr=Qptr;
      for(unsigned i=0; i<numPoints; i++){
	    *ptr++/=QMax;
      }
    }
  } // end if scaling
  
  double scale = pow(2,16) -1.0;
  if(Iptr)
  {
      double * ptr=Iptr;
      unsigned * uptr = IptrUnsigned;
      for(unsigned i=0; i<numPoints; i++)
      {
          value = (-1.0*(*ptr++)+1.0)/2.0;
          value *= scale;
          * uptr  = (unsigned) ceil(value);
          * uptr ^= 0x8000;//flip bit
          uptr++;
      }
  }

  if(Qptr)
  {
      double * ptr=Qptr;
      unsigned * uptr = QptrUnsigned;
      for(unsigned i=0; i<numPoints; i++)
      {
          value = (-1.0*(*ptr++)+1.0)/2.0;
          value *= scale;
          * uptr  = (unsigned) ceil(value);
          * uptr ^= 0x8000;//flip bit
          uptr++;
      }
  }
  return NH_STS_OK;
}
/*****************************************************
 * AWG_IO::SetStaticOutput
 *****************************************************/
void AWG_IO::SetStaticOutput(unsigned slot, DAC_CHANNEL chan, double staticLevel)
{
  if(debugLog)
    fprintf(debugFD,"AWG SetStaticOutput: brick=%d dac_chan=%s level=%f\n",SLOT_TO_BRICK(slot),dac_chan[chan],staticLevel);
  if(isDataviewerOn())
    printf(" AWG_IO::SetStaticOutput chan=%d level=%f\n",chan,staticLevel);
  unsigned unsignedlevel;

  DAC_SELECT dac;

  if(chan == DAC_I || chan == DAC_Q)
    dac=IQ_DAC0;
  else
    dac = CORR_DAC1;
  SetAwgMode(slot, DAC_DC, dac);

  DCOutV[chan]=staticLevel;
   
  logStatus("IN: AWG_IO::SetStaticOutput chan=%d level=%f",chan,staticLevel);
  staticLevel = (-1.0*staticLevel+1.0)/2.0;
  staticLevel*=65535;
  unsignedlevel = (unsigned short) ceil(staticLevel);
  //FlipBit 15
  unsignedlevel^=0x8000;
  SetStaticOutputCode(slot,chan,unsignedlevel);
  DCOutCode[chan]=unsignedlevel;
}
/***********************************************************
 * AWG_IO::SetStaticDCOnStop
 **********************************************************/
void AWG_IO::SetStaticDCOnStop(unsigned slot, unsigned chan, double level){
  DAC_CHANNEL dc;
  if(chan==1)
    dc=DAC_I;
  else if(chan==2)
    dc=DAC_Q;
  else//BOB not supporting correction yet
    return;
  SetStaticDCOnStop(slot, dc,level);
}
void AWG_IO::SetStaticDCOnStop(unsigned slot, DAC_CHANNEL chan, double level){

  if(debugLog)
    fprintf(debugFD,"AWG StaticDCOnStop: brick=%d dac_chan=%s level=%f\n",SLOT_TO_BRICK(slot),dac_chan[chan],level);

  int iLevel = (int)(( level*-1)*(float) 0x7fff);//Looks like FPGA inverts signal
  if(chan == DAC_I)
    WriteFPGARegister(slot,FPGA_DAC0_I_STOPCODE,iLevel);
  if(chan == DAC_Q)
    WriteFPGARegister(slot,FPGA_DAC0_Q_STOPCODE,iLevel);
}
/*****************************************************
 * AWG_IO::SetStaticOutputCode
 *****************************************************/
void AWG_IO::SetStaticOutputCode(unsigned slot, DAC_CHANNEL chan, unsigned unsignedlevel){

  DAC_SELECT dac;

  if(chan == DAC_I || chan == DAC_Q)
    dac=IQ_DAC0;
  else
    dac = CORR_DAC1;
  SetAwgMode(slot,DAC_DC,dac);

  switch(chan)
    {
    case(DAC_I):
      //      WriteDac(slot,IQ_DAC0,MISC_CNTRL_ADD,0x3d);
      WriteDac(slot,IQ_DAC0 ,I_DC_LVL_LSB_ADD, unsignedlevel&0xFF);        
      WriteDac(slot,IQ_DAC0 ,I_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);        
      break;
    case(DAC_Q):
      //WriteDac(slot,IQ_DAC0,MISC_CNTRL_ADD,0x3d);
      WriteDac(slot,IQ_DAC0 ,Q_DC_LVL_LSB_ADD, unsignedlevel&0xFF);        
      WriteDac(slot,IQ_DAC0 ,Q_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);        
      break;
    case(DAC_I_CORR):
      //WriteDac(slot,CORR_DAC1,MISC_CNTRL_ADD,0x3d);
      WriteDac(slot,CORR_DAC1 ,I_DC_LVL_LSB_ADD, unsignedlevel&0xFF);        
      WriteDac(slot,CORR_DAC1 ,I_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);        
      break;
    case(DAC_Q_CORR):
      //WriteDac(slot,CORR_DAC1,MISC_CNTRL_ADD,0x3d);
      WriteDac(slot,CORR_DAC1 ,Q_DC_LVL_LSB_ADD, unsignedlevel&0xFF);        
      WriteDac(slot,CORR_DAC1 ,Q_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);        
      break;
    default:
      break;
    }

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/*********************************************************
 * AWG_IO::SetPeakOutputVoltage
 *********************************************************/
void AWG_IO::SetPeakOutputVoltage(unsigned slot, unsigned chan, double Vout){

  if(isDataviewerOn())
     printf("AWG_IO::SetPeakOutputVoltage chan=%d Vout=%f\n",chan,Vout);
  DAC_CHANNEL dac;

  switch(chan)
    {
    case 1:
      dac=DAC_I;
      break;
    case 2:
      dac=DAC_Q;
      break;
    case 3:
      dac=DAC_I_CORR;
      break;
    case 4:
      dac=DAC_Q_CORR;
      break;
    default:
      dac=DAC_CHAN_END;
      break;
    }
  SetPeakOutputVoltage(slot,dac,Vout);
}
/*********************************************************
 * AWG_IO::SetPeakOutputVoltage
 *********************************************************/
void AWG_IO::SetPeakOutputVoltage(unsigned slot, DAC_CHANNEL chan, double Vout)
{
  if(debugLog)
    fprintf(debugFD,"AWG PeakOutputVoltage: brick=%d dac_chan=%s level=%f\n",SLOT_TO_BRICK(slot),dac_chan[chan],Vout);
  if(isDataviewerOn())
     printf("AWG_IO::SetPeakOutputVoltage chan=%d Vout=%f\n",chan,Vout);
  double codefloat;
  unsigned code;
  unsigned brick = GetBrickNum(slot);

  if(brick == 0)
    return; //Should never get here

  //  cache.PeakVoltage[brick-1][chan];
  if(CalFileVersion[brick-1] <3)
    codefloat = (Vout*myCalFactors[brick-1][chan][AMP_SLOPE]) + myCalFactors[brick-1][chan][AMP_INTERCEPT];
  else
     codefloat = PolyValue(AWGCurrentDacCoefficients[brick-1][chan],Vout);

  codefloat=codefloat>1023?1023:codefloat<0?0:codefloat;
  code = ((unsigned)(codefloat+0.5))&0x3FF;
    //BOB printf("IN:  AWG_IO::SetPeakOutputVoltage Vout=%f slope=%f intercept=%f codefloat=%f code=0x%04x\n",Vout,myCalFactors[brick -1][chan][AMP_SLOPE], 
    //BOB  myCalFactors[brick-1][chan][AMP_INTERCEPT],codefloat,code);   
    //Save code so we can later set offset independent of setting Peak output
  switch(chan)
    {
    case DAC_I:
      I_OffsetCode=code;
      break;
    case DAC_Q:
      Q_OffsetCode=code;
      break;
    case DAC_I_CORR:
      I_CorrOffsetCode=code;
      break;
    case DAC_Q_CORR:
      Q_CorrOffsetCode=code;
      break;
    default:
      return;
      break;
    };
  //printf("PeakOutV=%f code=0x%04x\n",Vout, code);
  AmpCodeCache[chan] = code;
  SetFullscaleCode( slot,chan,  code);
  //Recalculate Offset voltage
  //  SetOffsetVoltage(slot, chan,code, Voffset);
  SetOffsetVoltage(slot, chan, OffsetVoltageCache[chan]);
  GainV[chan]=Vout;
  GainCode[chan]=code;
}
/******************************************************
 * DiagSetOffset
 *****************************************************/
void AWG_IO::DiagSetOffset(unsigned slot, DAC_CHANNEL chan,  double Voffset){
  double Dcode;

  Voffset*=-1;
  if(Voffset<0)
    Dcode=(1-fabs(Voffset))*(double)0x1ff;
  else
    Dcode=(double)( (Voffset*(double)0x1ff) +0x200);
  unsigned code=(unsigned)Dcode;

  logStatus("IN: AWG_IO::DiagSetOffset Voff=%f Dcode=%f Ucode=0x%03x",Voffset,Dcode,code);
  code=code>1023?1023:code;
  SetOffsetCode(slot,chan,code);
}
void AWG_IO::DiagSetOffset(unsigned slot, DAC_CHANNEL chan,  unsigned code){
  double Dcode;

  logStatus("IN: AWG_IO::DiagSetOffset  Ucode=0x%03x",code);
  code=code>1023?1023:code;
  SetOffsetCode(slot,chan,code);
}
/******************************************************
 * DiagSetGain
 *****************************************************/
void AWG_IO::DiagSetGain(unsigned slot, DAC_CHANNEL chan,  double Voffset){
  double Code = Voffset*(double)0x3ff;
  unsigned CodeUnsigned=(unsigned)(Code+.5);


  SetFullscaleCode(slot,chan,CodeUnsigned);
}
void AWG_IO::DiagSetGain(unsigned slot, DAC_CHANNEL chan,  unsigned code){


  SetFullscaleCode(slot,chan,code);
}
/******************************************************
 * DiagSetDC
 *****************************************************/
void AWG_IO::DiagSetDC(unsigned slot, DAC_CHANNEL chan,  double VDC){
  double Dcode = (VDC*(double)0x7fff)*-1;
  int Icode=(int)(Dcode);
  if(Icode<0)
    Icode--;
  logStatus("IN: AWG_IO::DiagSetDC VDC=%f Dcode=%f Dcode=0x%08x",VDC,Dcode,Icode);

  SetStaticOutputCode(slot,chan,Icode);
}
void AWG_IO::DiagSetDC(unsigned slot, DAC_CHANNEL chan,  unsigned code){

  SetStaticOutputCode(slot,chan,code);
}
/*********************************************************
 * AWG_IO::SetOffsetVoltage
 *********************************************************/
void AWG_IO::SetOffsetVoltage(unsigned slot, unsigned chan, double Vout){

  if(isDataviewerOn())
    printf("AWG_IO::SetOffsetVoltag chan=%d Vout=%f\n",chan,Vout);
  DAC_CHANNEL dac;

  switch(chan)
    {
    case 1:
      dac=DAC_I;
      break;
    case 2:
      dac=DAC_Q;
      break;
    case 3:
      dac=DAC_I_CORR;
      break;
    case 4:
      dac=DAC_Q_CORR;
      break;
    default:
      dac=DAC_CHAN_END;
      break;
    }
  SetOffsetVoltage(slot,dac,Vout);
}
/******************************************************
 * AWG_IO::SetOffsetVoltage
 *****************************************************/
void AWG_IO::SetOffsetVoltage(unsigned slot,DAC_CHANNEL chan, double Voffset){

  if(debugLog)
    fprintf(debugFD,"AWG OffsetVoltage: brick=%d dac_chan=%s offset=%f\n",SLOT_TO_BRICK(slot),dac_chan[chan],Voffset);
  logStatus("IN:  AWG_IO::SetOffsetVoltage AmpCode=0x%04x Voffset=%f",AmpCodeCache[chan],Voffset);   

  unsigned offsetCode;
  unsigned brick = GetBrickNum(slot);

  if (brick == 0)
    return; //Should not get here

  double offsetAtMaxFullscale = (MAX_FULLSCALE_AMP_CODE *  myCalFactors[brick-1][chan][OFFSET_SLOPE])  + myCalFactors[brick-1][chan][OFFSET_INTERCEPT];
  unsigned amplitudeCode=AmpCodeCache[chan];
  double offsetAtCurrentFullscale = amplitudeCode *myCalFactors[brick-1][chan][OFFSET_SLOPE] + myCalFactors[brick-1][chan][OFFSET_INTERCEPT];

  double offsetDelta = offsetAtMaxFullscale - offsetAtCurrentFullscale;
  double offsetCodeFl = (Voffset + offsetDelta)*myCalFactors[brick-1][chan][ODAC_SLOPE] +myCalFactors[brick-1][chan][ODAC_INTERCEPT]; 
 
  //Limit range of offset code in case cal factors cause values outside dac range.
  if(offsetCodeFl<0)
    offsetCode = 0; 
  else if(offsetCodeFl >=MAX_FULLSCALE_AMP_CODE) 
    offsetCode = MAX_FULLSCALE_AMP_CODE; 
  else
    offsetCode = (unsigned)floor(offsetCodeFl);       
  //printf("    SetOffsetV=%f code=0x%04x\n",Voffset,offsetCode);
  SetOffsetCode(slot,chan, offsetCode);
  OffsetV[chan]=Voffset;

  OffsetCode[chan]=offsetCode;
  OffsetVoltageCache[chan]=Voffset;
}
/*******************************************************
 * AWG_IO::SetOffsetCode
 *******************************************************/
void AWG_IO::SetOffsetCode(unsigned slot, DAC_CHANNEL chan, unsigned code){

  unsigned auxDacPwr=0x80;  

  switch(chan)
    {
    case(DAC_I):
      WriteDac(slot,IQ_DAC0,  DAC_A_AUX_LSB_ADD, auxDacPwr|(code&0x03));   //aux a power on
      WriteDac(slot,IQ_DAC0,  DAC_A_AUX_MSB_ADD, (code>>2)&0xFF);  
      break;
    case(DAC_Q):
      WriteDac(slot,IQ_DAC0,  DAC_B_AUX_LSB_ADD, auxDacPwr|(code&0x03));   //aux a power on
      WriteDac(slot,IQ_DAC0,  DAC_B_AUX_MSB_ADD, (code>>2)&0xFF);
      break;
    case(DAC_I_CORR):
      WriteDac(slot,CORR_DAC1,  DAC_A_AUX_LSB_ADD, auxDacPwr|(code&0x03));   //aux a power on
      WriteDac(slot,CORR_DAC1,  DAC_A_AUX_MSB_ADD, (code>>2)&0xFF);  
      break;
    case(DAC_Q_CORR):
      WriteDac(slot,CORR_DAC1,  DAC_B_AUX_LSB_ADD, auxDacPwr|(code&0x03));   //aux a power on
      WriteDac(slot,CORR_DAC1,  DAC_B_AUX_MSB_ADD, (code>>2)&0xFF);
      break;
    default:
      break;
    }

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/*************************************************
 *  AWG_IO::SetFullscaleCode3
 ************************************************/
void AWG_IO::SetFullscaleCode( unsigned slot,DAC_CHANNEL chan, unsigned code){
    
  unsigned AmpCode = (code>1023?1023:code<0?0:code)&0x3FF;
  AmpCodeCache[chan]  =AmpCode;;

  switch(chan)
    {
    case(DAC_I):
      WriteDac(slot,IQ_DAC0, DAC_A_GAIN1_ADD, AmpCode&0xFF);
      WriteDac(slot,IQ_DAC0, DAC_A_GAIN2_ADD, (AmpCode&0x300)>>2);
      break;
    case(DAC_Q):
      WriteDac(slot,IQ_DAC0, DAC_B_GAIN1_ADD, AmpCode&0xFF);
      WriteDac(slot,IQ_DAC0, DAC_B_GAIN2_ADD, (AmpCode&0x300)>>2);
      break;
    case(DAC_I_CORR):
      WriteDac(slot,CORR_DAC1, DAC_A_GAIN1_ADD, AmpCode&0xFF);
      WriteDac(slot,CORR_DAC1, DAC_A_GAIN2_ADD, (AmpCode&0x300)>>2);
      break;
    case(DAC_Q_CORR):
      WriteDac(slot,CORR_DAC1, DAC_B_GAIN1_ADD, AmpCode&0xFF);
      WriteDac(slot,CORR_DAC1, DAC_B_GAIN2_ADD, (AmpCode&0x300)>>2);
      break;
    default:
      break;
    }

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/**************************************************
 *  AWG_IO::SetModulation
 **************************************************/
void AWG_IO::SetModulation(unsigned slot, DAC_SELECT dac, bool enabled){

  if(debugLog)
    fprintf(debugFD,"AWG Modulation: brick=%d dac_sel=%s enabled=%s\n",SLOT_TO_BRICK(slot),dac_sel[dac],enabled==true?"TRUE":"FALSE");
  logStatus("IN: AWG_IO::SetModulation enabled=%d",enabled);
  if(isDataviewerOn())
    printf("AWG_IO::SetModulatio dac=%d enable=%d\n",dac,enabled);
  if(enabled)
    WriteDac(slot, dac, MISC_CNTRL_ADD, 0x1);
  else{
    WriteDac(slot, dac, MISC_CNTRL_ADD, 0x3d);
    WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL,AWG_DMA_RESET);//Turn off Modulation waveform if it was running
    WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL,0);
  }

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/*********************************************************************
 * AWG_IO::CalculateInterpolation
 ********************************************************************/
NH_IO_STATUS  AWG_IO::CalculateInterpolation(double sampleRate, double& clockRate, unsigned& interpolationRatio, bool lowSampling, std::string& errMsg){
  NH_IO_STATUS status=NH_STS_OK;

  if(sampleRate>MAX_AWG_CLOCK_RATE){
    errMsg.assign("SampleRate exceeds Max Awgnh clock rate");
    status= NH_STS_ERROR;
  }
  
  if(interpolationRatio>0)
  {
    double temp = sampleRate * interpolationRatio;
    if( (temp < MIN_AWG_CLOCK_RATE) ||
	(temp > MAX_AWG_CLOCK_RATE) ){
      errMsg.assign("SampleRate * interpolationRatio exceeds Max Awgnh clock rate");
      return NH_STS_ERROR;
    }else
    {
      clockRate=temp;
    }
  }
  else if( (sampleRate >= MIN_AWG_CLOCK_RATE) && (sampleRate <= MAX_AWG_CLOCK_RATE))
  {
    clockRate = sampleRate;
    interpolationRatio = 1;
  }
  else if (lowSampling == false)
  {    
    double Ratio=pow(2,ceil(log2(MIN_AWG_CLOCK_RATE/sampleRate)));
    unsigned URatio=(unsigned)Ratio;
    clockRate=sampleRate*Ratio;
    interpolationRatio=URatio;
  } else{
    double Ratio=ceil(MIN_AWG_CLOCK_RATE/sampleRate);
    unsigned URatio=(unsigned)Ratio;
    if(URatio>MAX_ZERO_ORDER_HOLD_RATIO){
      errMsg.assign("LowSampleMode is enabled and SampleRate is less than minimum Sample Rate in this mode");
      return NH_STS_ERROR;
    }
    clockRate=sampleRate*Ratio;
    interpolationRatio=URatio;
  }

  if(debugLog)
    fprintf(debugFD,"AWG CalculateInterpolation: sampleRate=%9.3fMhz  clockRate=%9.3fMhz interpolationRatio=%d\n",
	   sampleRate/1000000,clockRate/1000000,interpolationRatio);

  return status;
}
/*********************************************************************
 * AWG_IO::SetInterpolation
 *
 * FPGA_AWG_CNTL Reg bits
 *     0-2 AWG Connection
 *       0 = disconnect
 *       1 = Connect DUT
 *       2 = Connect Src IQ
 *       4 = Connect Calibration
 *
 *     3-8 DAC Control
 *     9-11 InterpolationStages
 *    12-24 ZeroHoldCount
 *    
 ********************************************************************/
void AWG_IO::SetInterpolation(unsigned slot, unsigned ratio, bool zeroHold){
  unsigned saveValue;
  unsigned iStages, iHold;

  if(debugLog)
    fprintf(debugFD,"AWG InterpolationRatio: brick=%d ratio=%d zeroHold=%s\n",SLOT_TO_BRICK(slot),ratio,zeroHold==true?"TRUE":"FALSE");
  saveValue=ReadFPGARegister(slot,FPGA_AWG_CNTL,0);
  saveValue &= 0xfe0001ff;//Preserve 0-8 & 25-31
  if(zeroHold){
    iStages=0;
    iHold=(ratio == 0) ? 1 :(ratio & 0xfff);//Max count
  }else{
    if(ratio>16)
      ratio=16;
    switch(ratio){
    case 0:
    case 1:
      iStages=0;
      iHold=1;
      break;
    case 2:
      iStages=1;
      iHold=2;
      break;
    case 4:
      iStages=2;
      iHold=4;
      break;
    case 8:
      iStages=3;
      iHold=8;
      break;
    case 16:
      iStages=4;
      iHold=16;
      break;
    default:
      iStages=0;
      iHold=1;
      break;
    }
  }

  iStages<<=9;
  iHold<<=12;
  unsigned newValue=saveValue+iStages+iHold;
  WriteFPGARegister(slot,FPGA_AWG_CNTL,newValue);
}

/**********************************************************
 * AWG_IO::SetIQFilters
 *
 * BOB: These filters are on the source module and should be set by RFNH 
 * driver but the filter frequency is contained in the waveform. So there is no
 * current mechanism for the AWGNH driver to send command to RFNH driver.
 * Maybe should create new property to send but for now this is how it will be done.
 * The nh_src_io module still controls the relays for RFDIAG but otherwise it is done here.
 *********************************************************/
void AWG_IO::SetIQFilter(unsigned slot, AWGNH_IQ_FILTER filter) {
  unsigned SRC_FILTER_REG = 0x110000;
  unsigned FILTER_BYPASS  = 0x0202;
  unsigned FILTER_50MHZ   = 0x0303;

  if(filter == IQ_FILTER_BYPASS)
    WriteFPGARegister(slot,FPGA_SRC_DIN, SRC_FILTER_REG + FILTER_BYPASS);
  else
    WriteFPGARegister(slot,FPGA_SRC_DIN, SRC_FILTER_REG + FILTER_50MHZ);
}
/*******************************************************************
 * AWG_IO::LoadMarker
 ********************************************************************/
void AWG_IO::LoadMarker(unsigned slot, MARKER_SEL marker, unsigned * values, unsigned numPoints, bool singleShot){

  if(debugLog){
    fprintf(debugFD,"AWG LoadMarker brick=%d marker=%d numPoints =%d single shot=%d\n",SLOT_TO_BRICK(slot),marker,numPoints,singleShot);
    fprintf(debugFD,"        values = %d %d %d %d\n",values[0], values[1], values[2], values[3]);
  }
  unsigned markers[4];
  unsigned markerCntl = ReadFPGARegister(slot,FPGA_AWG_MARKER_CNTL, 0);

  for(unsigned i=0; i<4; i++){
    if(i<numPoints)
      markers[i]=values[i];
    else
      markers[i]=AWGNH_MAX_MARKER_VALUE;
  }
  if(marker==MARKER_1 || marker == MARKER_ALL){
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_1, markers[0]);
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_2, markers[1]);
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_3, markers[2]);
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_4, markers[3]);
    if(singleShot == false)
      markerCntl |= 0x4;//Set continuous
    markerCntl |= 1; //We enable markers if they are loaded
  }
  if(marker==MARKER_2 || marker == MARKER_ALL){
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_1, markers[0]);
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_2, markers[1]);
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_3, markers[2]);
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_4, markers[3]);
    if(singleShot == false)
      markerCntl |= 0x8;//Set continuous
    markerCntl |= 2; //We enable markers if they are loaded
  }
 
  WriteFPGARegister(slot, FPGA_AWG_MARKER_CNTL, markerCntl);
}
/*******************************************************************
 * AWG_IO::ClearMarker
 ********************************************************************/
void AWG_IO::ClearMarker(unsigned slot, MARKER_SEL marker){
  if(debugLog)
    fprintf(debugFD,"AWG ClearMarker brick=%d marker=%d \n",SLOT_TO_BRICK(slot),marker);

  unsigned defaultValue=AWGNH_MAX_MARKER_VALUE;
  unsigned markerCntl = ReadFPGARegister(slot,FPGA_AWG_MARKER_CNTL, defaultValue);

  if(marker==MARKER_1 || marker == MARKER_ALL){
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_1, defaultValue);
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_2, defaultValue);
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_3, defaultValue);
    WriteFPGARegister(slot, FPGA_AWG_MARKER1_4, defaultValue);
    markerCntl &= 0xfffe; //Reset enable bit
  }
  if(marker==MARKER_2 || marker == MARKER_ALL){
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_1, defaultValue);
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_2, defaultValue);
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_3, defaultValue);
    WriteFPGARegister(slot, FPGA_AWG_MARKER2_4, defaultValue);
    markerCntl &= 0xfffd; //Reset enable bit
  }
 
  WriteFPGARegister(slot, FPGA_AWG_MARKER_CNTL, markerCntl);
}

/*******************************************************************
 * AWG_IO::EnableMarker
 ********************************************************************/
void AWG_IO::EnableMarker(unsigned slot, MARKER_SEL marker, bool enable){
      
  if(debugLog)
    fprintf(debugFD,"AWG EnableMarker:  brick=%d marker=%d enable=%d\n",SLOT_TO_BRICK(slot),marker,enable);
  unsigned oldCntlValue=  ReadFPGARegister(slot, FPGA_AWG_MARKER_CNTL, 0);

  unsigned markerCntl = ReadFPGARegister(slot,FPGA_AWG_MARKER_CNTL, 0);

  if(marker==MARKER_1 || marker == MARKER_ALL){
    if(enable)
      markerCntl |= 1;
    else
      markerCntl &= 0xfffe; //Reset enable bit
  }
  if(marker==MARKER_2 || marker == MARKER_ALL){
    if(enable)
      markerCntl |= 2;
    else
      markerCntl &= 0xfffd; //Reset enable bit
  }
 
  WriteFPGARegister(slot, FPGA_AWG_MARKER_CNTL, markerCntl);
}
/******************************************************
 * AWG_IO::WriteMemory
 *  data = unsigned array pointer with 16-bit values
 *****************************************************/
NH_IO_STATUS AWG_IO::WriteMemory(unsigned slot, unsigned numElements, unsigned * data, unsigned AWGmemLoc){
  NH_IO_STATUS sts;
  if(numElements & 1)
    numElements++;

  logStatus("IN: AWG_IO::WriteMemory addr=0x%08x numElem=%d AWGmemAddress=0x%08x",data,numElements,AWGmemLoc);

  unsigned * ptr=new unsigned[(numElements/2)]();
  unsigned j=0;
  unsigned temp;
  for(unsigned i=0; i<numElements; i+=2){
    temp=(data[i]&0xffff)<<16;
    temp+=data[i+1]&0xffff;
    ptr[j++]=temp;
  }
  sts=writeDMA(slot,AWG_MEM,AWGmemLoc,numElements/2,ptr);
  if(ptr != NULL) 
    delete [] ptr;
  return sts;
}
/*****************************************************
 * AWG_IO::ReadMemory
 *  get 32-bit words from dma packed as two 16-bit words
 *  return 16-bit values to caller
 ******************************************************/
NH_IO_STATUS AWG_IO::ReadMemory(unsigned slot,unsigned numElements,unsigned * dmaData, unsigned startAddr){
  NH_IO_STATUS sts;

  /*if(numElements & 1)
    numElements;*/
  logStatus("IN: AWG_IO::ReadMemory nel=%d",numElements);

  unsigned * ptr=new unsigned[numElements/2]();
  sts=readDMA(slot,AWG_MEM,startAddr,numElements/2,ptr);

  unsigned j=0;
  for(unsigned i=0; i<numElements; i+=2){
    dmaData[i]=(ptr[j]&0xffff0000)>>16;
    dmaData[i+1]=ptr[j++]&0xffff;
  }
  if(ptr != NULL) 
    delete [] ptr;

  return sts;
}
/***************************************************
 * AWG_IO::LoadWaveform
 *
 *   Waveform come in as 16-bit values:
 *      ------------------------
 *     | I data Main DAC        |  data[0]
 *      ------------------------
 *     | I data Corr DAC        |  data[1]
 *      ------------------------
 *     | Q data Main DAC        |  data[2]
 *      ------------------------
 *     | Q data Corr DAC        |  data[3]
 *      ------------------------
 *
 *  Goes out as 32-bit values:
 *      ---------------------------------- -
 *     | I data Main DAC  | I dat Corr DAC  |  ptr[0]
 *      ---------------------------------- -
 *     | Q data Main DAC  | Q dat Corr DAC  |  ptr[1]
 *      ---------------------------------- -
 *  
 ****************************************************/
NH_IO_STATUS AWG_IO::LoadWaveform(unsigned slot, unsigned fpgaAddr, unsigned numTransfers, unsigned * data, bool log){
  NH_IO_STATUS sts;
  if(log)
    logStatus("IN: AWG_IO::LoadWaveform");

  unsigned * ptr=new unsigned[(numTransfers/2)]();
  unsigned j=0;
  unsigned temp;
  for(unsigned i=0; i<numTransfers; i+=2){
    temp=(data[i]&0xffff)<<16;
    temp+=(data[i+1]&0xffff);
    ptr[j++]=temp;
  }
  if(0){
    FILE * fd=fopen("/tmp/awgData", "w"); 
    if(fd != NULL){
      //    for(unsigned i=0; i<numPoints;i++){
      //      fprintf(fd,"%06d   %f\n",i ,data[i] );
      for(unsigned i=0, j=0; i<numTransfers/2;i++){
	if((i<100) || (i>32768 && i<32868) || (i> 65536 && i<65636) || (i>98304 && i<98404) || (i>131000))
	  fprintf(fd,"%06d   0x%08x \n",i ,ptr[i]);
      }
      fclose(fd);
    }
  }
  sts=writeDMA(slot,AWG_MEM,fpgaAddr,numTransfers/2,ptr);
  if(ptr != NULL) 
    delete [] ptr;
  return sts;
}
/***************************************************
 * AWG_IO::StartWaveform
 ****************************************************/
void AWG_IO::StartWaveform(unsigned slot,unsigned startAddr, unsigned len, unsigned loopCount, bool log){

  if(log)
    logStatus("IN: AWG_IO::StartWaveform len=%d loopCnt=%d",len,loopCount);
  if(isDataviewerOn())
    printf("\nAWG_IO::StartWaveform len=%d loopCnt=%d\n",len,loopCount);

  WriteFPGARegister(slot,FPGA_AWG_DMA_CTRL ,(unsigned)AWG_DMA_RESET); //Reset DMA Engine

  WriteFPGARegister(slot,AWG_WAVEFORM_SADDR,startAddr);
  WriteFPGARegister(slot,AWG_WAVEFORM_LEN,len*4);
  
  if(loopCount == 0)
    WriteFPGARegister(slot,FPGA_AWG_DMA_CTRL ,(unsigned)START_AWG_CONT_LOOP); 
  else if(loopCount==1)
    WriteFPGARegister(slot,FPGA_AWG_DMA_CTRL ,(unsigned)START_AWG_SINGLE); 
  else{
    WriteFPGARegister(slot,AWG_WAVEFORM_LOOP_CNT,loopCount);
    WriteFPGARegister(slot,FPGA_AWG_DMA_CTRL ,(unsigned)START_AWG_LOOP_N);
  }

}
/***************************************************
 * AWG_IO::StopWaveform
 ****************************************************/
void AWG_IO::StopWaveform(unsigned slot, bool log){
  if(log)
    logStatus("IN: AWG_IO::StartWaveform");
  WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL,(unsigned)AWG_DMA_RESET); //Stop waveform
  WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL,0); //Stop waveform
}
/***************************************************
 * AWG_IO::Connect
 *
 * FPGA_AWG_CNTL Reg bits
 *     0-2 AWG Connection
 *       0 = disconnect
 *       1 = Connect DUT
 *       2 = Connect Src IQ
 *       4 = Connect Calibration
 *
 *     3-8 DAC Control
 *     9-11 InterpolationStages
 *    12-24 ZeroHoldCount
 ****************************************************/
void AWG_IO::Connect(unsigned slot, AWGNH_CONNECTION connection){
  unsigned data = ReadFPGARegister(slot,FPGA_AWG_CNTL,0) & 0xfffff8; //Save all bits except 0-2

  data+=connection;
  WriteFPGARegister(slot,FPGA_AWG_CNTL,data);
}
/**************************************************
 * AWG_IO::Wait
 ************************************************/
bool AWG_IO::Wait(unsigned slot, double timeoutInSeconds){
  double sampleTime = 50e-6; //Sample for busy every 50us
  unsigned ctr=1;

  if(timeoutInSeconds < sampleTime)
    sampleTime=timeoutInSeconds;
  else
    ctr=((unsigned)(timeoutInSeconds/sampleTime))+1;

  unsigned nanoWaitTime = (unsigned)(sampleTime* 1e9);
  for(unsigned i=0; i<ctr; i++){
    if(ReadFPGARegister(slot, FPGA_STATUS,AWG_WAVEFORM_COMPLETE) & AWG_WAVEFORM_COMPLETE)
      return false;
    nanoWait(nanoWaitTime);
  }
  return true;

}
/***********************************************************
 * AWG_IO::DumpStatus
 ***********************************************************/
void AWG_IO::DumpStatus(unsigned slot){
  printf("\nAWG STATUS:\n");
  printf("             Offset%c    Coffset    Gain%c    CGain       DCOut%c    DCOutC\n",'V','V','V');
  printf("             -------    -------    -----    -----       ------    ------\n");
  for (int i=0; i<DAC_CHAN_END; i++){
    switch(i)
      {
      case 0:
	printf("I_DAC       ");
	  break;
      case 1:
	printf("Q_DAC       ");
	  break;
      case 2:
	printf("I_DAC_CORR  ");
	  break;
      case 3:
	printf("Q_DAC_CORR  ");
	  break;
      default:
	break;
      };
    printf("%5.1f%c      0x%04x    ",OffsetV[i],'V',OffsetCode[i]);
    printf("%5.1f%c  0x%04x       ",GainV[i],'V',GainCode[i]);
    printf("%5.1f%c  0x%04x     \n",DCOutV[i],'V',DCOutCode[i]);
  }
  unsigned temp[2];
  double d[2];
  temp[0]=GetAdc((unsigned)slot,AWG_IO::AWG_I_DAC_DC_OUT,1);
  temp[1]=GetAdc((unsigned)slot,AWG_IO::AWG_Q_DAC_DC_OUT,1);
  d[0]=(double)temp[0];
  d[0]*=(2048/16384);
  d[0]=2.0499*d[0]-2.148;
  d[1]=(double)temp[1];
  d[1]*=(2048/16384);
  d[1]=2.0499*d[1]-2.148;
  printf("\nReadback from ADC\n     I_DAC=%4.2f \n     Q_DAC=%4.2f\n",d[0],d[1]);

  printf("\n");

}
/**********************************************************
 * AWG_IO::SetUpconverter
 **********************************************************/
void  AWG_IO::SetUpconverter(unsigned slot, DAC_SELECT dac, double freq, double SampleRate, UPCONVERTER_MODE mode){

  if(debugLog)
    fprintf(debugFD,"AWG SetUpconverter: dac=%d  mode=%d NCOFreq=%9.4fMhz sampleRate=%9.4fMhz",dac,mode,freq/1000000,SampleRate/1000000);

    SetNCOFreq(slot,dac, freq, SampleRate);

    unsigned txconfig_value = (unsigned)mode;
    txconfig_value<<=2;

    txconfig_value|=0x82;
    WriteDac(slot, dac, TXCFG_ADD, txconfig_value);


    ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/**********************************************************
 * AWG_IO::DisableUpconverter
 **********************************************************/
void  AWG_IO::DisableUpconverter(unsigned slot, DAC_SELECT dac){
  SetAwgMode(slot,DAC_NORMAL,dac);
  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
  //BOBWriteDac(slot,dac, TXCFG_ADD, 0x02);
 }
/**********************************************************
 * AWG_IO::DisableQuadraturePhaseCorrection
 **********************************************************/
void AWG_IO::DisableQuadraturePhaseCorrection(unsigned slot){
  WriteDac(slot,IQ_DAC0,PH_CORR_CTL1_ADD, 0x0);
  WriteDac(slot,CORR_DAC1,PH_CORR_CTL1_ADD, 0x0);

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/***********************************************************
 * AWG_IO::SetQuadraturePhaseCorrection
 *********************************************************/
void AWG_IO::SetQuadraturePhaseCorrection(unsigned slot, float phaseDegrees)
{

  double staticphase =  -phaseDegrees;
  unsigned unsignedphase;

  //BOB Do we need to support both Dacs?
  //BOB Following is from James
  //    if(phaseDegrees == 0)
  //    {
  //        unsignedphase = 0x80;               //Disable phase control
  //        DacWrite(0x00, 0x0A, unsignedphase);
  //
  //    }
  //    else
  //    {
  
  //TODO: This doesn't quite look correct, was based on measured phases. Need to revisit, datasheet is lacking here....
  unsignedphase = (unsigned short) ( 153.121495325*staticphase) +4096;
  
  //BOB FlipBit(&unsignedphase, 1, 12);
  unsignedphase^=0x1000;
  
  // printf("Unsigned phase = %f     %u\n",phaseDegrees, unsignedphase);
  unsigned backup = unsignedphase;

  WriteDac(slot, IQ_DAC0,PH_CORR_CTL0_ADD, backup&0xFF);
  unsignedphase >>=8;
  unsignedphase|=0x80;
  WriteDac(slot,IQ_DAC0,PH_CORR_CTL1_ADD, unsignedphase&0x9F);
  

  ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/**********************************************************
 * AWG_IO::SetGainImbalanceCorrection
 ********************************************************/
  //BOB Do we need to support both Dacs?
void AWG_IO::SetGainImbalanceCorrection(unsigned slot, float imbalance)
{
  float linearImbalance;
  float iGain = 1.0;
  float qGain = 1.0;
  unsigned unsignedgain;
  
  if(imbalance> 1.0)
    {
      
      linearImbalance =  (1.0/imbalance);   
      linearImbalance*=4095;
      
      unsignedgain = (unsigned)(linearImbalance + 0.5);  //0xFFF;
      WriteDac(slot,IQ_DAC0, DAC_A_DGAIN_LSB_ADD, unsignedgain&0xFF); //I gain
      unsignedgain>>=8;
      WriteDac(slot,IQ_DAC0,DAC_A_DGAIN_MSB_ADD, unsignedgain&0x0F);
      
      unsignedgain = 0xFFF;
      WriteDac(slot,IQ_DAC0,DAC_B_DGAIN_LSB_ADD, unsignedgain&0xFF); //Q gain
      unsignedgain>>=8;
      WriteDac(slot, IQ_DAC0,DAC_B_DGAIN_MSB_ADD,unsignedgain&0x0F);
      
      WriteDac(slot, IQ_DAC0,DAC_OUT_CTRL_ADD, 0x0C);
      
      
    } else
      {
        linearImbalance =  imbalance;
        linearImbalance*=4095;
        
        unsignedgain = 0xFFF;   
        WriteDac(slot,IQ_DAC0, DAC_A_DGAIN_LSB_ADD, unsignedgain&0xFF); //I gain
        unsignedgain>>=8;
        WriteDac(slot, IQ_DAC0,DAC_A_DGAIN_MSB_ADD, unsignedgain&0x0F);
	
        unsignedgain =  (unsigned)(linearImbalance + 0.5);  //0xFFF;
        WriteDac(slot,IQ_DAC0, DAC_B_DGAIN_LSB_ADD, unsignedgain&0xFF); //I gain
        unsignedgain>>=8;
        WriteDac(slot,IQ_DAC0, DAC_B_DGAIN_MSB_ADD, unsignedgain&0x0F);
	
        WriteDac(slot,IQ_DAC0, DAC_OUT_CTRL_ADD, 0x0C);
    }

    ReadDac(slot, CORR_DAC1, COMMON_ADD,0,false);
}
/*************************************************
 * AWG_IO::SetDigitalGain
 ************************************************/
void AWG_IO::SetDigitalGain(unsigned slot, unsigned chan,float gain){
  int iGain = (int)(gain*(float)0x7fff);

  //AWG_CNTL has many uses. Need to get current value and manipulate
  //digital gain enable bits
  unsigned AwgCntlCache=ReadFPGARegister(slot, FPGA_AWG_CNTL,0);
  unsigned gainEnable;
  FPGA_REGISTER gainRegister;
  switch(chan)
    {
    case 1:
      gainEnable = ENABLE_MAIN_I;
      gainRegister = FPGA_DAC0_I_GAIN;
      break;
    case 2:
      gainEnable = ENABLE_MAIN_Q;
      gainRegister = FPGA_DAC0_Q_GAIN;
      break;
    case 3:
      gainEnable = ENABLE_CORR_I;
      gainRegister = FPGA_DAC1_I_GAIN;
      break;
    case 4:
      gainEnable = ENABLE_CORR_Q;
      gainRegister = FPGA_DAC2_I_GAIN;
      break;
    default:
      return; //should never get here
      break;
    };
  if (iGain == 0){
    AwgCntlCache &= ~gainEnable;//Disable Digital gain on this channel
    WriteFPGARegister(slot, FPGA_AWG_CNTL, AwgCntlCache);
    return;
  }
  AwgCntlCache |= gainEnable; //Enable Digital gain on this channel
  WriteFPGARegister(slot, FPGA_AWG_CNTL, AwgCntlCache);

  WriteFPGARegister(slot, gainRegister,iGain);

  
}

/***********************************************************
 * AWG_IO::DumpDacRegister
 ***********************************************************/
void AWG_IO::DumpDacRegisters(unsigned slot,DAC_SELECT dac){
using namespace std;
  unsigned simData=0xB0B0;
  AWG_DAC_REGISTER reg;
  bool log=false;
  unsigned short data;
  char buf[2000];


  sprintf(buf,"******************** Dumping AWG dac %s for brick %d*******************\n",dac==IQ_DAC0?"IQ_DAC":"CORR_DAC",SLOT_TO_BRICK(slot));
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  sprintf(buf,"PAGE  REG   VALUE    NAME \n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  //  std::cout<<"PAGE  REG   VALUE    NAME \n";
  reg=COMMON_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8, data,"COMMON_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=TXCFG_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"TXCFG_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=PLLCFG_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"PLLCFG_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=FREQNCO_B0_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"FREQNCO_B0\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=FREQNCO_B1_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"FREQNCO_B1\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=FREQNCO_B2_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"FREQNCO_B2\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=FREQNCO_B3_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"FREQNCO_B3\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=FREQNCO_B4_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"FREQNCO_B4\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=PH_CORR_CTL0_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"PH_CORR_CTL0_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=PH_CORR_CTL1_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"PH_CORR_CTL1_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=DAC_A_DGAIN_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_DGAIN_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_A_DGAIN_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_DGAIN_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_DGAIN_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_B_DGAIN_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_DGAIN_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_B_DGAIN_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

    

  reg=DAC_OUT_CTRL_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_OUT_CTRL_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CLIPPING_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CLIPPING_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=DAC_A_OFFSET_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_OFFSET_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_A_OFFSET_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_OFFSET_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_OFFSET_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_B_OFFSET_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_OFFSET_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_B_OFFSET_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=PHINCO_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"PHINCO_LSB\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=PHINCO_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"PHINCO_MSB\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=DAC_A_GAIN1_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_GAIN1_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_A_GAIN2_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_GAIN2_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_GAIN1_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_GAIN1_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_GAIN2_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_B_GAIN2_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=DAC_A_AUX_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_AUX_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_A_AUX_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_A_AUX_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_AUX_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_B_AUX_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_B_AUX_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_B_AUX_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

    
    // ** PAGE  01 Registers*****************************************
  reg=MDS_MAIN_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_MAIN_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_WIN_PERIOD_A_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_WIN_PERIOD_A_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_WIN_PERIOD_B_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_WIN_PERIOD_B_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=MDS_MISCCNTRL0_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_MISCCNTRL0_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_MAN_ADJUSTDLY_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_MAN_ADJUSTDLY_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_AUTO_CYCLES_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_AUTO_CYCLES_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_MISCCNTRL1_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_MISCCNTRL1_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_OFFSET_DLY_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_OFFSET_DLY_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_ADJDELAY_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_ADJDELAY_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=MDS_STATUS0_ADD ;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_STATUS0_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MDS_STATUS1_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MDS_STATUS1_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=DAC_CURRENT_AUX;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_AUX\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CURRENT_0_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_0_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CURRENT_1_ADD ;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_1_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CURRENT_2_ADD; 
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_2_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CURRENT_3_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_3_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CURRENT_4_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_4_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CURRENT_5_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_5_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CURRENT_6_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CURRENT_6_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=DAC_pon_sleep_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_pon_sleep\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_CLKDIG_DELAY_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_CLKDIG_DELAY\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

   
    //** Page A Registers ****************************************
  reg=MAIN_CNTRL_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MAIN_CNTRL_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=MAN_LDCLKDEL_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MAN_LDCLKDEL_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DEBUG_LVDS_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DEBUG_LVDS\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=RST_EXT_LDCLK_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"RST_EXT_LDCLK_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=RST_EXT_DCLK_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"RST_EXT_DCLK_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DCMSU_PREDIV_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DCMSU_PREDIV_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=LD_POL_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"LD_POL_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=LD_POL_MSB_ADD ;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"LD_POL_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=LD_CNTRL_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"LD_CNTRL_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=MISC_CNTRL_ADD ;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"MISC_CNTRL_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=I_DC_LVL_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"I_DC_LVL_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=I_DC_LVL_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"I_DC_LVL_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=Q_DC_LVL_LSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"Q_DC_LVL_LSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=Q_DC_LVL_MSB_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"Q_DC_LVL_MSB_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);


  reg=TYPE_ID_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"TYPE_ID\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DAC_VERSION_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DAC_VERSION_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=DIG_VERSION_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"DIG_VERSION_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

  reg=LD_VERSION_ADD;
  data=ReadDac(slot,dac, reg,simData,log);
  data&=0xff;
  sprintf(buf,"0x%1x   0x%02x  0x%02x   %s",reg & PAGE_MASK,(reg & REG_MASK)>>8,data,"LD_VERSION_ADD\n");
  if(debugLog)
    fprintf(debugFD,"%s",buf);
  else
    printf("%s",buf);

}

void AWG_IO::InitCache(void){
#ifdef BOB
  for(int i=0; i<MAX_AWGNH_BRICKS; i++){
    for(int j=DAC_I; j<DAC_CHANNEL::DAC_CHAN_END; j++)
      PeakVoltage[i][j] = 0.0;
  }
#endif
}
void DumpCache(void){
#ifdef BOB
  for(int i=0; i<MAX_AWGNH_BRICKS; i++){
    printf("PeakVoltage Brick DAC_CHAN   Value\n");
    for(int j=DAC_I; j<DAC_CHAN_END; j++){
      printf("             %d   %s         %f\n",i+1,
	     j==0 ? "DAC_I     ":j==1 ?"DAC_Q     ":j==2?"DAC_Q_CORR":"DAC_Q_CORR",
	     CACHE.PeakVoltage[i][j]);
    }
  }
#endif
}
