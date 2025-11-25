/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "nh_synth_io.h"
#include <math.h>


unsigned SYN_IO::regCache[MAX_SYN_REGISTERS];
bool SYN_IO::debugLog=false;
bool SYN_IO::enableDelay=false;
bool SYN_IO::phaseNoiseWideOffset[2]= {true, true};
bool SYN_IO::phaseNoiseModeUpdated[2]= {false, false};
/**************************************************************
 * Synth support
 *   Misc
 ***********************************************************/
void SYN_IO::EnableLog(bool enable){
  debugLog=enable;
}
void SYN_IO::EnablePhaseNoiseWideOffset(unsigned brick, bool enable){
  phaseNoiseWideOffset[brick]=enable;
  phaseNoiseModeUpdated[brick]=true;
}
/**********************************************************
 * WriteSynthCpld
 * ReadSynthCpld
 *************************************************************/
/********************************************************
 * SYN_IO::DiagWrite/Read
 *******************************************************/
void SYN_IO::DiagWrite(unsigned slot, unsigned reg, unsigned value){
   WriteSynthCpld(slot,(SYN_CPLD_REGISTER) reg,value);
}
unsigned SYN_IO::DiagRead(unsigned slot, unsigned reg){
   if(reg>=MAX_SYN_REGISTERS)
     return 0xffffffff;;
  return  ReadSynthCpld(slot, (SYN_CPLD_REGISTER) reg,reg);
}
/********************************************************
 * SYN_IO::Write/ReadSynthCpld
 *******************************************************/
void SYN_IO::EnableDelay(bool enable){
  enableDelay=enable;
}
void SYN_IO::WriteSynthCpld(unsigned slot,SYN_CPLD_REGISTER  reg, unsigned Dout){

  if (isLogOn())
    logStatus("    IO::WriteSynthCpld  reg=0x%04x data=0x%04x",reg,Dout);

  regCache[reg]=Dout;
  WriteFPGARegister(slot,FPGA_SYNTH_DIN,(unsigned)((reg<<16)+(Dout & 0xffff)),enableDelay);
}
/****************************************************/
unsigned SYN_IO::ReadSynthCpld(unsigned slot, SYN_CPLD_REGISTER reg,unsigned simData){
  unsigned value;

  WriteFPGARegister(slot,FPGA_SYNTH_DIN,(unsigned)((reg|0x20)<<16),enableDelay);
  value=ReadFPGARegister(slot,FPGA_SYNTH_DOUT,regCache[reg]);

  if (isLogOn())
    logStatus("    IO::ReadSynthCpld  reg=0x%04x data=0x%04x",reg,value);
  return value;
}
/*****************************************************
 * SYN_IO::WriteSYNDevice
 *****************************************************/
void SYN_IO::WriteSYNDevice(unsigned slot, SYN_CPLD_REGISTER csrReg, 
			      unsigned csrData,unsigned csrLastByte,
			      SYN_CPLD_REGISTER dataReg, unsigned int data){
  if(isLogOn())
    logStatus("IN: SYN_IO:: WriteSYNDevice csrReg=0x%02x dataReg=0x%02x data = 0x%06x",csrReg, dataReg, data);

  WriteSynthCpld(slot, dataReg,(data & 0xff0000)>>16);
  WriteSynthCpld(slot, csrReg, csrData);

  WriteSynthCpld(slot, dataReg,(data & 0xff00)>>8);
  WriteSynthCpld(slot, csrReg, csrData);

  WriteSynthCpld(slot, dataReg,(data & 0xff));
  WriteSynthCpld(slot, csrReg, csrLastByte);
}

/*****************************************************
 * SYN_IO::Initialize
 *****************************************************/
void SYN_IO::Initialize(unsigned slot,bool pwrUp){

  logStatus("IN: SYN_IO::Initialize ***********************************");
  if(pwrUp){
    WriteFPGARegister(slot, FPGA_SYNTH_CLK_WAIT_REG, (unsigned)FPGA_CLK_WAIT);

    WriteSynthCpld(slot, SYN_REV_RST, 0x8000);
    WriteDDSRegister(slot, REF_DDS, SERIAL_CONFIG, 0x99); //Set DDS to 4-wire serial port mode
    WriteDDSRegister(slot, SRC_DDS, SERIAL_CONFIG, 0x99); 
    WriteDDSRegister(slot, MSR_DDS, SERIAL_CONFIG, 0x99); 
    WriteDDSRegister(slot, DUT_REF_DDS, SERIAL_CONFIG, 0x99); 

    //Set System Reference
    //  SetDDSFreq(slot, REF_DDS, 10e+6);
    SetDDSFreq(slot, REF_DDS, 10e+6); //This will produce 1.074Ghz ref freq
    WriteSynthCpld(slot,SYN_SW0, 0xfff); //Enable all amplifiers
    SYN_FREQ::DisableOutput(slot);
  }
  SYN_FREQ::DisableLjcOutput(slot);
  // SetDutDsa(slot, 0x7f); //Max attenuation  -- moved to DisableLjcOutput KL
  logStatus("LEAVING: SYN_IO::Initialize ***********************************");

}
/*****************************************************
 * SYN_IO::SetDDSFreq
 *****************************************************/
void SYN_IO::SetDDSFreq(unsigned slot, SYNTH_DDS whichDDS, double freq)
{
  uint64_t binValue;
  double ddsval=round(pow(2,48)*freq/SYSTEM_REFERENCE_FREQ);
  binValue=static_cast<uint64_t>(ddsval);

  unsigned hiBytes=binValue>>32;
  logStatus("IN: SYN_IO::SetDDSFreq dds=%s freq=%f binValue=0x%04x%08x",
	    whichDDS==REF_DDS?"REF":whichDDS==SRC_DDS? "SRS":whichDDS==MSR_DDS?"MSR":"DUT",
	    freq, hiBytes, binValue&0xffffffff);
  if(debugLog)printf("    SYN_IO::SetDDSFreq freq=%f binValue=0x%04x%08lx\n",freq, hiBytes, binValue&0xffffffff); //SPR 161389
  WriteDDSRegister(slot, whichDDS, FTW_LSB, (binValue&0xff) );
  WriteDDSRegister(slot, whichDDS, FTW2,    (binValue&0xff00)>>8);
  WriteDDSRegister(slot, whichDDS, FTW3,    (binValue&0xff0000)>>16);
  WriteDDSRegister(slot, whichDDS, FTW4,    (binValue&0xff000000)>>24);
  binValue=binValue>>32;
  WriteDDSRegister(slot, whichDDS, FTW5,    (binValue&0xff) );
  WriteDDSRegister(slot, whichDDS, FTW_MSB, (binValue&0xff00)>>8 );
 
} 
/*****************************************************
 * SYN_IO::WriteDDSRegister
 *****************************************************/
void SYN_IO::WriteDDSRegister(unsigned slot,SYNTH_DDS whichDDS, DDS_REGISTERS ddsReg, unsigned short reg_val)
{ 
    SYN_CPLD_REGISTER dds_csr, dds_dat;

    switch(whichDDS)
    {
        case(REF_DDS):
            dds_csr = REF_AD9912_csr;
            dds_dat = REF_AD9912_dat;
            break;
        case(SRC_DDS):
            dds_csr = SRC_AD9912_csr;
            dds_dat = SRC_AD9912_dat;
            break;
        case(MSR_DDS):
            dds_csr = MSR_AD9912_csr;
            dds_dat = MSR_AD9912_dat;
            break;
        case(DUT_REF_DDS):
            dds_csr = DRC_AD9912_csr;
            dds_dat = DRC_AD9912_dat;
            break;
    
        default:
            break;
    
    }
    
    unsigned int data=ddsReg<<8;
    data|=reg_val;
    WriteSYNDevice(slot, dds_csr,CMD_WRITE,CMD_WRITE_FINAL,dds_dat,data);
    WriteSynthCpld(slot, dds_csr, UPDATE_PIN_ON); //Pulse update pin on DDS
    WriteSynthCpld(slot, dds_csr, UPDATE_PIN_OFF);
}

/*****************************************************
 * SYN_IO::SetSrcFilter
 * SYN_IO::SetSrcPath
 * SYN_IO::SetMsrPath
 *****************************************************/

void SYN_IO::SetMsrPath(unsigned slot,MSR_PATH path){
  WriteSynthCpld(slot, SYN_SW2, path);
}

void SYN_IO::EndOfTest(void){
  int slot;

  logStatus("IN: SYN_IO::EndOfTest");
}
/**************************************************
 * SYN_IO::SetDutDsa
 *************************************************/
void SYN_IO::SetDutDsa(unsigned slot, unsigned value){
  if(isLogOn()) 
    logStatus("IN: SYN_IO::SetDutDsa value=%d",value);
  
   // Checks  to limit the DSA settings if they exceed max or min. So if the calculated DSA attenuation
   // value after applying calfactors is <0 then force the atten value to 0. 
   // Also, if the calculated atten setting is greater than 0x7F, force the value to 0x7F. 
   if(0 > value) value = 0;
   if(0x7F < value) value = 0x7F;  
  
  // BOB WINSTON Need to see what DSA select bit needs to be set.
  // For now turn on all 3 (0x700)
  WriteSynthCpld(slot, SYN_ATTEN, 0x700+(value&0x7f));
}
/**********************************************************************
 **********************************************************************
 *
 * SYN_FREQ class members
 *
 *********************************************************************
 **********************************************************************/


/*********************************************************************
 * SYN_FREQ::CalculateADF4351Parameters
 *  Returns true if calculations OK
 ********************************************************************/
bool SYN_FREQ::CalculateADF4351Parameters(unsigned slot, double freq, double& ratio,
				  double& N, double& return_pfd_freq, bool& use_doubler){
  if(freq < FREQ_MIN){
    logStatus("ERROR: Frequency requested is below minimum value of: %f\n", FREQ_MIN);
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested synthesizer frequency too low.", UTL_VOID, NO_SITES, "Requested Frequency", FloatS(freq), __FILE__, __LINE__);
    return false;
  }
  if(freq> FREQ_MAX){
    logStatus("ERROR: Frequency requested is above maximum value of: %f\n", FREQ_MAX);
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested synthesizer frequency to high.", UTL_VOID, NO_SITES, "Requested Frequency", FloatS(freq), __FILE__, __LINE__);
    return false;
  }
  
  //-- -----------------------------------
  //-- Figure out where to run the vco
  //-- ------------------------------------
  double divider_ratio = 1.0;
  double vco_freq;
  
  
  if(freq>SYNTH_MAX_CUTOFF_FREQ){   //--Above this freq we assume that the doubler is being used
    vco_freq     = freq/2.0;
    use_doubler=true; 
  }else{
    use_doubler=false;
    if(freq<SYNTH_MIN_FREQ){//    --Calculate the divider required and the vco freq
      double divider_ratio_fl        = SYNTH_MIN_FREQ/freq   ;     
      divider_ratio           = pow(2.0, double(round((log(divider_ratio_fl)/log(2.0))+0.5  )));
      vco_freq                = freq*divider_ratio;
      
    }
    else
      vco_freq = freq;
  }
  
     
  //-- --------------------------------
  //-- Determine N divider value and pfd_freq
  //-- --------------------------------
  unsigned brick = 0;
  if(slot == GetNHBrickSlot(2))
	 brick=1;

  double n_fl = (SYN_IO::phaseNoiseWideOffset[brick]) ? vco_freq/16.384e6 : vco_freq/44e6; // changed per SPR161359
  unsigned indx = (unsigned)round(n_fl);
  double n_used = double(indx);
  double pfd_freq = vco_freq/n_used;

  ratio=divider_ratio;
  N=n_used;
  return_pfd_freq=pfd_freq;
  return true;
}


/****************************************************************
 * SYN_FREQ::SetSrcFrequencyDiag
 *****************************************************************/
NH_IO_STATUS SYN_FREQ::SetSrcFrequencyDiag( unsigned slot,unsigned pwr,double freq, unsigned cp_curr){
  SRC_FILTER filter;
  PLL_OUTPUT_POWER synthPwr;

  if(pwr == 3)
    synthPwr=P_5DBM;
  else if(pwr == 2)
    synthPwr=P_2DBM;
  else if(pwr == 1)
    synthPwr=M_1DBM;
  else if(pwr == 0 )
    synthPwr=M_4DBM;
  else
    synthPwr=M_4DBM;



  if(freq < 500e+6)
    filter=FILT_LOW;
  else if (freq < 1e+9)
    filter=FILT_LOW_MID;
  else if (freq < 1.56e+9)
    filter=FILT_MID_HI;
  else if (freq < 3.6e+9)
    filter=FILT_MID_HI;
  else
    filter=FILT_THRU;

  SetSrcFrequency(slot, freq, synthPwr,filter,true, cp_curr);
  return NH_STS_OK;
}

/****************************************************************
 * SYN_FREQ::SetSrcFrequency
 *****************************************************************/
void SYN_FREQ::SetSrcFrequency( unsigned slot,double freq,double level){
  SRC_FILTER filter;

  //BOB Need to add support for level:
  if(freq < 500e+6)
    filter=FILT_LOW;
  else if (freq < 1e+9)
    filter=FILT_LOW_MID;
  else if (freq < 1.56e+9)
    filter=FILT_MID_HI;
  else if (freq < 3.6e+9)
    filter=FILT_MID_HI;
  else
    filter=FILT_THRU;

  SetSrcFrequency(slot, freq, M_4DBM,filter,true,7);
}

/****************************************************************
 * SYN_FREQ::SetSrcFrequency
 *****************************************************************/
void SYN_FREQ::SetSrcFrequency(unsigned slot, double freq, PLL_OUTPUT_POWER pwr, bool PDPolarity){
  SRC_FILTER filter;

  if(freq < 500e+6)
    filter=FILT_LOW;
  else if (freq < 1e+9)
    filter=FILT_LOW_MID;
  else if (freq < 1.56e+9)
    filter=FILT_MID_HI;
  else if (freq < 3.6e+9)
    filter=FILT_MID_HI;
  else
    filter=FILT_THRU;
  SetSrcFrequency(slot, freq, pwr ,filter,PDPolarity,7);

}
/****************************************************************
 * SYN_FREQ::SetSrcFrequency
 *****************************************************************/
void SYN_FREQ::SetSrcFrequency( unsigned slot,double freq, PLL_OUTPUT_POWER power_val ,SRC_FILTER  filter, bool PDPolarity, unsigned cp_curr)
{
  double divider_ratio;
  double n_used;
  double pfd_freq;
  bool use_doubler;
  bool prescaler;
  //SRC_PATH path = PATH_THRU;

  if(isLogOn())
    logStatus("IN: SYN_FREQ::SetSrcFrequency freq=%f",freq);
  if(debugLog)
    printf("    SYN_FREQ::SetSrcFrequency freq=%f\n",freq);

  if(CalculateADF4351Parameters(slot, freq, divider_ratio,n_used,pfd_freq, use_doubler)==false)
    return;
    
  double vcoFreq = n_used*pfd_freq;
  
  prescaler = true;
  //cant use the 8/9 with a N less than 75 
  //4/5 can only be used under 3.6GHz
  if(n_used<75 && vcoFreq<3.6e9)
    prescaler = false;
     
  if(isLogOn())
    logStatus("     PFD Freq = %f N Divider = %f    Divider Ratio =  %f\n", pfd_freq, n_used, divider_ratio);
  
  SetDDSFreq(slot,SRC_DDS, pfd_freq);
  ProgramADF4351( slot,SRC , (unsigned)divider_ratio , (unsigned)n_used ,pfd_freq,  power_val, cp_curr, PDPolarity, prescaler );

#ifdef BOB //Not needed  
  struct timespec slp;
  slp.tv_sec=0;
  slp.tv_nsec=10000000;//10ms
  nanosleep(&slp,NULL);
#endif  
  //  SetSrcFilter(slot, filter);
  //SetSrcPath(slot, path);
  SetSrcFilterAndPath(slot, freq);

}
/*************************************************************
 * SetMsrFrequencyDiag
 ****************************************************************/
NH_IO_STATUS SYN_FREQ::SetMsrFrequencyDiag(unsigned slot, unsigned pwr,double freq, unsigned cp_curr){

  PLL_OUTPUT_POWER synthPwr;
  if(pwr == 3)
    synthPwr=P_5DBM;
  else if(pwr == 2)
    synthPwr=P_2DBM;
  else if(pwr == 1)
    synthPwr=M_1DBM;
  else if(pwr == 0 )
    synthPwr=M_4DBM;
  else
    synthPwr=P_5DBM;

  SetMsrFrequency(slot, freq, synthPwr, cp_curr);
  return NH_STS_OK;
}

/*************************************************************
 * SYN_FREQ::SetMsrFrequency
 ************************************************************/
void SYN_FREQ::SetMsrFrequency(unsigned slot, double freq){
   SetMsrFrequency(slot,freq, P_5DBM, 7);
}
/*************************************************************
 * SYN_FREQ::SetMsrFrequency
 ************************************************************/
SYN_FREQ::RFNH_LO_DATA SYN_FREQ::SetMsrFrequency( unsigned slot, const double offset, const double freq){

   RFNH_LO_DATA lo_data;
   lo_data.if_frequency = offset;

   // adjust frequency if applicable and calculate the actual LO frequency offset
   lo_data.offset = offset;
   if ((freq + offset) > FREQ_MAX  || (freq + offset) < FREQ_MIN)
     lo_data.offset *= -1.0;

   // save LO frequecy
   lo_data.lo_frequency = freq + offset;

   // get the LO level based on the RF frequency
   lo_data.level = GetLOLevel(freq);

 
   logStatus("IN: SYN_FREQ::SetMsrFrequency offset=%f RFfreq=%f LOFreq=%f LOLevel=%f",offset, freq, lo_data.lo_frequency, lo_data.level);
   // return LO data
   return lo_data;
}
/*************************************************************
 * SYN_FREQ::SetMsrFrequency
 ************************************************************/
void SYN_FREQ::SetMsrFrequency( unsigned slot, double freq, PLL_OUTPUT_POWER power_val, unsigned cp_curr)
{
  double divider_ratio;
  double n_used;
  double pfd_freq;
  bool use_doubler;
  bool prescaler;
  MSR_PATH path = MSR_PATH_THRU;

  if(isLogOn())
    logStatus("IN: SYN_FREQ::SetMsrFrequency freq=%f",freq);
  if(debugLog)
    printf("    SYN_FREQ::SetMsrFrequency freq=%f\n",freq);

  if(CalculateADF4351Parameters(slot, freq, divider_ratio,n_used,pfd_freq, use_doubler)==false)
    return;

  if(use_doubler==true)
  {
    path=MSR_PATH_DOUBLE;
  }
 
  
  
  double vcoFreq = n_used*pfd_freq;
  prescaler = true;
  //cant use the 8/9 with a N less than 75 
  //4/5 can only be used under 3.6GHz
  if(n_used<75 && vcoFreq<3.6e9)
    prescaler = false;
    

  SetMsrPath(slot,path);     
  
  if(isLogOn())
    logStatus("       PFD Freq = %f       N Divider = %f    Divider Ratio =  %f\n", pfd_freq, n_used, divider_ratio);

  SetDDSFreq(slot,MSR_DDS, pfd_freq);
//  ProgramADF4351(slot, MSR , (unsigned)divider_ratio , (unsigned)n_used ,pfd_freq,  power_val, 7, true, prescaler);
  ProgramADF4351(slot, MSR , (unsigned)divider_ratio , (unsigned)n_used ,pfd_freq,  power_val, cp_curr, true, prescaler);
}

/**************************************************************
 * SYN_FREQ::ProgramADF4351
 ***************************************************************/
void SYN_FREQ::ProgramADF4351( unsigned slot, SYNTH_SEL pll  , unsigned rf_divide_value , unsigned n_val, double pfd_freq, PLL_OUTPUT_POWER synth_pwr, 
							   unsigned cp_current, bool enabled, bool prescaler)
{
  if(isLogOn())
     logStatus("IN: SYN_FREQ::ProgramADF4351 divide_value=0x%08x N=0x%08x freq=%f pll=%d",rf_divide_value,n_val,pfd_freq,pll);

    if((n_val>65536)||(n_val<23))
    {
        fprintf(stderr, "ProgramSynth ERROR. Invalid N\n");
        return;
    }

    if((rf_divide_value>64)||(rf_divide_value<1)||((rf_divide_value%2 !=0)&&(rf_divide_value !=1)))
    {
        logStatus("ERROR: ProgramSynth ERROR. Invalid RF Divider\n");
        return;
    }

    if(cp_current > 15)
    {
        logStatus("ERROR: ProgramSynth ERROR. Invalid CP Current\n");    
        return;
    }
    
    unsigned int reg0, reg1, reg2, reg3, reg4, reg5;
    
    reg5 = 0x00580005;
    reg4 = 0x00850024;
    reg4 |= synth_pwr<<3;
    reg4 |= ((unsigned int)(log2(rf_divide_value)))<<20;
    
    reg3 = 0x0040025B;
    reg2 = 0x00000102;
    reg2 |= (cp_current&0xF)<<9;
    if(enabled)
        reg2 |=0x40;
    
    
    unsigned modulus = (unsigned)(pfd_freq/(pfd_freq/(double)rf_divide_value));
    reg1 = 0x00008001;
    reg1 |= modulus<<3;
    if(prescaler) reg1 |= 1<<27; //8/9 prescaler for RF freq > 3.6GHz
    
    reg0 = 0;
    reg0 |= n_val<<15;
    
    //if(debugLog){
    if(getenv("LOG_ADF") != NULL){
      printf("      ProgramADF4351: %s div_val =%d n_val=%d pfd_freq=%f cp_current=%d enabled=%d, 8/9 prescaler %s\n",
	     pll==SRC?"SRC":"MSR",rf_divide_value,n_val,pfd_freq,cp_current,enabled, prescaler?"T":"F");
      printf("        Reg0=0x%08x Reg1=0x%08x Reg2=0x%08x Reg3=0x%08x Reg4=0x%08x Reg5=0x%08x \n",
	     reg0,reg1,reg2,reg3,reg4,reg5);		// 32_to_64_porting
    }
    //Writes need to be done in this order
    WriteADF4351Register( slot,  pll,  reg5, true, false);//Tell it first reg so it can Turn off output
    WriteADF4351Register( slot,  pll,  reg4, false, false);
    WriteADF4351Register( slot,  pll,  reg3, false, false);
    WriteADF4351Register( slot,  pll,  reg2, false, false);
    WriteADF4351Register( slot,  pll,  reg1, false, false);
    WriteADF4351Register( slot,  pll,  reg0, false, true);//Tell it last reg so it can enable output

	//Update the PhaseNoiseMode Update flag
	unsigned brick = (slot == GetNHBrickSlot(2))? 1 : 0;
	SYN_IO::PhaseNoiseModeUpdateComplete(brick);
}
/*****************************************************
 *SYN_FREQ::WriteADF4351Register
 ***************************************************/
void SYN_FREQ::WriteADF4351Register(unsigned slot, SYNTH_SEL device, unsigned int value, bool firstWrite, bool lastWrite)
{

  if(isLogOn())
    logStatus("IN:  SYN_FREQ::WriteADF4351Register reg=0x%02x value=0x%08x device=%d",value&0x7,value,device);
  SYN_CPLD_REGISTER     datHiReg;
  SYN_CPLD_REGISTER     datLoReg;

  unsigned assertCE = ADF4351_WE | ADF4351_CE;
  unsigned do_write = ADF4351_WE | ADF4351_CE | ADF4351_WRITE;
  unsigned rfOn     = ADF4351_WE | ADF4351_CE | ADF4351_PDWN;
  unsigned busy_bit;
  unsigned sim_data=0;

  if(device == SRC){
    busy_bit=ADF4351_SRC_BUSY;
    datHiReg=ADF4351_SRC_DATH;
    datLoReg=ADF4351_SRC_DATL;
  }else{
    busy_bit=ADF4351_MSR_BUSY;
    datHiReg=ADF4351_MSR_DATH;
    datLoReg=ADF4351_MSR_DATL;
  }
  
  unsigned status;
  unsigned tries=0;
  do{  //Wait for device to be not busy
    status=ReadSynthCpld(slot,ADF4351_CSR,sim_data); //Read data from FPGA to get busy bit
  }while( ( (status & busy_bit) !=0) && (tries++<100) );
  if(tries>=99){
    logStatus("ERROR: ADF4351 is busy");//BOB need to return error
    return;
  }
  if(firstWrite){
    WriteSynthCpld (slot, ADF4351_CSR  , assertCE<<device);//Turn on CE and leave it on or chip will power down, Turn off RF Output
  }
  WriteSynthCpld(slot, datHiReg, (value& 0xffff0000)>>16);
  WriteSynthCpld(slot, datLoReg, value & 0xffff);
  WriteSynthCpld(slot, ADF4351_CSR, do_write<<device);

  if(lastWrite){
    tries=0;
    do{  //Wait for not busy so we can turn off CE
      status=ReadSynthCpld(slot,ADF4351_CSR,sim_data); //Read data from FPGA to get busy bit
    }while( ( (status & busy_bit) !=0) && (tries++<100) );
    if(tries>=99){
      logStatus("ERROR: ADF4351 is busy");//BOB need to return error
      return;
    }
    WriteSynthCpld(slot, ADF4351_CSR,rfOn <<device); //turn off CE and Turn on RF output
  } 
}
/*****************************************************************
 * SYN_FREQ::DisableOutput
 *******************************************************************/
void SYN_FREQ::DisableOutput(unsigned slot){
    SetMsrFrequency(slot, 35e6, M_4DBM);
    SetSrcFrequency(slot, 35e6, M_4DBM);
    WriteSynthCpld( slot, ADF4351_CSR, (ADF4351_WE|ADF4351_CE)<<SRC);//Turn of RF output
    WriteSynthCpld( slot, ADF4351_CSR, (ADF4351_WE|ADF4351_CE)<<MSR);//Turn of RF output
}

void SYN_FREQ::DisableLjcOutput(unsigned slot){
      SetDDSFreq(slot, SYN_IO::DUT_REF_DDS, 400e+6); 
      SetDutDsa(slot, 0x7f); // MAX attenuation
      SYN_IO::WriteDDSRegister(slot, SYN_IO::DUT_REF_DDS, SYN_IO::PD_FUND_DDS, 0x40); // turn off the Fundamental bit 7 of register 0x13 AD9912 
     
}

void SYN_FREQ::EnableLjcOutput(unsigned slot){
      SYN_IO::WriteDDSRegister(slot, SYN_IO::DUT_REF_DDS, SYN_IO::PD_FUND_DDS, 0x00); // turn on the Fundamental bit 7 of register 0x13 AD9912 
}

/*****************************************************************
 * SYN_FREQ::SetSrcFilterAndPath
 ******************************************************************/
void SYN_FREQ::SetSrcFilterAndPath(unsigned slot,double freq){
  SRC_FILTER filter;
  SRC_PATH path;


  if (freq>SYNTH_MAX_CUTOFF_FREQ){
    path    = PATH_DOUBLE;
    filter  = FILT_HI;
  }else if( (freq>SYNTH_MAX_FILTER_FREQ) && (freq<=SYNTH_MAX_CUTOFF_FREQ)){
    path    = PATH_THRU;
    filter  = FILT_THRU;
  }else if (freq<=SYNTH_MAX_FILTER_FREQ){
    path    = PATH_THRU;
    if      ( freq >  SYNTH_SRC_Filter4 )                                   //--Above this freq we assume that the doubler is being used
      filter  = FILT_THRU;
    else if (( freq <= SYNTH_SRC_Filter4 ) && ( freq >= SYNTH_SRC_Filter3 )) //--Above this freq we assume that the doubler is being used
      filter  = FILT_HI;
    else if (( freq <= SYNTH_SRC_Filter4 ) && ( freq >= SYNTH_SRC_Filter2 )) //--Above this freq we assume that the doubler is being used
      filter  = FILT_MID_HI;
    else if (( freq <= SYNTH_SRC_Filter4 ) && ( freq >= SYNTH_SRC_Filter1 )) //--Above this freq we assume that the doubler is being used
      filter  = FILT_LOW_MID;
    else if ( freq <= SYNTH_SRC_Filter1 )                                   //--Above this freq we assume that the doubler is being used
      filter  = FILT_LOW;
    else
      filter  = FILT_THRU;            
  }
  switch(filter)
    {
    case(FILT_THRU):
      WriteSynthCpld(slot,SYN_SW1,0xAAAF   );     
      break;
    case(FILT_LOW):
      WriteSynthCpld(slot,SYN_SW1, 0xAABA   ); 
      break;
    case(FILT_LOW_MID):   
      WriteSynthCpld(slot,SYN_SW1, 0xAEFA   );
      break;
    case(FILT_MID_HI):
      WriteSynthCpld(slot,SYN_SW1, 0xAFEA   );
      break;
    case(FILT_HI):
      WriteSynthCpld(slot,SYN_SW1, 0xABAA   );
      break;
    default:    
      break;
    }
  switch(path)
    {
    case(PATH_THRU):
      WriteSynthCpld(slot,SYN_SW1,  0xF000   );      
      break;     
    case(PATH_DOUBLE):
      WriteSynthCpld(slot,SYN_SW1,  0xA000   );  
      break;
    default:
      break;
    }
}
/*****************************************************************
 * SYN_FREQ::SetSrcFilterAndPath
 ******************************************************************/
void SYN_FREQ::SetSrcFilterAndPath(unsigned slot, unsigned path){

  switch(path & 0xAFFF)
    {
    case(FILT_THRU):
      WriteSynthCpld(slot,SYN_SW1,0xAAAF   );     
      break;
    case(FILT_LOW):
      WriteSynthCpld(slot,SYN_SW1, 0xAABA   ); 
      break;
    case(FILT_LOW_MID):   
      WriteSynthCpld(slot,SYN_SW1, 0xAEFA   );
      break;
    case(FILT_MID_HI):
      WriteSynthCpld(slot,SYN_SW1, 0xAFEA   );
      break;
    case(FILT_HI):
      WriteSynthCpld(slot,SYN_SW1, 0xABAA   );
      break;
    default:    
      break;
    }
  switch(path & 0xF000)
    {
    case(PATH_THRU):
      WriteSynthCpld(slot,SYN_SW1,  0xF000   );      
      break;     
    case(PATH_DOUBLE):
      WriteSynthCpld(slot,SYN_SW1,  0xA000   );  
      break;
    default:
      break;
    }
}
/*************************************************
 * RF32_DATA::GetLOLevel()
 * returns LO generator level based on RF frequency
 *****************************************************/
double SYN_FREQ::GetLOLevel(const double frequency)
{
#ifdef BOB //Need to implement something like the following
  // LO genarator levels in dB in steps of 100MHz
  const double levels[RF32_LO_LEVELS] = {  0.0,  1.8,  9.6,  4.9,  3.0,  2.3,  2.2,  2.4,  2.7,  2.9,  
                                           3.1,  3.3,  3.6,  3.9,  4.1,  4.2,  4.9,  5.1,  5.1,  5.6,  
                                           5.9,  6.9,  6.7,  7.2,  7.9,  8.9,  9.3, 10.2, 10.9, 11.2,  
					   -2.8, -2.0, -1.1, -1.0, -0.2,  0.7,  1.8,  2.4,  2.6,  4.0,  
                                           4.0,  4.2,  4.4,  4.6,  4.8,  5.0,  5.2,  5.4,  5.6,  5.8,  
                                           6.0,  6.2,  6.4,  6.6,  6.8,  7.0,  7.2,  7.4,  7.6,  7.8,  
                                           8.0,  8.5,  9.0,  9.5, 10.0, 10.5, 11.0, 11.5, 12.0, 12.5,  
					   13.0, 13.5, 14.0, 14.5, 15.0, 15.5, 16.0, 16.5, 17.0, 17.5, 18.0 };
  
  // define level index
  unsigned short index  = (unsigned short)(frequency / RF32_LO_FREQUENCY_STEP);

  // adjust index if discontinuity
  if ((frequency > (RF32_LO_MUX_SWITCH_FREQUENCY_1 - RF32_LO_FREQUENCY_STEP) && frequency < RF32_LO_MUX_SWITCH_FREQUENCY_1) || 
      (frequency > (RF32_LO_MUX_SWITCH_FREQUENCY_2 - RF32_LO_FREQUENCY_STEP) && frequency < RF32_LO_MUX_SWITCH_FREQUENCY_2) )
    index--;
  
  // get frequencies and levels based on indexes
  double frequency1 = (double)index * RF32_LO_FREQUENCY_STEP;
  double frequency2 = (double)(index + 1) * RF32_LO_FREQUENCY_STEP;
  double level1 = levels[index];
  double level2 = levels[index+1];
  
  // return level
  return ((level2 - level1) * (frequency - frequency1) / (frequency2 - frequency1) + level1);
#endif
  return 4;
}

/*****************************************************
 * SYN_IO::GetAdc
 ***************************************************/
unsigned SYN_IO::GetAdc(unsigned slot, RFNHSynthAdcS sel, unsigned averages){
  unsigned muxInput;
  unsigned int   readback,value=0; 
  unsigned simData=0xc000+(sel.GetScalarValue()*1000);//So we get value for simulation
  static bool firstPassBrick1=true;
  static bool firstPassBrick2=true;
  unsigned thisBrick=0;

  if(slot == GetNHBrickSlot(1))
     thisBrick=1;
  else if(slot == GetNHBrickSlot(2))
    thisBrick=2;

  if(sel < P7_LAN1){
//    WriteSynthCpld(slot, SYN_SW2, 0xA0);
    WriteSynthCpld(slot, SYN_SW2, 0xE0);    //Enable only one of the two external switches
    muxInput=(unsigned)sel;
  }else if(sel < P5VA){
    WriteSynthCpld(slot, SYN_SW2, 0xE0);
    muxInput= ((unsigned) sel- (unsigned) P7_LAN1)<<4;
    muxInput +=7;
  }else{
    WriteSynthCpld(slot, SYN_SW2, 0xB0);
    muxInput= ((unsigned) sel- (unsigned)P5VA )<<4;
    muxInput +=7;
  }
  bool detOn=false;
  if(sel == DET_TS || sel == DET_RFS){
    WriteSynthCpld(slot, SYN_AD8318_CSR, 0x2B); //AD8318_ENBIT_0 enabled, devices 1,2 disabled
    detOn=true;
  }else if(sel == DET_TL || sel == DET_RFL){
    WriteSynthCpld(slot, SYN_AD8318_CSR, 0x2E); //AD8318_ENBIT_1 enabled, devices 0,2 disabled
    detOn=true;
  }else if(sel == DET_TM || sel == DET_RFM){
    WriteSynthCpld(slot, SYN_AD8318_CSR, 0x3A); //AD8318_ENBIT_2 enabled, devices 0,1 disabled
    detOn=true;
  }


  if(isLogOn())
    logStatus("IN: SYN_IO::GetAdc sel=%d muxInput=0x%04x",sel.GetScalarValue(),muxInput);


  value=0;
  ////
  //Not sure why but first reading takes about 80ms before it becomes valid
  //Put in 150ms delay for margin
  WriteSynthCpld(slot, SYN_ADC_CFGA, muxInput); //Initiate conversion
  if( ( (thisBrick == 1) && firstPassBrick1) ||  ((thisBrick==2) &&firstPassBrick2))
    msecWait(150); 
  else
    msecWait(5);    // Fails at 20us passes at 2ms. Set to 5ms for margin

  WriteSynthCpld(slot,SYN_ADC_DATA, 0x0);        //Request sample
  usecWait(20);    //Need some delay in here. If removed, get failures. With 5us delay passes. Use 20usec as margin
  readback = ReadSynthCpld(slot,SYN_ADC_DATA,simData );

  value =  (readback&0x3FFF);
 


  ////
#ifdef BOB

  WriteSynthCpld(slot, SYN_ADC_CFGA, muxInput); //Initiate conversion
  if( ( (thisBrick == 1) && firstPassBrick1) ||  ((thisBrick==2) &&firstPassBrick2))
    msecWait(200); //1st time through wait for reference voltage to stablize
  else
    usecWait(600); //Seems to take 100us-200us for muxes/detectors to stabalize 600us should cover it

  WriteSynthCpld(slot, SYN_ADC_CFGA, muxInput); //Initiate conversion
  usecWait(10);
  
  for(unsigned j=0; j<averages; j++)
    {
      for(int i=0; i<100; i++)//Should never exceed this loop
	WriteSynthCpld(slot,SYN_ADC_DATA, 0x0);        //Request sample
      usecWait(20);    //Need some delay in here. If removed, get failures. With 5us delay passes. Use 20usec as margin
      for(int i=0; i<100; i++)//Should never exceed this loop
	{
	  readback = ReadSynthCpld(slot,SYN_ADC_DATA,simData );
	  if((readback&0xC000) == 0xc000)
	    break ;
	}
      value+=  (readback&0x3FFF);
    }
#endif
  if(detOn)
    WriteSynthCpld(slot, SYN_AD8318_CSR, 0x2A);//Turn them off

  if(thisBrick == 1) 
    firstPassBrick1=false;
  if(thisBrick == 2) 
    firstPassBrick2=false;
  
  //  return(value/averages);
  return value;
 
}










