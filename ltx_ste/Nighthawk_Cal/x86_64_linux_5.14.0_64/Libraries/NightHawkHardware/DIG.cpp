#include "DIG.h"
#include "NightHawkControl.h"
#include "ModDemodMath.h"
#include <math.h>


#include "UnisonDiag.h"


NhDig::NhDig()
{
    fs_cache = 0.0;
    Npoints_cache =0;
    Naverages_cache = 0;
    raw_waveform_exists = false;
    raw_waveform.Clear();
    float_waveform.Clear();
    
    
    
    fw_ver  = readRegValue(0x500);
   // printf("Firmware Rev = %x\n", fw_ver);
 
    //0,2,1,3
    digchan_to_index_map.clear();
    digchan_to_index_map[DIG_CHAN_1] = 0;
    digchan_to_index_map[DIG_CHAN_2] = 2;
    digchan_to_index_map[DIG_CHAN_3] = 1;
    digchan_to_index_map[DIG_CHAN_4] = 3;
    
    
    //Possibly new firmware
    digchan_to_index_map.clear();
    digchan_to_index_map[DIG_CHAN_1] = 3;
    digchan_to_index_map[DIG_CHAN_2] = 2;
    digchan_to_index_map[DIG_CHAN_3] = 1;
    digchan_to_index_map[DIG_CHAN_4] = 0;
     
    chantoadd[DIG_CHAN_1] = 0; 
    chantoadd[DIG_CHAN_2] = 2;
    chantoadd[DIG_CHAN_3] = 4;
    chantoadd[DIG_CHAN_4] = 6;
    chantoadd[DIG_CHAN_ALL] = 0xF;

    EnableAdcOutputs();    
    
    
   calDcNullIntercept[0]= 0.3 ;
   calDcNullIntercept[1]= 0.3 ;
   calDcNullIntercept[2]= 0.3 ;
   calDcNullIntercept[3]= 0.3 ;
   
   
   
   
   calDcNullSlope[0]= -11.77;
   calDcNullSlope[1]= -11.77;
   calDcNullSlope[2]= -11.77;
   calDcNullSlope[3]= -11.77;
   calibrationRan = false;
    AdcOutputsAreEnabled = false;

    Initialize();


}
NhDig::~NhDig()
{
    DisableAdcOutputs();




}
void NhDig::SetDCODelay(const DigChannel &chan, const unsigned &delay)
{
    unsigned delayused = delay;
    if(delay > 31)
    {
        printf("ERROR:: DCO Delay too large! Setting to MAX\n");
        delayused = 31;
    }
    ADC_Write_DigReg((unsigned)chan-1,0x17, delayused);




}
void NhDig::EnableAdcOutputs()
{

    //From Rich
    //Write to Reg 14 of ADC CH2 to Enable Data Outputs
#if ENABLE_DISABLE_ADC    
    ADC_Write_DigReg(0,0x14,0x41); // This will set Enable the Data Output bits
    ADC_Write_DigReg(1,0x14,0x41); // This will set Enable the Data Output bits
    ADC_Write_DigReg(2,0x14,0x41); // This will set Enable the Data Output bits
    ADC_Write_DigReg(3,0x14,0x41); // This will set Enable the Data Output bits
    TIME.Wait(500ns);
#endif
 
    

AdcOutputsAreEnabled = true;

    
}
void NhDig::DisableAdcOutputs()
{
    //From Rich
#if ENABLE_DISABLE_ADC
    ADC_Write_DigReg(0,0x14,0x51); // This will set the Data Output bits to Hi-Z Mode
    ADC_Write_DigReg(1,0x14,0x51); // This will set the Data Output bits to Hi-Z Mode
    ADC_Write_DigReg(2,0x14,0x51); // This will set the Data Output bits to Hi-Z Mode
    ADC_Write_DigReg(3,0x14,0x51); // This will set the Data Output bits to Hi-Z Mode
    TIME.Wait(500ns);
#endif
 
AdcOutputsAreEnabled = false;


}
void NhDig::ConnectToIf()
{
    
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x10, 0xFFAA) ;    
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x11, 0xAAFF ) ;     
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x12, 0xAAFF) ;  
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x13, 0xFFFF) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x14, 0xAAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x15, 0xAAFF) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x16, 0xAAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x17, 0xEAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x18, 0xAAFF) ;



}
void NhDig::Initialize()
{

  //  printf("DIG::Initialize()\n");
  


//    RFDIAG.SetNighthawkDigPath( CONN_IF, 1);
//    RFDIAG.SetNighthawkDigPath( CONN_IF, 2);
//    RFDIAG.SetNighthawkDigPath( CONN_IF, 3);
//    RFDIAG.SetNighthawkDigPath( CONN_IF, 4);
    
    
//    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 1);
//    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 2);
//    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 3);
//    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 4);
    
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x10, 0xFFAA) ;    
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x11, 0xAAFF ) ;     
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x12, 0xAAFF) ;  
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x13, 0xFFFF) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x14, 0xAAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x15, 0xAAFF) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x16, 0xAAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x17, 0xEAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,0x18, 0xAAFF) ;

    SetSampleRate(81.92MHz);
    
    SetDCODelay(DIG_CHAN_1, 10);
    SetDCODelay(DIG_CHAN_2, 10);
    SetDCODelay(DIG_CHAN_3, 10);
    SetDCODelay(DIG_CHAN_4, 10);

    fs_cache = 0.0;
    Npoints_cache =0;
    Naverages_cache = 0;
    raw_waveform_exists = false;

    raw_waveform.Clear();
    float_waveform.Clear();
    
    
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x87C, 0x0);  //ADC_TRIG_SEL. 0x0 = everything trig by chan0 cpu trig
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x880, 0x1); //CPU TRIG for channel 0
    
   
    EnableAdcOutputs();


     SetDecimation(0.0, 1);

    Calibrate();   
    SetIFDcNull();
    



}
void NhDig::DumpRelays()
{

std::cout<< std::hex <<"ADC_SW0 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x10)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW1 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x11)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW2 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x12)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW3 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x13)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW4 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x14)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW5 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x15)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW6 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x16)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW7 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x17)<<std::endl<<std::endl;
std::cout<< std::hex <<"ADC_SW8 = 0x"<<RFDIAG.ReadNighthawkDigReg(RF_BRICK_1,0x18)<<std::endl<<std::endl;



}

void NhDig::SetCalDac(DigChannel chan, double voltage)
{
    unsigned DAC_Bit_Value = int(voltage/8.192*65535+32768+0.5);
    unsigned LSB_Value = DAC_Bit_Value & 0xff;
    unsigned MSB_Value = DAC_Bit_Value >> 8;
   
    unsigned chanval = chantoadd[chan]&0xF;
    chanval|=0x30;
    
    //printf("Chanval = %x\n", chanval);

    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x30); //Set the DAC SPan to +/-4.096V
    //TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x9, 0x2f);
   // TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x04);
  // TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x9, 0x00);
  // TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x04);
   // TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x9, 0x03);
  // TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x06);
  /////  TIME.Wait(10ms);
//RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x9, 0x3f);
RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x9, chanval);
//TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x04);
//  TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x9, MSB_Value); //Set the DAC Output Level wrt +/-8192
 // TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x04);
// TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x9, LSB_Value);
// TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x06);
 //TIME.Wait(10ms);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x8, 0x20);



 
 
}
void NhDig::Calibrate()
{
    calibrationRan = false;
   // printf("DIG::Calibrate IF DC()\n");
    FloatS FS = 80MHz;
    UnsignedS N = 8192;
    FloatS1D cap(N);
    FloatS1D capall(N*4); 
    std::vector<double> measVolts[4], forcedVolts[4];
    FloatS avgVal;
    SetSampleRate(FS);
    ConnectToIf();
    
    
    for(unsigned i = 0;i<4;i++)
    {
        measVolts[i].clear();
        forcedVolts[i].clear();
    }
    for(double voltage = -2.0; voltage<=2.0; voltage+=0.25)
    {

        SetCalDac(DIG_CHAN_ALL, voltage);
        TIME.Wait(10ms);    
    
        bool timedout =  StartCapture(N, 1, 1s);   
        if(!timedout)   
        {
            ReadWaveform(DIG_CHAN_1  , N, cap);
            VP.Pick(cap, 0,1, capall, 0, 4, N);      
            ReadWaveform(DIG_CHAN_2  , N, cap);
            VP.Pick(cap, 0,1, capall, 1, 4, N);
            ReadWaveform(DIG_CHAN_3  , N, cap);
            VP.Pick(cap, 0,1, capall, 2, 4, N);
            ReadWaveform(DIG_CHAN_4  , N, cap);
            VP.Pick(cap, 0,1, capall, 3, 4, N);
       
        }else
        {
            fprintf(stderr, "ERROR:: DIG CAL FAILED!\n");
            return;
        }
    
    
   
        for(unsigned i = 0;i<4;i++)
        {
            avgVal  = VP.Sum(capall.Slice(i, capall.GetSize()-1),4, N)/FloatS((double)N);            
            //printf("AvgCal[%u] = %f\n", i, avgVal.GetScalarValue());
            measVolts[i].push_back(avgVal);
            forcedVolts[i].push_back(voltage);
                         
        }
    }
    
    
    for(unsigned i = 0;i<4;i++)
    {
        LeastSquaresFit ( forcedVolts[i],measVolts[i], calDcNullSlope[i], calDcNullIntercept[i]);
 //printf("Cal Slope = %f\n", calDcNullSlope[i]);
 //printf("Cal Intercept = %f\n", calDcNullIntercept[i]);
    
    
    }
    
    calibrationRan = true;
}
double NhDig::GetDcNullVoltage(DigChannel chan)
{
    double intercept = calDcNullIntercept[((unsigned)chan) - 1];

    return(intercept);
}

void NhDig::SetIFDcNull()
{

    
    SetCalDac(DIG_CHAN_1, calDcNullIntercept[0]);
    SetCalDac(DIG_CHAN_2, calDcNullIntercept[1]);
    SetCalDac(DIG_CHAN_3, calDcNullIntercept[2]);
    SetCalDac(DIG_CHAN_4, calDcNullIntercept[3]);
    
    
    
    

}

void NhDig::SetSampleRate(double fs)
{
//printf("Sample rate = %f\n", fs);
    RFDIAG.SetNighthawkDigSampleRate(RF_BRICK_1, fs);
    fs_cache = fs;
}
//FOR API Format #1
//Digital downconverter disabled
//Automatic selection of decimation
void NhDig::StartDigitizer(double FS, unsigned Npts, unsigned Naverages)
{

   // RFDIAG.ClearNighthawkWaveformMemory(RF_BRICK_1); //Jan 4, 2013

    double minDigFs = 62.5e6;   //mimimum sample clock freq without decimation. ADC clock will run in the 62.5MHz to 125MHz octave when possible
    unsigned maxDecimation = 256; //We have 8 stages of hardware
    double minUserFs = minDigFs/(double)maxDecimation; //Minimum FS that the user is allowed to program
    
    if(FS<minUserFs)
    {
        fprintf(stderr, "NhDig::StartDigitizer ERROR->Sample rate (%f) is too low. Minimum FS is %f\n", FS, minUserFs);
        return;   
    }
    if(FS>125MHz)
    {
        fprintf(stderr, "NhDig::StartDigitizer ERROR->Sample rate (%f) is too High. Maximum FS is 125MHz\n", FS);
        return; 
    }
    
    //Calculate decimation ratio and sample clock freq
    double deciRatioFrac=0;
    double deciStagesFrac =0;
    double deciStages=0;
    double sampleClock=0;
    double deciRatio = 1;
    
    if(FS<=minDigFs)
    {
        deciRatioFrac = minDigFs/FS;
        deciStagesFrac = log2(deciRatioFrac);
        deciStages = ceil(deciStagesFrac);
        deciRatio = pow(2, deciStages);
        sampleClock = FS*deciRatio;
        
        if((sampleClock == minDigFs) && deciStages<8)     //Force the 62.5MHz case use 1 stage
        {
            sampleClock*=2.0;
            deciRatio*=2;
            deciStages++;
        }
        
    }
    else    //No decimation required
    {
        sampleClock = FS;
        deciStages = 0;
        deciRatio = 1;
    }
  
//    printf("Deci Ratio Frac = %f   Deci Stages Frac = %f DeciStages = %f SampleClock = %f\n", deciRatioFrac, deciStagesFrac, deciStages, sampleClock);

    SetSampleRate(sampleClock);
   // TIME.Wait(10ms);     //Not needed..debug
    
    //Setup and start digitizer. Disable the DDC by setting the NCOFreq to zero
    StartDigitizer(sampleClock, (unsigned)deciRatio, 0.0, Npts, Naverages);

}

//For API Format #3
//Manual selection of sample clock ,decimation ratio, etc etc
//ClockFreq is "Converter rate"
void NhDig::StartDigitizer(double FS, unsigned Npts, unsigned Naverages, double Carrier, DigFreqType type, double LoOrIfFreq)
{
    double DdcLoFreq = LoOrIfFreq;
    if(type == DIG_FREQ_IF)
        DdcLoFreq = Carrier-LoOrIfFreq;
        
    double minDigFs = 62.5e6;   //mimimum sample clock freq without decimation. ADC clock will run in the 62.5MHz to 125MHz octave when possible
    unsigned maxDecimation = 256; //We have 8 stages of hardware
    double minUserFs = minDigFs/(double)maxDecimation; //Minimum FS that the user is allowed to program
    
    if(FS<minUserFs)
    {
        fprintf(stderr, "NhDig::StartDigitizer ERROR->Sample rate (%f) is too low. Minimum FS is %f\n", FS, minUserFs);
        return;   
    } 
        
    //Calculate decimation ratio and sample clock freq
    double deciRatioFrac=0;
    double deciStagesFrac =0;
    double deciStages=0;
    double sampleClock=0;
    double deciRatio = 1;
    
    if(FS<=minDigFs)
    {
        deciRatioFrac = minDigFs/FS;
        deciStagesFrac = log2(deciRatioFrac);
        deciStages = ceil(deciStagesFrac);
        deciRatio = pow(2, deciStages);
        sampleClock = FS*deciRatio;
        
    }
    else    //No decimation..Oh No!
    {
        fprintf(stderr, "ERROR--> At least one stage of decimation is required when using the DDC!\n");
        return;
    }
    StartDigitizer(sampleClock, (unsigned)deciRatio, DdcLoFreq, Npts, Naverages);  
    
}

//For API format #4. DDC enabled, manual selection of decimation
void NhDig::StartDigitizer(double clockFreq, unsigned deciRatio, unsigned Npts, unsigned Naverages, double Carrier, DigFreqType type, double LoOrIfFreq)
{
    double DdcLoFreq = LoOrIfFreq;
    if(type == DIG_FREQ_IF)
        DdcLoFreq = Carrier-LoOrIfFreq;
           
   StartDigitizer(clockFreq, (unsigned)deciRatio, DdcLoFreq, Npts, Naverages);  
    
}

void NhDig::StartDigitizer(double clockFreq, unsigned deciRatio, double NCOFreq, unsigned Npts, unsigned Naverages)
{
    //EnableAdcOutputs();       //Dont need this anymore!!!!!
    
    RFDIAG.ClearNighthawkWaveformMemory(RF_BRICK_1); //Jan 4, 2013
    if(clockFreq<40MHz)
    {
        fprintf(stderr, "NhDig::StartDigitizer-->ERROR, clockFreq Below 40MHz. Returning!!! \n");
        return; 
    }
    if(clockFreq>125MHz)
    {
        fprintf(stderr, "NhDig::StartDigitizer-->ERROR, clockFreq Above 125MHz. Returning!!! \n");
        return; 
    }
    
    bool complexCapture = false;
    if(NCOFreq != 0.0)
    {
        Npts*=2;        //If NCOfreq is set to something, we are complex and must retrieve 2x num points 
        complexCapture = true;
    }
    Npoints_cache = Npts;
    Naverages_cache = Naverages;
    raw_waveform_exists = false;
    raw_waveform.Clear();

   
    SetSampleRate(clockFreq);
    TIME.Wait(10ms);
    
 //#ifdef USE_JAMES_STUFF   
    
    ///////////////////////////////////////////////////////
    //Set Real Or Complex Mode 
    //Real if NCOfreq is set to 0, complex otherwise
    //////////////////////////////////////////////////////
    //real mode
    if(!complexCapture)
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x80C, 0);
    else    //Complex Mode
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x80C, 1);


    ////////////////////////////////////////////
    //Compute and set the NCO freq
    ////////////////////////////////////////////
    unsigned long long ncoTuningWord;
    double absNcoFreq = fabs(NCOFreq);
    double remainder = fmod(absNcoFreq, clockFreq);
    double ncoWordFloat = round(pow(2, 48) * (remainder/clockFreq));
    ncoTuningWord = static_cast< unsigned long long >(ncoWordFloat);
    //If frequency is negative, flip tuning word around so spectrum will be inverted
   // if(NCOFreq<0.0) ncoTuningWord =static_cast< unsigned long long >( pow(2, 48)) - ncoTuningWord;
    if(NCOFreq>0.0) ncoTuningWord =static_cast< unsigned long long >( pow(2, 48)) - ncoTuningWord;
    
  //  printf("Downconverter LO Freq = %f\n", NCOFreq);
  //  printf("Downconverter Remainder Value = %f\n", remainder);
  //  printf("Downconverter WordFloat = %f\n", ncoWordFloat);
   // printf("Downconverter Tuning Word = %llu\n", ncoTuningWord);
    
   
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x808, ncoTuningWord&0xFFFFFFFF);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x804, (ncoTuningWord>>32)&0xFFFF);


    //////////////////////////////////////////////
    //Set the decimation stages
    ////////////////////////////////////////////
    unsigned decimationStages = (unsigned)(log10(deciRatio)/log10(2.0));
    if(!MD_MATH.IsPowerOfTwo(deciRatio))
    {
        fprintf(stderr, "ERROR:RFNH.DIG.SetDecimation()-> decimationRatio NOT power of two\n");
        decimationStages = 0;
    }
    if(decimationStages > 8)
    {
        fprintf(stderr, "ERROR-> Max decimation ratio is 256!\n");
        decimationStages = 8;  
    }
   // printf("Decimation Ratio = %u\n", deciRatio);
   // printf("Decimation Stages Used = %u\n", decimationStages);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x810, decimationStages);

     
        
    unsigned addr = 0x108;
    unsigned regvalue = 0x1000;
     
    //Set the number of points to capture into memory
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x400, 0x0);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x404, Npts );//if complex, this value was already doubled above
 
 
    // static void StartNighthawkDig(const RFBrickS& Brick,const unsigned startAddr, const unsigned length, const unsigned loops);
   // static void StartNighthawkDig(const RFBrickS& Brick,const unsigned startAddr, const unsigned length, const unsigned loops,
		//		  const unsigned decimationRatio, const double sampleRate, const double ncoFreq);
 
    //Start the capture. Reg value is different depending on averaging and complex/real mode
    if(Naverages_cache <2)  //NO UTP Averaging
    {
        // non UTP, set the averages to 1
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x408, 1);
        
        //Start the capture
        if(!complexCapture)
        {
            regvalue=0x80;
            RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue);
        }
        else//Complex Capture
        {
       // printf("CCmplex\n");
            regvalue=0x100;
            RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue); 
        }
    }
    else //With UTP averaging
    {
        // UTP
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x408, Naverages);       
      
        if(!complexCapture)
        {
            regvalue=0x200;
            RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue);
        }
        else
        {
            regvalue=0x400;
            RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue);
        
        }        
    }
//#else

  //  if(complexCapture)
  //      RFDIAG.StartNighthawkDig(RF_BRICK_1,0, Npts/2, Naverages,deciRatio, clockFreq, NCOFreq);
	//	else
  //      RFDIAG.StartNighthawkDig(RF_BRICK_1,0, Npts , Naverages,deciRatio, clockFreq, 0.0);




//#endif

}

bool NhDig::StartCapture(unsigned Npoints, unsigned Naverages, double timeout)
{
 
   
    EnableAdcOutputs();
    
    RFDIAG.ClearNighthawkWaveformMemory(RF_BRICK_1); //Jan 4, 2013
    
    TIME.Wait(1ms);
 
    Npoints_cache = Npoints;
    Naverages_cache = Naverages;
    raw_waveform_exists = false;
    raw_waveform.Clear();
    
    unsigned addr = 0x104;
    unsigned regvalue = 0x1;
   // if(fw_ver>=0xB02FF)
   // {
        addr = 0x108;
        regvalue = 0x1000;
        
         SetDecimation(0, 1);
   
        
  //  }
    
    ///////////////////////////////////////
   //  RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x87C, 0x0);  //ADC_TRIG_SEL. 0x0 = everything trig by chan0 cpu trig
  //  RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x880, 0x1); //CPU TRIG for channel 0   
   ////////////////////////////////////////
   
//    printf("Regvalue = %X\n", regvalue);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x400, 0x0);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x404, Npoints );
 
    if(Naverages_cache <2) 
    {
        // non UTP
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x408, 1);
        regvalue=0x80;
//        printf("Regvalue Start = %X\n", regvalue
 
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue);
    }
    else
    {
        // UTP
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x408, Naverages);       
        regvalue=0x200;
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regvalue);
    }

             
 
    double timelapsed = 0;
    while(!(RFDIAG.ReadNighthawkRegister(RF_BRICK_1, 0x508)&0x10000)&&timelapsed<timeout)
    {

        TIME.Wait(10us);
        timelapsed+=10us;

    }
             
 
    if(timelapsed>=timeout)
    {
        printf("********ERROR: Read timed out!\n");
        return(true);

    }
    
    
#if 0    
    //Read Saturation registers
    for(unsigned reg = 0x814;reg<=0x850;reg+=4)
        printf("Saturate register [%x] = %x\n",reg ,RFDIAG.ReadNighthawkRegister(RF_BRICK_1,  reg));
#endif    
    
    return(false);

}
void NhDig::ReadWaveformRaw(DigChannel chan, unsigned Nsamples, UnsignedS1D &waveform)
{

 
    if((!raw_waveform_exists)||(Nsamples*4 > raw_waveform.GetSize()))
    {
        
        raw_waveform.Resize(Nsamples*4);
        float_waveform.Resize(Nsamples*4);
        unsigned *dataptr, *dummy;
        double *floatptr, *dummyfloatptr;
        raw_waveform.GetPointers(dataptr, dummy);
   TIME.StartTimer(); 
        ReadMemory(0,  dataptr, Nsamples*4);
FloatS tim = TIME.StopTimer();
printf("Tim = %f\n", tim.GetScalarValue());
        raw_waveform.GetPointers(dataptr, dummy);
        
      
        raw_waveform_exists=true;
    }

    if(waveform.GetSize()<Nsamples)
        waveform.Resize(Nsamples);
    VP.Pick(raw_waveform, digchan_to_index_map[chan], 4, waveform, 0, 1, Nsamples);
}



void NhDig::ReadWaveform(DigChannel chan, unsigned Nsamples, FloatS1D &waveform)
{

#if 0
    if((!raw_waveform_exists)||(Nsamples*4 > raw_waveform.GetSize()))
    {
        printf("reading waveform\n");
        raw_waveform.Resize(Nsamples*4);
        float_waveform.Resize(Nsamples*4);
        unsigned *dataptr, *dummy;
        double *floatptr, *dummyfloatptr;
        raw_waveform.GetPointers(dataptr, dummy);
        float_waveform.GetPointers(floatptr, dummyfloatptr);
        ReadMemory(0,  dataptr, Nsamples*4);

        raw_waveform.GetPointers(dataptr, dummy);
        for(unsigned i = 0; i<Nsamples*4; i++)
        {

            //  printf("idx = %u  Data = %X ", i, dataptr[i]);
            dataptr[i]^=0x80000000;
            //floatptr[i] = (((double)dataptr[i]) - 2147483648.0)/8192.0/Naverages_cache;
            long temp = dataptr[i]-0x80000000;
             
            if(Naverages_cache < 2)
            {  
                if(fw_ver >=0xB02FF)
                    floatptr[i] = (double)temp/0x7FFFFFFF;
                else   
                    floatptr[i] = (((double)dataptr[i])- 2147483648.0)/8192.0 ;
 
            }  
            else
            { 
                if(fw_ver >=0xB02FF)
                    floatptr[i] = ((double)temp )/0x7FFFF/Naverages_cache  ;
                else
                    floatptr[i] = (((double)dataptr[i])- 2147483648.0)/8192.0/Naverages_cache  ;
            }
          //   printf("    %f\n", floatptr[i]);
        }

        raw_waveform_exists=true;
    }

    if(waveform.GetSize()<Nsamples)
        waveform.Resize(Nsamples);
    VP.Pick(float_waveform, digchan_to_index_map[chan], 4, waveform, 0, 1, Nsamples);
#else
 
   // float *data = NULL;
    double *data = NULL;

    //data = new float[Nsamples];
    data = new double[Nsamples];
    
    //REMAP for new firmware
    DigChannel chantouse = chan;

#if 0    
    if(chan == DIG_CHAN_1)
        chantouse = DIG_CHAN_4;
    if(chan == DIG_CHAN_4)
        chantouse = DIG_CHAN_1;
#endif
//TIME.StartTimer();
 // RFDIAG.ReadNighthawkWaveform((unsigned)chantouse,0,  data, Nsamples,true);
 
//TIME.StartTimer();
    RFDIAG.ReadNighthawkWaveform((unsigned)chantouse,0,  data, Nsamples,1,true);
//FloatS tim = TIME.StopTimer();
//printf("Time = %f\n", tim.GetScalarValue());
 // RFDIAG.ReadNighthawkWaveform((unsigned)chantouse,0,  data, Nsamples,false);
   // RFDIAG.ReadNighthawkWaveform((unsigned)4,0,  data, Nsamples,true);
 //printf("READ WAVEFORM NIGHT = %f\n", TIME.StopTimer().GetScalarValue()/1ms);

 
TIME.StartTimer();
    if(waveform.GetSize()<Nsamples)
        waveform.Resize(Nsamples);

    double *ptrdata, *junkdata;

    waveform.GetPointers(ptrdata, junkdata);
    for(unsigned i = 0; i<Nsamples; i++)
    {
    
      //  if(fw_ver<0xB02FF)
       //     ptrdata[i] = (double)data[i]/8192/Naverages_cache;
       // else
      //  {
    
            ptrdata[i] = (double)data[i];// /Naverages_cache;

   
            if(Naverages_cache < 2)
            {  
                  ptrdata[i] = (double)data[i]/0x7FFFFFFF/Naverages_cache;
            }  
            else
            { 
               ptrdata[i] = (double)data[i]/0x7FFFF/Naverages_cache;

            }
        //}

    }
//printf("PROCESS WAVEFORM NIGHT = %f\n", TIME.StopTimer().GetScalarValue()/1ms);

    delete[] data;

#endif





    //  printf("picked\n");





}
void NhDig::CaptureCW(const DigChannel &chan, const double &fs, const unsigned &Nsamples, const unsigned &Naverages, FloatS1D &waveform)
{
    SetSampleRate(fs);
    TIME.Wait(0.5ms);
    double timeout = (double)(Nsamples/fs)*Naverages;
    timeout *=4;    //some overhead
   // TIME.StartTimer();
    StartCapture(Nsamples,  Naverages,  timeout);
   //  printf("Start Cap Time %f\n", TIME.StopTimer().GetScalarValue());
    // TIME.StartTimer();
    ReadWaveform( chan,   Nsamples, waveform);
   // printf("Read Wave Time %f\n", TIME.StopTimer().GetScalarValue());
  //  TIME.StartTimer();
    UnsignedS glitch_loc;
    unsigned tries = 0;
    #if 0
    while(MD_MATH.SineGlitch(waveform, fs, 0.25, glitch_loc) && tries<10)  //try up to 10 times
    {
    
        StartCapture(Nsamples,  Naverages,  timeout);
        ReadWaveform( chan,   Nsamples, waveform);
        printf("**********Waveform Glitched, trying again :(\n");
        tries++;
    }
#endif
    




}
void NhDig::ReadMemory(unsigned saddr,  unsigned *data, unsigned nelm)
{
    TIME.Wait(1ms);
    
    unsigned addr, regval;
    
    addr = 0x104;
    regval = 0x1;
   // if(fw_ver >=0xB02FF)
   // {   
        addr = 0x108;
        regval = 0x1000;   
   // }
    

    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, regval);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x200, 0x0);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x204, nelm*2);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, addr, 0x8);
   

    unsigned long datac;
    for(unsigned i = 0; i<nelm; i++)
    {
        datac = RFDIAG.ReadNighthawkRegister(RF_BRICK_1, 0x20C);
        data[i]= (unsigned)datac;
    }
 
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1,  addr, regval); 
}
//From Rich
void NhDig::ADC_Write_DigReg(unsigned ADC_CHAN, unsigned reg, unsigned value)
{
    unsigned adc_chan  = 0x4<<(ADC_CHAN*4);
    unsigned adc_adr = ADC_CHAN + 27;
    unsigned end_capt = 0x6<<(ADC_CHAN*4);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, adc_adr, 0x00);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, adc_adr,reg);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, adc_adr,value);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x1A,end_capt);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, adc_adr, 0x00);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, adc_adr,0xff);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, adc_adr,0x01);
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x1A,end_capt);
}

void NhDig::LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept )
{

    unsigned long i, nelm;
    double  sum_x=0;
    double  sum_x_squared=0;
    double  sum_xy=0;
    double  sum_y=0;

    double  D;
    nelm = y_values.size();
    for(i=0; i<nelm; i++)
    {
        sum_x += (double)x_values[i];
        sum_y  += (double)y_values[i];
        sum_xy += (double)(x_values[i]*y_values[i]);
        sum_x_squared += (double)(x_values[i]*x_values[i]);
    }


    D   =  (double)(nelm)*sum_x_squared - sum_x * sum_x;

    slope  = ((double)(nelm)*sum_xy - sum_x * sum_y ) /D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) /D;

}

void NhDig::SetDecimation(double ncoFreq, unsigned decimationRatio)
{
    //real mode
    if(ncoFreq == 0)
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x80C, 0);
    else    //Complex Mode
        RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x80C, 1);

    unsigned long long reg;
    double dds=round(pow(2,48)*(ncoFreq/fs_cache)  );
    reg=static_cast<unsigned long long>(dds);
   // printf("FS cache = %f   dds %f\n", fs_cache, dds);
 //  printf("Nco Tuning Word = %llu\n", reg);
   unsigned long long regvalue = reg&(unsigned long long)0xFFFFFFFF;
     //  printf("regvalue1 %llu\n", regvalue);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x808, regvalue);
    regvalue = reg>>32;
  //  printf("regvalue2 %llu\n", regvalue&0xFFFF);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x804, regvalue&0xFFFF);

  // printf("Readaback 0x804 = %X\n", RFDIAG.ReadNighthawkRegister(RF_BRICK_1, 0x804));
  // printf("Readaback 0x808 = %X\n",RFDIAG.ReadNighthawkRegister(RF_BRICK_1, 0x808));
    
    unsigned decimationStages = (unsigned)(log(decimationRatio)/log(2.0));
    if(!MD_MATH.IsPowerOfTwo(decimationRatio))
    {
        fprintf(stderr, "ERROR:RFNH.DIG.SetDecimation()-> decimationRatio NOT power of two\n");
        decimationStages = 0;
    }
    
 // printf("Decimation Stages Used = %u\n", decimationStages);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x810, decimationStages);

    

    
    
    
    
    


}


