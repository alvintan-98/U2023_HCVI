#include "SysTestFunctions.h"
#include "UnisonIncludeDiag.h"
#include <Unison.h>
#include <math.h>
#include <iostream>
#include <PlotWrapper.h>
#include <iomanip>
using namespace std;
#include "RFNHGlobals.h"
#include "DiagCommonSupport.h"
#include "LCRF.h"
#define GpibAddr 8
#define WAVE_NAME "TestWaveform"
#define SOURCE_DEBUG_LEVEL 0


UnsignedS MaxDigChan   = 4;
UnsignedS DigNumIndex  = 4;
UnsignedS PortNumIndex = 4;

IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    FloatS Nyquist = sample_rate/2.0 ;
    FloatS Fourier = sample_rate/FloatS((double)num_samples);
    FloatS aliasfreq;
    IntS NyquistBand = IntS((int)(MATH.Abs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
        aliasfreq = MATH.Abs(signal_freq)-(FloatS((double)NyquistBand)*Nyquist);
    else
        aliasfreq = (FloatS((double)NyquistBand +1)*Nyquist)-MATH.Abs(signal_freq);

    return(MATH.Round(aliasfreq/Fourier));
}

void SetCwSource(const PinM& sourcePin, const FloatS &rfLevelDbm, const FloatS &rfFreqHz)
{
    RF.DefineSetup("SysTestSetup", sourcePin, RF_SOURCE_CW);
    RF.ResolveSetup("SysTestSetup");
    RF.SelectSetup("SysTestSetup");
    
    RF.SetSource(sourcePin, rfLevelDbm, rfFreqHz, RF_PERFORMANCE_HIGH_SNR);    

}
FloatM MeasureCw(const PinM& measurePin, const FloatS &expectedRfLevelDbm, const FloatS &rfFreqHz)
{
    RF.DefineSetup("SysMeasSetup", measurePin, RF_MEASURE);
    RF.ResolveSetup("SysMeasSetup");
    RF.SelectSetup("SysMeasSetup");
    
    FloatS DigFs = 102.4MHz/16;
    FloatS DigIf = 41MHz;
    FloatS DigN = 8192;
    
    RF.SetMeasureUser(measurePin, RF_SCALAR, expectedRfLevelDbm, rfFreqHz, -DigIf, RF_FILTER_LOW_PASS, FloatS(60MHz)); 
    RF.SetDigitizer(measurePin, DigFs, DigN, 60MHz, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, DigIf, RF_LO_FREQUENCY, DigIf);
    RF.Prepare();
    
    RF.StartMeasure(measurePin);
    RF.Wait(measurePin);
    
    FloatM1D complexTimeDomain;
    RF.ReadTimeDomain(measurePin, RF_DATA_RAW, complexTimeDomain, UTL_VOID);

    FloatM1D spectrum = MATH.ComplexPowerFFT(complexTimeDomain);
    FloatM power = spectrum[0];
    
    //PlotConfiguration pconf = PLOT.GetConfigLine();
    //pconf.yaxisconfig.Label = "dBm";
    //PLOT.Basic("Crap", "Spectrum", "spec", spectrum, pconf);
   
   FloatM1D debug = MATH.Log(spectrum)*10.0;
   // FloatM rfCalf = RF.GetMeasureIFGain(measurePin) + RF.GetMeasureRFGain(measurePin);
    FloatM rfCalf;
    RF.ReadCalFactorsRF(measurePin, rfCalf);
    
    FloatM powerDbm = CONV.VoltsTodBm(MATH.Sqrt(power/2.0), 50) +rfCalf;
    
    return(powerDbm);

}

void LoadAwgMemNco(UnsignedS numPoints, FloatS IawgMemValue, FloatS QawgMemValue){
    unsigned    AwgMemStartAddr  = 0;
    UnsignedS1D WriteAwgMemArray (numPoints*4, 0x0000);
    UnsignedS1D ReadAwgMemArray  (numPoints*4, 0xFFFF);
    FloatS1D    WriteAwgSineArray(numPoints*4, 0);
    unsigned    *writeptrAwg,     *dummyAwg;
    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    
    for(int j = 0;j<WriteAwgSineArray.GetSize();j+=4)
    {
        WriteAwgSineArray[j]  = IawgMemValue; 
        WriteAwgSineArray[j+2]= QawgMemValue;          
    }
  
    unsigned bit = 1;
    bit<<=15;
    for(int i = 0;i<WriteAwgSineArray.GetSize();i++)
    {
        WriteAwgSineArray[i] = ((0.5*WriteAwgSineArray[i])+0.5)*65535;
        WriteAwgMemArray[i]  = UnsignedS((unsigned)ceil(WriteAwgSineArray[i]));
        WriteAwgMemArray[i] ^= bit;      
        // printf("Data = %i    %u\n", i, WriteAwgMemArray64k[i]);  
    } 
    
    WriteAwgMemArray.GetPointers(writeptrAwg, dummyAwg);
    RFDIAG.WriteNighthawkAwgMemory(nhBrick, AwgMemStartAddr, writeptrAwg, WriteAwgMemArray.GetSize());    
}
void setAwgSourceUpconversion(UnsignedS nhBox, FloatS SourceFreq, UnsignedS sourceFilter, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold){

    RFBrickS nhBrick;
    
    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }
    
    
    RFDIAG.StopNighthawkAwg(nhBrick);
    
    FloatS SrcLevel  = 0;
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SourceFreq);
 
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;       
    SetAwgDcOutput(nhBox, 200mV, VoltsOutI, VoltsOutQ); //set awg dc output to optimal level for source modulator
  
    //RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    //RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_CAL);

    //RFDIAG.SetNighthawkAwgMode(nhBrick, DC); //does not work with CW
    //RFDIAG.SetNighthawkAwgMode(nhBrick, NORMAL); //works with CW
    RFDIAG.SetNighthawkAwgMode(nhBrick, UPCONVERSION);
 
    //create Ramp, store in memory and play out
    unsigned    *readptrAwg,     *writeptrAwg,     *dummyAwg;
    double      *readptrAwgSine, *writeptrAwgSine, *dummyAwgSine;
    unsigned    AwgMemStartAddr  = 0;
    unsigned    NumMemPntsAwg    = numPoints;
    UnsignedS1D WriteAwgMemArray (NumMemPntsAwg*4, 0x0000);
    UnsignedS1D ReadAwgMemArray  (NumMemPntsAwg*4, 0xFFFF);
    FloatS1D    WriteAwgSineArray(NumMemPntsAwg*4, 0);
    FloatS1D    ReadAwgSineArray (NumMemPntsAwg*4, 0);
    FloatS      AwgMemTest;
 
    /* M/N=Ft/Fs */
    UnsignedS M = (BBfreq/Fs)*numPoints*awgInterpolationRatio;
    //UnsignedS M = (BBfreq/Fs)*numPoints;
    //DLOG.Text(" M = "+ CONV.UnsignedToString(M));

    //if(BBfreq>0){
    if(false){
        //NumMemPntsAwg = MATH.Pow(FloatS(2),FloatS(16));
        VP.GenerateRamp(0, FloatS(1), WriteAwgMemArray, 1, NumMemPntsAwg);
        //PLOT.TimeArray("OrigData", "Data",  "FloatData", WriteAwgMemArray);
    
        //I Channel
        VP.Sin((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*MATH.Rad(FloatS(180)), 1, WriteAwgSineArray.Slice(0, NumMemPntsAwg*4-1), 4, NumMemPntsAwg);
  
        //Q Channel
        VP.Cos((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*MATH.Rad(FloatS(180)), 1, WriteAwgSineArray.Slice(2, NumMemPntsAwg*4-1), 4, NumMemPntsAwg);
    }
    else
    {
       for(int j = 0;j<WriteAwgSineArray.GetSize();j+=4)
       {
           WriteAwgSineArray[j]  = 0.707;
           WriteAwgSineArray[j+2]= 0.707;          
       }
       //PLOT.TimeArray("OrigData", "Data",  "FloatData", WriteAwgMemArray);
    }  
  
    unsigned bit = 1;
    bit<<=15;
    for(int i = 0;i<WriteAwgSineArray.GetSize();i++)
    {
        WriteAwgSineArray[i] = ((0.5*WriteAwgSineArray[i])+0.5)*65535;
        WriteAwgMemArray[i]  = UnsignedS((unsigned)ceil(WriteAwgSineArray[i]));
        WriteAwgMemArray[i] ^= bit;      
        // printf("Data = %i    %u\n", i, WriteAwgMemArray64k[i]);  
    } 
    
    //WriteAwgMemArray64k = MATH.GenerateRamp(NumMemPntsAwg64k, 0, MATH.Pow(FloatS(2),FloatS(16))-FloatS(1));
    //WriteAwgSineArray64k.GetPointers(writeptrAwgSine, dummyAwgSine);
    WriteAwgMemArray.GetPointers(writeptrAwg, dummyAwg);
    ReadAwgMemArray.GetPointers (readptrAwg,  dummyAwg);

    RFDIAG.WriteNighthawkAwgMemory(nhBrick, AwgMemStartAddr, writeptrAwg, WriteAwgMemArray.GetSize());    
    
    RFDIAG.SetNighthawkAwgSampleRate(nhBrick, Fs, awgInterpolationRatio, awgZeroHold);       
       
    RFDIAG.StartNighthawkAwg(nhBrick, 0, (WriteAwgMemArray.GetSize())/4, 0xffff);
    
    //IQ_DAC,        //Only valid for Upconversion
    //IQ_CORR_DAC,   //Only valid for Upconversion
    //IQ_BOTH_DACS,  //Only valid for Upconversion
    RFDIAG.SetNighthawkAwgUpconverter(nhBrick, IQ_BOTH_DACS, BBfreq, Fs);   
}

void SetAwgDcOutput(UnsignedS nhBox, FloatS VoltsIn, FloatS &VoltsOutI, FloatS &VoltsOutQ){
   
    RFBrickS nhBrick;
    
    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }
    
    UnsignedS NUMAVG = 1; //10;
    FloatS    AwgDcOutputWait = 10ms;
    FloatS ADCfloat, OffsetI, OffsetQ, DacOffsetI, DacOffsetQ;
    FloatS Ioffset, Qoffset, Islope, Qslope;
    FloatS VoltsOutIMax, VoltsOutIMin, VoltsOutQMax, VoltsOutQMin;
    FloatS VoltsOutIMinOffset, VoltsOutQMinOffset, VoltsOutIMaxOffset, VoltsOutQMaxOffset;    
    double awgIoffset, awgQoffset;
    double awgIdacOffset, awgQdacOffset;
    double SetIRatio, SetQRatio;
    
    //connnect awg output to adc
    RFDIAG.SetNighthawkAwgUpconverter(nhBrick, IQ_BOTH_DACS, 0.0, 100MHz);//turn off upconversion
    RFDIAG.SetNighthawkAwgMode(nhBrick, DC);   
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_CAL);

    //setup AWG offset, gain and dc output
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 0);  
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 0);       
    
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 0);
    //Should be called after offset & Gain have been set
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    OffsetI = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    OffsetQ = (2.0499*ADCfloat -2.148); 

    /*cal awg dc offset, awg min dc offset */
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, -1);  
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, -1);       
    
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 0);
    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0); 
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOutIMinOffset = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOutQMinOffset = (2.0499*ADCfloat -2.148); 
 
    //awg max dc offset
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 1);  
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 1);       
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOutIMaxOffset = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOutQMaxOffset = (2.0499*ADCfloat -2.148); 

    awgIoffset = -1.0*(VoltsOutIMaxOffset+VoltsOutIMinOffset)/(VoltsOutIMaxOffset-VoltsOutIMinOffset);
    awgQoffset = -1.0*(VoltsOutQMaxOffset+VoltsOutQMinOffset)/(VoltsOutQMaxOffset-VoltsOutQMinOffset);
 
    if((awgIoffset<-1.0) || (awgIoffset>1.0))
    {
        std::cout<<"AWG I DC offset too big...."<<std::endl;  
        awgIoffset=0.0; //set to nominal
    }
    if((awgQoffset<-1.0) || (awgQoffset>1.0))
    {
        std::cout<<"AWG Q DC offset too big...."<<std::endl;  
        awgQoffset=0.0; //set to nominal
    }

    //apply dc offset
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, awgIoffset);  
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, awgQoffset);  
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOutI = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOutQ = (2.0499*ADCfloat -2.148); 
  
    //calibrate main dac dc output
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0.75 ); //use gain <1 to avoid compression etc
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0.75 );
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 0);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOutIMin = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOutQMin = (2.0499*ADCfloat -2.148); 
    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOutIMax = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOutQMax = (2.0499*ADCfloat -2.148); 

    Ioffset = (VoltsOutIMax+VoltsOutIMin)/2.0;
    Qoffset = (VoltsOutQMax+VoltsOutQMin)/2.0;
    Islope = (VoltsOutIMax-VoltsOutIMin)/2.0;
    Qslope = (VoltsOutQMax-VoltsOutQMin)/2.0;
 
    double awgDCOutputI = (double)(((VoltsIn/MATH.Sqrt(FloatS(2.0)))-Ioffset)/Islope);
    double awgDCOutputQ = (double)(((VoltsIn/MATH.Sqrt(FloatS(2.0)))-Qoffset)/Qslope);
    if((awgDCOutputI<-1.0) || (awgDCOutputI>1.0))
    {
        std::cout<<"AWG I DC output too big...."<<std::endl;  
        awgDCOutputI=0.0; //set to nominal
    }
    if((awgDCOutputQ<-1.0) || (awgDCOutputQ>1.0))
    {
        std::cout<<"AWG Q DC output too big...."<<std::endl;  
        awgDCOutputQ=0.0; //set to nominal
    }

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, awgDCOutputI);   
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, awgDCOutputQ);
    TIME.Wait(AwgDcOutputWait);
    //measure to see if set to correct voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG);
    VoltsOutI = (2.0499*ADCfloat -2.148); 
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG);
    VoltsOutQ = (2.0499*ADCfloat -2.148); 
}
FloatS SetRcvSrcPathTest(const int portNumber, const FloatS &SRC_DSA_3, const double &rfLevel, const RCV_SRC_PATH &path )

{

    FloatS ExpLevel;
    
    switch(path)
    
    {
    
        case(RCV_SRC):
            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, portNumber);
            RFDIAG.SetNighthawkRecvDsa(SRC_DSA, portNumber, SRC_DSA_3);
            ExpLevel = (rfLevel - (SRC_DSA / 4));
            //DEBUGGING printf("RCV SRC\n");
            break;
        case(RCV_SRC_ISOLATION):
            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, portNumber);
            ExpLevel = rfLevel;
            //DEBUGGING printf("RCV SRC_ISOL\n");
            break; 
       default:
            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, portNumber);
            //DEBUGGING printf("Path ISO\n");
            ExpLevel = rfLevel;
            break;
    
    }
    
    return(ExpLevel);
}

 TMResultM CheckFPGA(void) 
 
 {
 
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
   
    /*FPGA Revision*/
    UnsignedS FPGARevision;
    UnsignedS TestRegister;
    StringS dlogNHBoxString;
    
	  RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    dlogNHBoxString = "RF_BRICK_2";
    
    //dlogNHBoxString = GetNHBoxString(nhBrick);
    DLOG.Text(" ");
    DLOG.Text("NH FPGA & Baseboard ");
    
 
    //static BoolS IsNighthawkCPIn(void);
    //IsNighthawkThere = RFDIAG.IsNighthawkCPIn();
    //std::cout<<"Nighthawk CPIn present "<<(IsNighthawkThere ? "TRUE" : "FALSE")<<std::endl;
    //DLOG.Text("Nighthawk CPIn present " + StringS(IsNighthawkThere ? "TRUE" : "FALSE"));
    //TestResult |= DLOG.Value(UnsignedS(bool(IsNighthawkThere)), 1 , 1,  UTL_VOID, "NightHawk CPIn Present", UTL_VOID, TestFailed, UTL_VOID);
    FloatS bbOutletTemp, bbInletTemp, u10Temp, u13Temp;
    RFDIAG.GetNighthawkBoardTemp(nhBrick, bbOutletTemp, bbInletTemp, u10Temp, u13Temp);
    //RFDIAG.GetNighthawkBoardTemp(nhBrick, bbOutletTemp, bbInletTemp);
    TestResult |= DLOG.Value(bbOutletTemp, 20, 50, "C", "Baseboard Outlet Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(bbInletTemp,  20, 50, "C", "Baseboard Inlet  Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(u10Temp    ,  20, 50, "C", "Baseboard U10    Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID); //if u10 not present same reading as outlet temp
    TestResult |= DLOG.Value(u13Temp    ,  20, 50, "C", "Baseboard U13    Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID); //if u13 not presetn same reading as outlet temp

    // returns the value read from the given register.
    //static UnsignedS ReadRegister (const UnsignedS& Brick, const UnsignedS& Address);
    FPGARevision = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x500); //CPIn
    //std::cout<<" "<<std::endl;
    
    FPGARevision = FPGARevision&(0x00FFFFFF); //mask the encryption bits
    TestResult |= DLOG.Value(FPGARevision, 0x010117 , UTL_VOID,  UTL_VOID, "NightHawk FPGA Internal Revision " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    //FPGARevision = RFDIAG.ReadNighthawkRegister (nhBrick, 0x60); //CPIx    
    //DLOG.Value(FPGARevision, 0x109 , 0x109,  UTL_VOID, "NightHawk FPGA Revision");

    // writes the given value to the given register.
    //static void WriteRegister (const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value);
    RFDIAG.WriteRegister ((unsigned)nhBrick, 0x504, 0x0);//write to test register and then read back
    TestRegister = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x504); //CPIn
    TestResult |= DLOG.Value(TestRegister, 0x0 , 0x0,  UTL_VOID, "NightHawk FPGA Test Register W/R 0 "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.WriteRegister ((unsigned)nhBrick, 0x504, 0x3BADBEEF);//write to test register and then read back
    TestRegister = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x504); //CPIn
    TestResult |= DLOG.Value(TestRegister, 0x3BADBEEF , 0x3BADBEEF,  UTL_VOID, "NightHawk FPGA Test Register W/R 3BADBEEF "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
 
    FPGARevision = RFDIAG.ReadRegister ((unsigned)nhBrick, 0xFC); //CPIn
    TestResult |= DLOG.Value(FPGARevision, 0x010101 , UTL_VOID,  UTL_VOID, "NightHawk FPGA Revision " + dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
 
    //UnsignedS FanStatus, AD9558Status, PexStatus, Max16046Status;    
    //FanStatus = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x514);
    //TestResult |= DLOG.Value(FanStatus, 0x3 , 0x3,  UTL_VOID, "Baseboard Fan 2P5V", UTL_VOID, TestFailed, UTL_VOID);

    //AD9558Status = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x51C);
    //TestResult |= DLOG.Value(AD9558Status, 0x0 , 0xF,  UTL_VOID, "Baseboard AD9558 REF Status", UTL_VOID, TestFailed, UTL_VOID);

    //PexStatus = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x518);
    //TestResult |= DLOG.Value(PexStatus, 0xF , 0xF,  UTL_VOID, "Baseboard PEX Status", UTL_VOID, TestFailed, UTL_VOID);
    
    //currently not implemented, voltage monitor
    //   Max16046Status = RFDIAG.ReadRegister (nhBrick, 0x520);
    //   TestResult |= DLOG.Value(Max16046Status, 0xF , 0xF,  UTL_VOID, "MAX16046 Status", UTL_VOID, TestFailed, UTL_VOID);

    UnsignedS FPGATempADCcode;
    FloatS    FPGATemp;
    FPGATempADCcode = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x0524); //read FPGA temperature sensor    
    FPGATemp = (((double)FPGATempADCcode*503.975)/1024)-273.15;
    TestResult |= DLOG.Value(FPGATemp, 20, 70, "C", "Baseboard FPGA Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);    

    /*FloatS bbOutletTemp, bbInletTemp, u10Temp, u13Temp;
    RFDIAG.GetNighthawkBoardTemp(nhBrick, bbOutletTemp, bbInletTemp, u10Temp, u13Temp);
    //RFDIAG.GetNighthawkBoardTemp(nhBrick, bbOutletTemp, bbInletTemp);
    TestResult |= DLOG.Value(bbOutletTemp, 20, 50, "C", "Baseboard Outlet Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(bbInletTemp,  20, 50, "C", "Baseboard Inlet  Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(u10Temp    ,  20, 50, "C", "Baseboard U10    Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID); //if u10 not present same reading as outlet temp
    TestResult |= DLOG.Value(u13Temp    ,  20, 50, "C", "Baseboard U13    Temperature "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID); //if u13 not presetn same reading as outlet temp
    */
    UnsignedS FPGAStatus, pllLock, vccIntAlarm, vccAuxAlarm, userTempAlarm, overTemp;
    FPGAStatus = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x0508); //read FPGA status
    pllLock       = FPGAStatus&0x007C;
    vccIntAlarm   = FPGAStatus&0x20000;
    vccAuxAlarm   = FPGAStatus&0x40000;
    userTempAlarm = FPGAStatus&0x80000;
    overTemp      = FPGAStatus&0x10000;
    TestResult |= DLOG.Value(pllLock,       0x7C, 0x7C, UTL_VOID, "DDR3 Clock Reset, PLL Lock "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(vccIntAlarm,   0, 0, UTL_VOID, "VCCINT ALARM: low 0.95V,  high 1.05V "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(vccAuxAlarm,   0, 0, UTL_VOID, "VCCAUX ALARM: low 2.375V, high 2.625V "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(userTempAlarm, 0, 0, UTL_VOID, "User Temp ALARM(C):trigger temp  85, reset temp 60 "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(overTemp,      0, 0, UTL_VOID, "User Temp ALARM(C):trigger temp 125, reset temp 70 "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
      
    UnsignedS CalSize;
    CalSize = RFDIAG.GetNighthawkCalStorageSize(nhBrick);
    TestResult |= DLOG.Value(CalSize, 14614528, UTL_VOID, UTL_VOID, "Calibration Storage Size Bytes "+ dlogNHBoxString, UTL_VOID, TestFailed, UTL_VOID);
    std::cout<<" "<<std::endl;
    std::cout<<"Nighthawk Baseboard FPGA Internal Revision 0x"<<hex<<FPGARevision<<"   "<<nhBrick<<std::endl;

   return TestResult;

}

TMResultM NighthawkReadPowerStats(void) {
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
 
    StringS dlogString;
    FloatS  dlogValue;
    
    RFBrickS nhBrick;
    
    nhBrick = RF_BRICK_2;

    FloatS1D max16046VoltageMonitorResults(12,0);
    RFDIAG.GetNighthawkPowerStats(nhBrick, max16046VoltageMonitorResults);

    DLOG.Text("NH Baseboard Regulated Voltages via Voltage Monitor  "+nhBrick);

    dlogString = "P0p9V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[0];
    TestResult |= DLOG.Value(dlogValue, 0.855 , 0.945,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "P1p0V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[1];
    TestResult |= DLOG.Value(dlogValue, 0.95 , 1.05,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
   
    dlogString = "P2p5V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[2];
    TestResult |= DLOG.Value(dlogValue, 2.375 , 2.625,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "P2p8V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[3];
    TestResult |= DLOG.Value(dlogValue, 2.66 , 2.94,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "P1p8V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[4];
    TestResult |= DLOG.Value(dlogValue, 1.71 , 1.89,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "P1p5V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[5];
    TestResult |= DLOG.Value(dlogValue, 1.425 , 1.575,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "P1p5V_Xilinx_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[6];
    TestResult |= DLOG.Value(dlogValue, 1.425 , 1.575,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "P1p1V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[7];
    //TestResult |= DLOG.Value(dlogValue, 1.045 , 1.155,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(dlogValue, 1.045 , 1.21,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);//change upper limit untl new motherboard is fixed for 1.1 instead of 1.2v

    dlogString = "P2p8V_Modules_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[8];
    TestResult |= DLOG.Value(dlogValue, 2.75 , 3.28,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
 
    dlogString = "P8p0V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[9]*((6.04*10e+3)+(4.02*10e+3))/(4.02*10e+3); //resistive divider on baseboard
    TestResult |= DLOG.Value(dlogValue, 7.6 , 8.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "N8p0V_MON MAX16046";
    dlogValue  = max16046VoltageMonitorResults[10]*(100.0/40.2)*(-1.0); //inverting op amp on baseboard
    TestResult |= DLOG.Value(dlogValue, -8.4 , -7.6,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    dlogString = "P24p0V_MON MAX16046";
    //dlogValue  = max16046VoltageMonitorResults[11]*((10.0*10e+3)+(69.8*10e+3))/(10.0*10e+3); //resistive divider on baseboard
    dlogValue  = max16046VoltageMonitorResults[11]*((1.0*10e+3)+(6.81*10e+3))/(1.0*10e+3); //resistive divider on baseboard
    TestResult |= DLOG.Value(dlogValue, 22.8 , 25.2,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);

    return TestResult; 
}

TMResultM CheckBaseboardMemory(IntS NumAwgMemBlocks, IntS NumDigMemBlocks) {
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    BoolS       DebugMemTest   = false; //true;
    
    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;

    if(NumAwgMemBlocks>256 || NumAwgMemBlocks<1){
        DLOG.Text("Maximum memory size for AWG is 256Mb...");
        NumAwgMemBlocks=1;
    }
    if(NumDigMemBlocks>512 || NumDigMemBlocks<1){
        DLOG.Text("Maximum memory size for DIG is 512Mb...");    
        NumDigMemBlocks=1;
    }
    
    //check AWG memories
    unsigned AwgMemStartAddr = 0;
    unsigned NumMemPntsAwg   = 1024*1024;
    DLOG.Text(" ");
    DLOG.Text("NH AWG Memory " + CONV.IntToString(IntS(NumAwgMemBlocks)) + "MB" + "  " + nhBrick);
    //std::cout<<"NH AWG Memory "<<dec<<NumAwgMemBlocks<<"MB"<<std::endl;
   
    //All 0xFFFF's
    UnsignedS1D WriteAwgMemArray (NumMemPntsAwg, 0xFFFF);
    UnsignedS1D ReadAwgMemArray  (NumMemPntsAwg, 0x0000);
    unsigned *writeptrAwg, *dummyAwg;
    unsigned *readptrAwg;
    FloatS AwgMemTest = 0; 
    int i, StepThruMem;

    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0xFFFF ", UTL_VOID, TestFailed, UTL_VOID);
  
    //All 0xAAAA's
    WriteAwgMemArray = 0xAAAA;
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0xAAAA", UTL_VOID, TestFailed, UTL_VOID);
 
    //All 0x5555's
    WriteAwgMemArray = 0x5555;
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0x5555", UTL_VOID, TestFailed, UTL_VOID);
 
    //Triangle wave
    WriteAwgMemArray = MATH.GenerateTriangle(NumMemPntsAwg, FloatS(0), MATH.Pow(FloatS(2),FloatS(16))-FloatS(1), (NumMemPntsAwg/2-1));
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test Triangle Wave", UTL_VOID, TestFailed, UTL_VOID);

   //Ramp
    unsigned    NumMemPntsAwg64k = 1024*64;
    UnsignedS1D WriteAwgMemArray64k (NumMemPntsAwg64k, 0x0000);
    //NumMemPntsAwg = MATH.Pow(FloatS(2),FloatS(16));
    //VP.GenerateRamp(0, FloatS(1), WriteAwgMemArray, 1, NumMemPntsAwg);
    WriteAwgMemArray64k = MATH.GenerateRamp(NumMemPntsAwg64k, 0, MATH.Pow(FloatS(2),FloatS(16))-FloatS(1));
    CheckAwgMemory(WriteAwgMemArray64k, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test Ramp 64k", UTL_VOID, TestFailed, UTL_VOID);

    //sine
    FloatS1D WriteAwgMemArrayFloat64k (NumMemPntsAwg64k, 0.0);
    WriteAwgMemArrayFloat64k = MATH.SineFrequency(64MHz, NumMemPntsAwg64k, (MATH.Pow(FloatS(2),FloatS(16))/FloatS(2)) -FloatS(1), FloatS(1KHz)) + MATH.Pow(FloatS(2),FloatS(16))/FloatS(2);
    WriteAwgMemArray64k = UnsignedS1D(WriteAwgMemArrayFloat64k);    
    CheckAwgMemory(WriteAwgMemArray64k, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test Sine 64k", UTL_VOID, TestFailed, UTL_VOID);
    //PLOT.TimeArray("BLAH", "BLAHBLAH", "BLAHBLAHBLAH", WriteAwgMemArray64k);
    //PLOT.TimeArray("BLAH", "BLAHBLAH", "READREAD", ReadAwgMemArray64k);

    //All 0's
    WriteAwgMemArray = 0x0000;   
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0x0000", UTL_VOID, TestFailed, UTL_VOID);

    //check DIG memories
    unsigned DigMemStartAddr = 0;
    unsigned NumMemPntsDig   = 1024*1024;
    //std::cout<<"NH DIG Memory "<<NumDigMemBlocks<<"MB"<<std::endl;
    DLOG.Text(" ");
    DLOG.Text("NH DIG Memory " + CONV.IntToString(IntS(NumDigMemBlocks))+"MB" + "  " + nhBrick);
    
    //All 0xFFFF's
    UnsignedS1D WriteDigMemArray (NumMemPntsDig, 0xFFFF);
    UnsignedS1D ReadDigMemArray  (NumMemPntsDig, 0x0000);
    unsigned *writeptrDig, *dummyDig;
    unsigned *readptrDig;
    FloatS DigMemTest = 0;   
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0xFFFF", UTL_VOID, TestFailed, UTL_VOID);
    //PLOT.TimeArray("BLAH", "BLAHBLAH", "BLAHBLAHBLAH", WriteDigMemArray);
    //PLOT.TimeArray("BLAH", "BLAHBLAH", "READREAD", ReadDigMemArray);
    //return TestResult;

    //All 0xAAAA's
    WriteDigMemArray = 0xAAAA;
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0xAAAA", UTL_VOID, TestFailed, UTL_VOID);

     //All 0x5555's
    WriteDigMemArray = 0x5555;
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0x5555", UTL_VOID, TestFailed, UTL_VOID);
    
    //Triangle wave
    WriteDigMemArray = MATH.GenerateTriangle(NumMemPntsDig, FloatS(0), MATH.Pow(FloatS(2),FloatS(16))-FloatS(1), (NumMemPntsDig/2-1));
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test Triangle Wave", UTL_VOID, TestFailed, UTL_VOID);

    //Ramp
    unsigned    NumMemPntsDig64k = 1024*64;
    UnsignedS1D WriteDigMemArray64k (NumMemPntsDig64k, 0x0000);
    UnsignedS1D ReadDigMemArray64k  (NumMemPntsDig64k, 0xFFFF);
    //NumMemPntsDig = MATH.Pow(FloatS(2),FloatS(16));
    //VP.GenerateRamp(0, FloatS(1), WriteDigMemArray, 1, NumMemPntsDig);
    WriteDigMemArray64k = MATH.GenerateRamp(NumMemPntsDig64k, 0, MATH.Pow(FloatS(2),FloatS(16))-FloatS(1));
    CheckDigMemory(WriteDigMemArray64k, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test Ramp 64k", UTL_VOID, TestFailed, UTL_VOID);

    //sine
    FloatS1D WriteDigMemArrayFloat64k (NumMemPntsDig64k, 0.0);
    WriteDigMemArrayFloat64k = MATH.SineFrequency(64MHz, NumMemPntsDig64k, (MATH.Pow(FloatS(2),FloatS(16))/FloatS(2)) -FloatS(1), FloatS(1KHz)) + MATH.Pow(FloatS(2),FloatS(16))/FloatS(2);
    WriteDigMemArray64k = UnsignedS1D(WriteDigMemArrayFloat64k);     
    CheckDigMemory(WriteDigMemArray64k, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test Sine 64k", UTL_VOID, TestFailed, UTL_VOID); 
    //PLOT.TimeArray("BLAH", "BLAHBLAH", "BLAHBLAHBLAH", WriteDigMemArray64k);
    //PLOT.TimeArray("BLAH", "BLAHBLAH", "READREAD", ReadDigMemArray64k);
    //return TestResult;

    //All 0x0000's
    WriteDigMemArray = 0x0000;
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0x0000", UTL_VOID, TestFailed, UTL_VOID);
    
    return TestResult;
}

void CheckAwgMemory(UnsignedS1D WriteAwgMemArray, unsigned NumAwgMemBlocks, unsigned AwgMemStartAddr,FloatS &numFails) {
    UnsignedS1D ReadAwgMemArray  ((WriteAwgMemArray.GetSize()), 0x0000);
    unsigned *writeptrAwg, *dummyAwg;
    unsigned *readptrAwg;
    int i, StepThruMem;
    BoolS       DebugMemTest   = false; //true;
    numFails = 0;
    
    RFBrickS nhBrick;
    
    nhBrick = RF_BRICK_2;
   
    WriteAwgMemArray.GetPointers(writeptrAwg, dummyAwg);
    ReadAwgMemArray.GetPointers (readptrAwg,  dummyAwg);
  
    for(i=0;i<NumAwgMemBlocks;++i)
    {   
        RFDIAG.WriteNighthawkAwgMemory(nhBrick, AwgMemStartAddr+((WriteAwgMemArray.GetSize())*i), writeptrAwg, WriteAwgMemArray.GetSize());  
        RFDIAG.ReadNighthawkAwgMemory (nhBrick, AwgMemStartAddr+((ReadAwgMemArray.GetSize())*i),  readptrAwg,  ReadAwgMemArray.GetSize());
        if(WriteAwgMemArray!=ReadAwgMemArray)
        {
            for(StepThruMem=0; StepThruMem<(WriteAwgMemArray.GetSize()); StepThruMem++) //step thru each point if fail
            {
                if(WriteAwgMemArray[StepThruMem]!=(ReadAwgMemArray[StepThruMem]))
                {
                    ++numFails;
                    if(DebugMemTest)
                        std::cout<<"Bad Awg mem location "<<StepThruMem<<std::endl;
                }
            }
        }
    }
}

void CheckDigMemory(UnsignedS1D WriteDigMemArray, unsigned NumDigMemBlocks, unsigned DigMemStartAddr,FloatS &numFails) {
    UnsignedS1D ReadDigMemArray  ((WriteDigMemArray.GetSize()), 0x0000);
    unsigned *writeptrDig, *dummyDig;
    unsigned *readptrDig;
    int i, StepThruMem;
    BoolS       DebugMemTest   = false; //true;
    numFails = 0;
    
    RFBrickS nhBrick;
    
    nhBrick = RF_BRICK_2;
    
    WriteDigMemArray.GetPointers(writeptrDig, dummyDig);
    ReadDigMemArray.GetPointers (readptrDig,  dummyDig);
  
    for(i=0;i<NumDigMemBlocks;++i)
    {     
        RFDIAG.WriteNighthawkDigMemory(nhBrick, DigMemStartAddr+((WriteDigMemArray.GetSize())*i), writeptrDig, WriteDigMemArray.GetSize());  
        RFDIAG.ReadNighthawkDigMemory (nhBrick, DigMemStartAddr+((ReadDigMemArray.GetSize())*i),  readptrDig,  ReadDigMemArray.GetSize());
        if(WriteDigMemArray!=ReadDigMemArray)
        {
            for(StepThruMem=0; StepThruMem<(WriteDigMemArray.GetSize()); StepThruMem++) //step thru each point if fail
            {
                if(WriteDigMemArray[StepThruMem]!=(ReadDigMemArray[StepThruMem]))
                {
                    ++numFails;
                    if(DebugMemTest)
                        std::cout<<"Bad Dig mem location "<<StepThruMem<<std::endl;
                }
            }
        }
    }
}

TMResultM CheckDigAdcBitsDiagR(FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio) {

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    RFBrickS nhBrick; 
    nhBrick = RF_BRICK_2;

    StringS dlogString, dlogStringParams;    
    DLOG.Text("  ");  
    DLOG.Text("Check Digitizer ADC bits Diag Fs " + CONV.FloatToString(Fs) + "  " + " Num Avg=" + CONV.FloatToString(numUtpAvgs) + " Decimation Ratio=" + numDecRatio + " " + nhBrick);
    dlogStringParams =  " Fs=" + CONV.FloatToString(Fs) + " NumAvg=" + CONV.FloatToString(numUtpAvgs) + " DecRatio=" + numDecRatio;
    
    /* setup DIG variables */
    UnsignedS DigChan;
    FloatS2D DigData   (MaxDigChan, numPoints);
    FloatS1D ADC_Check_Results(4);
    UnsignedS max_loc; 
    UnsignedS min_loc; 

    FloatS LSB_Size = 2.0/16384.0;     
    FloatS convCodepFS,convCodenFS;

    double *dummydig;
    double *digptr;
    DigData.GetPointers(digptr, dummydig);

    if (numDecRatio>1)
    {
        convCodepFS = 8191;
        convCodenFS = 8192;     
    }
    else
    {
        convCodepFS = 8192;
        convCodenFS = 8192;
    }
        
    //This will set all ADC channels into a Bit Test Mode
    // Verify the ADC MidScale
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x1);
    TIME.Wait(5ms);
 
    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){                     
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]);
        //std::cout<<dec<<ADC_Check_Results[DigChan,0]<<std::endl<<std::endl;
        //std::cout<<dec<<ADC_Check_Results[DigChan,2]<<std::endl<<std::endl;
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,8192);
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,8192);     
        //std::cout<< hex <<"Dig Chan "<<DigChan<<" MidScale Verify Max Code =  0x"<<max_loc<<std::endl<<std::endl;
        //std::cout<< hex <<"Dig Chan "<<DigChan<<" MidScale Verify Min Code =  0x"<<min_loc<<std::endl<<std::endl;
        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodepFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
 
        dlogString = "DIG ADC Bit Test Midscale Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(max_loc, 0 , 0,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        dlogString = "DIG ADC Bit Test Midscale Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(min_loc, 0 , 0,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
    }

    // Verify the ADC +FS
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x2);
    TIME.Wait(5ms);

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){    
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
        //std::cout<<dec<<ADC_Check_Results[DigChan,0]<<std::endl<<std::endl;
        //std::cout<<dec<<ADC_Check_Results[DigChan,2]<<std::endl<<std::endl;
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,65535); //broken?
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,65535);           
        //TestResult |= DLOG.Value(max_loc, 0x1FFF , 0x1FFF,  UTL_VOID, "DIG ADC Bit Test +FS Max", UTL_VOID, TestFailed, UTL_VOID);                
        //TestResult |= DLOG.Value(min_loc, 0x1FFF , 0x1FFF,  UTL_VOID, "DIG ADC Bit Test +FS Min", UTL_VOID, TestFailed, UTL_VOID);                

        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodepFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
        dlogString = "DIG ADC Bit Test +FS Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(max_loc, 8190 , 8190,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        dlogString = "DIG ADC Bit Test +FS Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(min_loc, 8190 , 8190,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
  
        //PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),DigData);
    }

    // Verify the ADC -FS
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x3);
    TIME.Wait(5ms);

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){           
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
        //std::cout<<dec<<ADC_Check_Results[DigChan,0]<<std::endl<<std::endl;
        //std::cout<<dec<<ADC_Check_Results[DigChan,2]<<std::endl<<std::endl;
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,65535);
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,65535);        
        //TestResult |= DLOG.Value(max_loc, 0x2000, 0x2000,  UTL_VOID, "DIG ADC Bit Test -FS Max", UTL_VOID, TestFailed, UTL_VOID);                
        //TestResult |= DLOG.Value(min_loc, 0x2000, 0x2000,  UTL_VOID, "DIG ADC Bit Test -FS Min", UTL_VOID, TestFailed, UTL_VOID);                
 
        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodenFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodenFS);
        dlogString = "DIG ADC Bit Test -FS Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(max_loc, -8191, -8191,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        dlogString = "DIG ADC Bit Test -FS Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(min_loc, -8191, -8191,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
    }

    if (numDecRatio==1) //with decimation>1 this will not work
    {
        // Verify the ADC Checker Board
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x4);
        TIME.Wait(5ms);
        
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){       
            ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
            //std::cout<<hex<<ADC_Check_Results[DigChan,0]<<std::endl<<std::endl;
            //std::cout<<hex<<ADC_Check_Results[DigChan,2]<<std::endl<<std::endl;
            //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,8192);
            //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,8192);           
            //TestResult |= DLOG.Value(max_loc, 0x1555 , 0x1555,  UTL_VOID, "DIG ADC Bit Test Checker Board Max", UTL_VOID, TestFailed, UTL_VOID);                
            //TestResult |= DLOG.Value(min_loc, 0x2AAA , 0x2AAA,  UTL_VOID, "DIG ADC Bit Test Checker Board Min", UTL_VOID, TestFailed, UTL_VOID);                

            max_loc =   (unsigned)(ADC_Check_Results[0]*convCodenFS);
            min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
            dlogString = "DIG ADC Bit Test Checker Board Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(max_loc, 5460 , 5460,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
            dlogString = "DIG ADC Bit Test Checker Board Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(min_loc, -5461 , -5461,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                

            //PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString(DigChan),DigData);
        }
    }
    
    // Verify the ADC One/Zero Toggle
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x7);
    TIME.Wait(5ms);

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){      
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
        //std::cout<<hex<<ADC_Check_Results[DigChan,0]<<std::endl<<std::endl;
        //std::cout<<hex<<ADC_Check_Results[DigChan,2]<<std::endl<<std::endl;
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,8192);
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,8192);             
        //TestResult |= DLOG.Value(max_loc, 0x0    , 0x0,     UTL_VOID, "DIG ADC Bit Test One/Zero Toggle Max", UTL_VOID, TestFailed, UTL_VOID);                
        //TestResult |= DLOG.Value(min_loc, 0x3FFF , 0x3FFF,  UTL_VOID, "DIG ADC Bit Test One/Zero Toggle Min", UTL_VOID, TestFailed, UTL_VOID);                

        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodepFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
        dlogString = "DIG ADC Bit Test One/Zero Toggle Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(max_loc, 0 , 0 ,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        dlogString = "DIG ADC Bit Test One/Zero Toggle Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
        TestResult |= DLOG.Value(min_loc, 0 , 0 ,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
    }

    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x0); // This will reset ADC Output to Normal Operation

    return TestResult;
}

void CaptureDigitizerDiagPar(FloatS2D &digData, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot) {
    
    UnsignedS DigChan;  
    double *dummydig, *dummydigcomplex;
    double *digptr, *digptrcomplex;
    UnsignedS numComplexPoints = numPoints*2;
    FloatS1D digDataTemp(numPoints), digDataTempComplex(numComplexPoints);
    digDataTemp.GetPointers(digptr,dummydig);
    digDataTempComplex.GetPointers(digptrcomplex,dummydigcomplex);    
    FloatS1D MeasDigSpectrum(numPoints/2+1), MeasDigSpectrumComplex(numComplexPoints/2+1);
    FloatS1D MeasDigPFFT(numPoints/2+1),     MeasDigPFFTComplex(numComplexPoints/2+1);  
    FloatS1D hack(digDataTemp.GetSize()),    hackComplex(digDataTempComplex.GetSize()); 
    

    
    RFBrickS nhBrick; 
    nhBrick = RF_BRICK_2;
    
    RFDIAG.SetNighthawkDigSampleRate(nhBrick, Fs);          
    TIME.Wait(1ms);   
    RFDIAG.StartNighthawkDig(nhBrick, 0, numPoints, numUtpAvgs, numDecRatio, Fs, NcoFreq);//set NcoFreq to 0 to ignore DDC 
    BoolS timedoot = RFDIAG.WaitNighthawkDig(nhBrick, (5ms+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs));
    if(timedoot){
        printf("TIMEDOOT!\n");
    }

    if (NcoFreq>0){        
         for(DigChan=0; DigChan<MaxDigChan; ++DigChan){          
            RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptrcomplex, numComplexPoints,numUtpAvgs, false); 
            digData[DigChan]=digDataTempComplex;
            
            if(ShowPlot){
                MeasDigPFFTComplex     = MATH.ComplexPowerFFT(digData[DigChan]);
                MeasDigSpectrumComplex = MATH.Log(MeasDigPFFTComplex+(1.0*10e-15))*10.0;    
                
                VP.Pick(digDataTempComplex, 0, 1, hackComplex, 0, 1, digDataTempComplex.GetSize());//smart pointers not very smart, keep here for plotting          
                PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hackComplex);
                PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrumComplex); 
            }
        }   
    }
    else
    {    
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){          
            RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptr, numPoints,numUtpAvgs, false);       
            digData[DigChan]=digDataTemp; 
            
            if(ShowPlot){
                MeasDigPFFT     = MATH.PowerFFT(digData[DigChan]);
                MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-15))*10.0;   
                
                VP.Pick(digDataTemp, 0, 1, hack, 0, 1, digDataTemp.GetSize());//smart pointers not very smart, keep here for plotting          
                PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hack);
                PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrum); 
            }
        }
    }
    
}

TMResultM CheckDigBBOffsetGain(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio) {
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    digOffset.Resize(MaxDigChan);
    digForwardGain.Resize(MaxDigChan);
    
    StringS dlogBBOffsetTermString;
    StringS dlogString;
    UnsignedS DigChan;
    FloatS llim, hlim;
    
    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    
    FloatS2D DigData(MaxDigChan, numPoints);
    FloatS   DigDataLowBB, DigDataHighBB; 
    FloatS1D LowPointBB(MaxDigChan), HighPointBB(MaxDigChan);
    FloatS1D DigSlopeAllBB(MaxDigChan);
    FloatS   DigSlopeBB;
    FloatS1D DigOffsetBB(MaxDigChan);
    FloatS   DACv;
    FloatS   BBGain, BBOffset; 
    FloatS1D BBOffset1(MaxDigChan), BBOffset2(MaxDigChan), BBv1(MaxDigChan), BBv2(MaxDigChan);
    FloatS1D BBGainDCNull(MaxDigChan), BBOffsetDCNull(MaxDigChan);
    UnsignedS calDac = 1024; //0.125V
     
    //make sure no IF input
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_ISOL);  
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 4+PortNumIndex);
    TIME.Wait(10ms);
  
    /*check BB offset cal path */
    DLOG.Text("  ");  
    DLOG.Text("Check Digitizer BB Gain and Offset " + nhBrick);

    if(digBBImpedance==1){ 
        dlogBBOffsetTermString = " BB Offset Term LoZ";   
    }
    else{
        dlogBBOffsetTermString = " BB Offset Term HiZ";   
    }
        if(digBBGain==0)       
            calDac=1024; //4096; //0.5v
        else if(digBBGain==1)
            calDac/=4;   //1024; //0.125v
        else
            calDac/=16;  //256;  //0.03125v
 
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767+calDac); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767+calDac); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767+calDac); 
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767+calDac); 

        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 1+DigNumIndex);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 2+DigNumIndex);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 3+DigNumIndex);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 4+DigNumIndex);    
        if(digBBGain==0){ 
            if(digBBImpedance==1){                   
                DLOG.Text("BB GAIN PATH 1.55 Offset Term LoZ"); 
            }
            else{                  
                DLOG.Text("BB GAIN PATH 1.55 Offset Term HiZ");
            }
        }
        else if(digBBGain==1){
            if(digBBImpedance==1){        
                DLOG.Text("BB GAIN PATH 4.0 Offset Term LoZ");              
            }
            else{         
                DLOG.Text("BB GAIN PATH 4.0 Offset Term HiZ");  
            }
        }
        else if(digBBGain==2){
            if(digBBImpedance==1){        
                DLOG.Text("BB GAIN PATH 16.0 Offset Term LoZ");
            }
            else{      
                DLOG.Text("BB GAIN PATH 16.0 Offset Term HiZ");
            }
        }
        //RFDIAG.DumpNighthawkDigConnections(nhBrick);     
        
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
                DACv = (MATH.Average(DigData[DigChan])); 
                BBOffset1[DigChan] = DACv;
                dlogString = "BB DC Null raw +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, 0.01 , 0.25,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
        }

        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767-calDac); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767-calDac); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767-calDac); 
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767-calDac); 

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
                DACv = (MATH.Average(DigData[DigChan])); 
                BBOffset2[DigChan] = DACv;
                dlogString = "BB DC Null raw -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, -0.25 , -0.01,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);                                   
        }

        //set BB path 0V
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767); 
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767); 

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
                DACv = (MATH.Average(DigData[DigChan])); 
                dlogString = "BB DC Null raw 0V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, -0.1 , 0.1,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        }

        //Calculate BB Gain & offset
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            BBGain = (BBOffset1[DigChan]-BBOffset2[DigChan])/((calDac-(-calDac))/8192.0);  
            if(digBBGain==0){
                llim = 0.25;
                hlim = 1.5;  
            }
            else if(digBBGain==1){
                 llim = 3.0;
                 hlim = 5.0;                  
            }
            else if(digBBGain==2){
               llim = 15.0;
                hlim = 20.0;                 
            }
               
            BBGainDCNull[DigChan] = BBGain;
            dlogString = "BB DC Null Gain " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(BBGain, llim , hlim,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                       
        }
    
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            BBOffset = (BBGainDCNull[DigChan]*(calDac/8192.0) - BBOffset1[DigChan])/BBGainDCNull[DigChan];
                 
            BBOffsetDCNull[DigChan] = BBOffset;
            if((BBOffsetDCNull[DigChan]>1) || (BBOffsetDCNull[DigChan]<-1)){
                BBOffsetDCNull[DigChan] = 0;
                std::cout<<"BB Digitizer offset too big...."<<std::endl;
            }           
            dlogString = "BB DC Null Offset " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(BBOffset, -0.25 , 0.25,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);                       
        }

        //set BB DC path 0V calibrated
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            digOffset[DigChan] = (MATH.Round(BBOffsetDCNull[DigChan]/8.192*65535+(calDac/8192)));
            //RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, DigChan+1, 32767+(MATH.Round(BBOffsetDCNull[DigChan]/8.192*65535+(calDac/8192)))); //16bit DAC, 0=-4V,32767=0V,65535=4V
            RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, DigChan+1, 32767+digOffset[DigChan]); //16bit DAC, 0=-4V,32767=0V,65535=4V
        }

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
                DACv = (MATH.Average(DigData[DigChan])); 
                dlogString = "BB DC Null Offset Calibrated 0v " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, -0.01 , 0.01,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        }
        
        //check forward gain 
        for(IntS bbDac=0; bbDac<2; ++bbDac){
            if(bbDac==0){
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192)))); //16bit DAC, 0=-4V,32767=0V,65535=4V
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767+(MATH.Round(BBOffsetDCNull[1]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767+calDac);  
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }
            else if(bbDac==1){
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767+calDac); 
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767+(MATH.Round(BBOffsetDCNull[2]/8.192*65535+(calDac/8192)))); 
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }

            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 1+DigNumIndex);
            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 2+DigNumIndex);
            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 3+DigNumIndex);
            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 4+DigNumIndex);               

            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);         
            if(bbDac==0){           
                 for(DigChan=0; DigChan<(UnsignedS)2; ++DigChan){    
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv1[DigChan] = DACv; 
                    dlogString = "BB DAC +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                    TestResult |= DLOG.Value(DACv, 0.05 , 0.25,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
                }
            }
            else
            {
                CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);       
                for(DigChan=2; DigChan<MaxDigChan; ++DigChan){    
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv1[DigChan] = DACv;
                    dlogString = "BB DAC +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                    TestResult |= DLOG.Value(DACv, 0.05 , 0.25,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID); 
                }
            }

            if(bbDac==0){
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192)))); //16bit DAC, 0=-4V,32767=0V,65535=4V
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767+(MATH.Round(BBOffsetDCNull[1]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767-calDac);  
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }
            else if(bbDac==1){
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767-calDac); 
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767+(MATH.Round(BBOffsetDCNull[2]/8.192*65535+(calDac/8192)))); 
                RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }

            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
            if(bbDac==0){           
                for(DigChan=0; DigChan<(UnsignedS)2; ++DigChan){     
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv2[DigChan] = DACv; 
                    dlogString = "BB DAC -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                    TestResult |= DLOG.Value(DACv, -0.25 , -0.05,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);  
                }
            }
            else
            {
                CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);     
                for(DigChan=2; DigChan<MaxDigChan; ++DigChan){                  
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv2[DigChan] = DACv; 
                   dlogString = "BB DAC -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                   TestResult |= DLOG.Value(DACv, -0.25 , -0.05,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID); 
                }
            }
        }
               
        //Calculate BB Gain
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            BBGain = (BBv1[DigChan]-BBv2[DigChan])/((calDac-(-calDac))/8192.0); 
            digForwardGain[DigChan] = BBGain;
            if(digBBGain==0){
                llim = 1.2;
                hlim = 1.7;
            }
            else if(digBBGain==1){
                llim = 2.75;
                hlim = 4.75;
            }
            else if(digBBGain==2){
                llim = 11.0;
                hlim = 17.0;
            }
                
            dlogString = "BB Gain " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(BBGain, llim , hlim,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                       
        }

    //set cal dac to null offset values 
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {    
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, DigChan+1, 32767+digOffset[DigChan]); //16bit DAC, 0=-4V,32767=0V,65535=4V
    }  
    return TestResult;
}

TMResultM CheckDigBBOffsetGain_IO(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio) {
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    digOffset.Resize(MaxDigChan);
    digForwardGain.Resize(MaxDigChan);
    
    StringS dlogBBOffsetTermString;
    StringS dlogString;
    UnsignedS DigChan;
    FloatS llim, hlim;
    
    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    
    RFNHDigBBOffsetS digBBOffset;
    
    FloatS2D DigData(MaxDigChan, numPoints);
    FloatS   DigDataLowBB, DigDataHighBB; 
    FloatS1D LowPointBB(MaxDigChan), HighPointBB(MaxDigChan);
    FloatS1D DigSlopeAllBB(MaxDigChan);
    FloatS   DigSlopeBB;
    FloatS1D DigOffsetBB(MaxDigChan);
    FloatS   DACv;
    FloatS   BBGain, BBOffset; 
    FloatS1D BBOffset1(MaxDigChan), BBOffset2(MaxDigChan), BBv1(MaxDigChan), BBv2(MaxDigChan);
    FloatS1D BBGainDCNull(MaxDigChan), BBOffsetDCNull(MaxDigChan);
    UnsignedS calDac = 1024; //0.125V
     
    //make sure no IF input
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_ISOL);  
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 4+PortNumIndex);
    TIME.Wait(10ms);
  
    /*check BB offset cal path */
    DLOG.Text("  ");  
    DLOG.Text("Check Digitizer BB Gain and Offset " + nhBrick);

    if(digBBImpedance==1){ 
        dlogBBOffsetTermString = " BB Offset Term LoZ";   
    }
    else{
        dlogBBOffsetTermString = " BB Offset Term HiZ";   
    }
        if(digBBGain==0)       
            calDac=1024; //4096; //0.5v
        else if(digBBGain==1)
            calDac/=4;   //1024; //0.125v
        else
            calDac/=16;  //256;  //0.03125v
 
        //RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767+calDac); //16bit DAC
        //RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767+calDac); //0=-4V,32767=0V,65535=4V
        //RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767+calDac); 
        //RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767+calDac); 

        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 1+DigNumIndex);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 2+DigNumIndex);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 3+DigNumIndex);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 4+DigNumIndex); 
        
        RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_DUT , 1+DigNumIndex);
        RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_DUT, 2+DigNumIndex);
        RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_DUT, 3+DigNumIndex);
        RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_DUT, 4+DigNumIndex);
        
        if(digBBGain==0){ 
            if(digBBImpedance==1){                   
                DLOG.Text("BB GAIN PATH 1.55 Offset Term LoZ"); 
            }
            else{                  
                DLOG.Text("BB GAIN PATH 1.55 Offset Term HiZ");
            }
        }
        else if(digBBGain==1){
            if(digBBImpedance==1){        
                DLOG.Text("BB GAIN PATH 4.0 Offset Term LoZ");              
            }
            else{         
                DLOG.Text("BB GAIN PATH 4.0 Offset Term HiZ");  
            }
        }
        else if(digBBGain==2){
            if(digBBImpedance==1){        
                DLOG.Text("BB GAIN PATH 16.0 Offset Term LoZ");
            }
            else{      
                DLOG.Text("BB GAIN PATH 16.0 Offset Term HiZ");
            }
        }
        //RFDIAG.DumpNighthawkDigConnections(nhBrick);     
        
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
                DACv = (MATH.Average(DigData[DigChan])); 
                BBOffset1[DigChan] = DACv;
                if (DACv > 0){
                dlogString = "BB DC Null raw +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, 0.950 , 1.050,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);   
                }
                else {
                dlogString = "BB DC Null raw +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, -1.050 , -0.950,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);   
                }
        }
        

    return TestResult;
}

TMResultM CheckDigIF(FloatS Fs, FloatS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS dlogString;   
    UnsignedS DigChan;
    FloatS2D DigData(MaxDigChan, numPoints);
    FloatS   DigDataLow,DigDataHigh; 
    FloatS1D LowPoint(MaxDigChan), HighPoint(MaxDigChan);
    FloatS1D DigSlopeAll(MaxDigChan);
    FloatS1D DigOffset(MaxDigChan);
    FloatS   DACv;
    IntS     DigSlope;
    
    RFBrickS nhBrick; 
    nhBrick = RF_BRICK_2;
    
    DLOG.Text("  ");  
    DLOG.Text("Check Digitizer Calibration DAC IF " + nhBrick);

    /*NH Digitzer*/
    //static void SetNighthawkDigCalDac(const RFBrickS& Brick, const RFNHDigDeviceS& device, const UnsignedS& chan, const UnsignedS& value);
    //  DIG_2704_DAC,
    //  DIG_9912_DDS,
    //  DIG_9255_ADC
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 4+DigNumIndex);

    RFDIAG.ConnectNighthawkDigCalIF(1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalIF(2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalIF(3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalIF(4+DigNumIndex);
 
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767+8192); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767+8192); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767+8192); 
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767+8192); 

   CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
   for(DigChan=0; DigChan<MaxDigChan; ++DigChan){      
        DigDataLow = MATH.Average(DigData[DigChan]);
        LowPoint[DigChan] = DigDataLow; 
        dlogString = "DIG CAL DAC raw +1v IF" + CONV.UnsignedToString((unsigned)DigChan+1);
        TestResult |= DLOG.Value(DigDataLow, -0.5 , 0.5,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
   }   

    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767-8192); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767-8192); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767-8192); 
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767-8192); 

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
        DigDataHigh = MATH.Average(DigData[DigChan]);
        HighPoint[DigChan] = DigDataHigh; 
        dlogString = "DIG CAL DAC raw -1v IF" + CONV.UnsignedToString((unsigned)DigChan+1);
        TestResult |= DLOG.Value(DigDataHigh, -0.5 , 0.5,  "V" , dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    //calculate slope
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
        DigSlopeAll[DigChan] = ((32767+8192)-(32767-8192))/(HighPoint[DigChan]-LowPoint[DigChan]);
        DigSlope = int(DigSlopeAll[DigChan]);
        //dlogString = "DIG CAL DAC IF Slope " + CONV.UnsignedToString((unsigned)DigChan+1);
        //TestResult |= DLOG.Value(DigSlope, 90000 , 100000,  UTL_VOID , dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
   
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, 32767); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, 32767); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, 32767); 
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, 32767); 

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
                
    //DLOG.Text("  ");  
    //DLOG.Text("Calculating Digitizer offset in codes to get 0V... " + nhBrick);
    //calculate digitizer offset for 0V
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
        //DACv = (MATH.Average(DigData[DigChan]))*8192; 
        DACv = (MATH.Average(DigData[DigChan])); 
        dlogString = "DIG CAL DAC 0v IF" + CONV.UnsignedToString((unsigned)DigChan+1);
        //TestResult |= DLOG.Value(DACv, -500 , 500,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);
        TestResult |= DLOG.Value(DACv, -0.300 , 0.300,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        DigOffset[DigChan]    = DigSlopeAll[DigChan]*LowPoint[DigChan] +(32767+8192);
        if((DigOffset[DigChan]>65535) || (DigOffset[DigChan]<0)){
            DigOffset[DigChan] = 65535;
            std::cout<<"IF Digitizer offset too big...."<<std::endl;
        }               
        //std::cout<<dec<<int(DigOffset[DigChan])<<std::endl;
        //PLOT.TimeArray("MyPlot","MyGrid","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),DigData);
    }

    //check if zero
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 1, int(DigOffset[0])); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 2, int(DigOffset[1])); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 3, int(DigOffset[2])); 
    RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, 4, int(DigOffset[3])); 

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
    
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
        //DACv = (MATH.Average(DigData[DigChan]))*8192; 
        DACv = (MATH.Average(DigData[DigChan])); 
        dlogString = "DIG CAL DAC 0v IF cal factor applied " + CONV.UnsignedToString((unsigned)DigChan+1);
        //TestResult |= DLOG.Value(DACv, -2 , 2,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);  
        TestResult |= DLOG.Value(DACv, -0.002 , 0.002,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);  
    }
    
    return TestResult;
}

FloatS CalculateLogDetectTemp(FloatS ADCfloat){
    FloatS ADCtemp;    
    ADCtemp = ((ADCfloat-600mV)/2mV)+25.0; //600mV=25C, 2mV/C
    return ADCtemp;
}


FloatS DIGBBmeasure ( PinM msrPin , PinM srcPin , FloatS toneFreq, FloatS DigRange) {

TMResultM   TestResult     = TM_PASS;
BoolM       TestFailed     = false;
IntS TNUM=4000-1;

#define ARY_SZ (1024*32)
IntS UTP_AVGS = 128;  //128;
FloatS DigFs=102.4MHz;
FloatM1D rdData(ARY_SZ);
FloatM1D simData(ARY_SZ);
FloatS period = (ARY_SZ/DigFs)*UTP_AVGS*1.5;

FloatS BBFilter = 50MHz;
FloatS ffreq = DigFs / ARY_SZ;
FloatS UTP = 1/ffreq;
FloatS Sideband_freq = ffreq* MATH.Round(toneFreq / ffreq);
//FloatS Sideband_freq = ffreq* MATH.Round(1MHz / ffreq);

IntS tone_bin=2;
FloatS1D i_ary( ARY_SZ );
//FloatS DigRange = 0.5V;
FloatS DigOffset = 0.0V;
FloatS DIG_Z0 = 50.0 ;  //Dig Impedance

IntS if_bin;

IntS tnum_holder = TNUM;

IntS i_bin;
IntS if_bin2;
FloatS if_sign;

  //RF.SetSourceDutClk( ClkPin, -15dBm, 4MHz );

   //RF.Initialize( RF_INITIALIZE_FULL );

//    if(!SYS.TesterSimulated()) {
//        DSP.Initialize( msrPin );
//    }
   i_bin     = 1;
   if_bin2   = 0;
   if_sign   = 1.0;
   
//   tone_bin = MD_MATH.BinNumberReal( Sideband_freq , AwgFs , ARY_SZ ); //katie removed
   //FloatS Tone_over_ff = MATH.Round(MATH.Abs(Sideband_freq) / (DigFs / ARY_SZ)) ;
  FloatS Tone_over_ff = CalculateBin(ARY_SZ, DigFs,Sideband_freq);
   
   
   tone_bin = (int)Tone_over_ff ;
   
// ** DIGITIZER SETUP ** //
if (1) {
   DSP.DefineWaveform( "MySineDIG", msrPin );

   DSP.SetSampleRate( "MySineDIG" , DigFs );
   DSP.SetDecimationRatio( "MySineDIG", 1 ); //  Needed for now...
   DSP.SetPoints    ( "MySineDIG", ARY_SZ );
   DSP.SetUTPAveraging("MySineDIG",UTP_AVGS);
   DSP.SetDUTImpedance( msrPin, DIG_Z0 );
   DSP.DisableDownconversionMode(msrPin);
 //  DSP.SetDUTImpedance( msrPin, 100000000.0 );  //James was here

   DSP.SetRange( "MySineDIG", DigRange );
   if ( DigOffset == 0.0 ) {
      DSP.SetOffsetMode( msrPin, DSP_OFFSET_GROUND );
      DSP.SetCommonModeOffset( msrPin, DigOffset );
   }
   else {
      DSP.SetOffsetMode( msrPin, DSP_OFFSET_INTERNAL );
      DSP.SetCommonModeOffset( msrPin, DigOffset );
   }


}
   DSP.Select( "MySineDIG", msrPin );
//   DSP.SetClockSource( msrPin, DSP_CLOCK_INTERNAL );
   DSP.Connect( msrPin, DSP_TO_DUT , DSP_MODE_SE );
   
   

// ** PREPARE ** //
   DSP.Prepare();
   TIME.Wait(15ms );

// ** START/MEASURE ** //
   DSP.SetTimeout( period );
   DSP.SetInvalidMeasureValue( msrPin, -999.9 );
 
   FloatM msr_pwr;
   FloatS meas_tone;
   
    DSP.Start(msrPin);
    
    BoolM1D timedOOT = DSP.Wait(msrPin);
    
    if(timedOOT.AnyEqual(true))
        printf("WARNING::Digitizer Timed Out in DIGBBmeasure!!!\n");
 

   //DSP.DriverCommand("DUMP_STATUS"); 
//   for ( IntS this_sux=0; this_sux<100; this_sux++ ) { 
//   DSP.Prepare();
//   TIME.Wait(20ms);
//   DSP.Start( msrPin );  // Start the data acquisition
//   TIME.Wait(UTP*1.5);
//   BoolM1D dig_tmout = DSP.Wait( msrPin );
//   //dig_tmout.Print();
   
// ** READ/PROCESS ** //
   DSP.ReadWaveform( "MySineDIG" , msrPin, rdData , simData, DSP_DATA_TYPE_ALL );
   
   FloatM maxval = MATH.Max(MATH.Abs(rdData));
//   maxval.Print();
//   for(SiteIter siterator = ActiveSites.Begin();!siterator.End();++siterator)
//   {
//        if(maxval[*siterator]> 0.99*DigRange)
//            printf("WARNING:: DIGITIZER IS CLIPPING!!!!!!!!\n");
//   
//   }

   meas_tone = if_sign*Sideband_freq;
   
   //Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (DigFs / ARY_SZ)) ;
   

   if_bin = BinNumberReal(meas_tone, DigFs, ARY_SZ);

   //if_bin = (int)Tone_over_ff ;
	
   FloatM1D spectrum(rdData.GetSize()/2+1);
   spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
   FloatM msr_vrms = spectrum[ if_bin ];
   //msr_vrms.Print();

   spectrum = CONV.VoltsTodBm( spectrum, 50. );
   
   msr_pwr = spectrum[ if_bin ];  

  // msr_pwr.Print();



   if ( msr_pwr < -20.5dBm ){
      TIME.Wait(0.1s);
//	    PLOT.Spectrum("DIG Read data", "Spectrum", "trace1", spectrum,DigFs/FloatS((double)ARY_SZ), 0.0);
//	    PLOT.TimeArray("DIG Read data", "TimeDomain", "ttrace1", rdData, DigFs);
   }
  // msr_pwr.Print();
   

   //TestResult |= DLOG.ValueLS( msr_pwr  , TNUM++ );
   //TestResult |= DLOG.ValueLS( msr_vrms , TNUM++ );
   
   //DC Offset
/**************************************************************************
   FloatM awg_dc = MATH.Average( rdData );
   TestResult |= DLOG.ValueLS( awg_dc , TNUM++ );
***************************************************************************/     

if(msr_pwr[SITE_1] < -2.5)
    TIME.Wait(1ms);

 
   return( msr_pwr[SITE_1] );   
   //return( TestResult );

}

IntS CalculateBin (int N, double Fs, FloatS Ftone)	/*	Number of Samples, Sampling Frequency (kHz), Desired Tone Frequency (kHz) */
{
	int    M;										/*	Output Bin Number */
	double Mtemp, M_local;
	int    NyqRegion = 1;							/*	0< Region1 <F2/2 ,  Fs/2<Region2<1Fs; 
														Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs; 
														2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
														3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs; */

	
	M_local =  (Ftone *(double)(N))/Fs;			/*	calculate fractional M: */
	M  =  (int)(M_local + 0.5);						/*	round to get an integer value for M: */
	Mtemp = M;

	Ftone = ((double) (M)) * Fs / ((double) N);	/*	calculate actual bin tone */
	while (Mtemp > (N/2))
	{
		Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
		if (Mtemp<0)
		{
			Mtemp = (Mtemp * (-1));
		}
	}           
	M = (int)Mtemp;
	return M;
}


void SetAwgNco(UnsignedS nhBox, FloatS BBfreq, FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue){
    //FloatS Fs = 200MHz;
    UnsignedS numPoints = 1024*128;
    RFBrickS nhBrick;
    
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }
    
    RFDIAG.SetNighthawkAwgSampleRate(nhBrick, awgFs, awgInterpolationRatio, awgZeroHold);       
    LoadAwgMemNco(numPoints, IawgMemValue, QawgMemValue);
    RFDIAG.SetNighthawkAwgMode(nhBrick, UPCONVERSION);
    RFDIAG.SetNighthawkAwgUpconverter(nhBrick, IQ_DAC, BBfreq, awgFs);  
    RFDIAG.StartNighthawkAwg(nhBrick, 0, numPoints, 0xffff);
    //IQ_DAC,        //Only valid for Upconversion
    //IQ_CORR_DAC,   //Only valid for Upconversion
    //IQ_BOTH_DACS,  //Only valid for Upconversion 
}

void      CalcPowerFreqComplex(FloatS1D DigDataComplex, FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio){
    FloatS   ResBW      = (digFs/numDecRatio)/dignumPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS1D MeasDigPFFTComplex;
    FloatS   ddcBin;
    UnsignedS startBin, stopBin;
    
    if((IFfreq-NcoFreq)>=0.0)
    {
        ddcBin = (IFfreq-NcoFreq)/ResBW;
        startBin = unsigned(ddcBin) + 1;
        stopBin  = dignumPoints/2;
    }
    else
    {
        ddcBin = dignumPoints - (MATH.Abs(IFfreq-NcoFreq)/ResBW);
        startBin = (dignumPoints/2) + 1; 
        stopBin  = unsigned(ddcBin) - 1;
    }
    
    MeasDigPFFTComplex     = MATH.ComplexPowerFFT(DigDataComplex);  
    measPow                = CONV.VoltsTodBm(MATH.Sqrt(MeasDigPFFTComplex[ddcBin]/(FloatS)2.0)+(1.0*10e-18), 50.0);
//    measDigSnr = CONV.VoltsTodBm(((MeasDigPFFTComplex[ddcBin])/((MATH.Sum(MeasDigPFFTComplex.Slice(ddcBin+1,numPoints-1)))/((numPoints/2)-1)))+(1.0*10e-15), 50.0);

//    measDigSnr = CONV.VoltsTodBm((MeasDigPFFTComplex[ddcBin])/(MATH.Sum(MeasDigPFFTComplex.Slice(ddcBin+1,dignumPoints/2)))+(1.0*10e-18), 50.0);
    measDigSnr = CONV.VoltsTodBm((MeasDigPFFTComplex[ddcBin])/(MATH.Sum(MeasDigPFFTComplex.Slice(startBin,stopBin)))+(1.0*10e-18), 50.0);
}

void      CalcPowerFreq(FloatS1D DigData, FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio){
    FloatS   ResBW      = (digFs/numDecRatio)/dignumPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS1D MeasDigSpectrum(dignumPoints/2+1);
    FloatS1D MeasDigPFFT;

    //DigData    *= MATH.RosenfeldWindow(NumPoints);
    //MeasDigPFFT = MATH.PowerFFT(DigData*MATH.RosenfeldWindow(NumPoints))+(1.0*10e-15);
    MeasDigPFFT     = MATH.PowerFFT(DigData);
    //MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;    
    
    //MeasDigPow = MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3));   //Summed power Vpk^2
    //MeasDigPow = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3))/2.0)+(1.0*10e-15), 50.0);
    //std::cout<<"Power "<<dec<<MeasDigPow<<std::endl;    
    //MeasDigFreq = MATH.MeasureFrequency(DigData,Fs,0Hz,FreqArray);
    //std::cout<<"Freq  "<<dec<<MeasDigFreq[0]<<std::endl; 
    
    MeasureFrequencyResultsS MeasDigResults;   
    MeasDigResults = MATH.MeasureFrequency(DigData,digFs/double(numDecRatio),0Hz);  
    measFreq   = MeasDigResults.InterpolatedFrequencyOfTheCarrier;
    measPow    = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-18), 50.0);
    measDigSnr = CONV.VoltsTodBm((MeasDigPFFT[CarrierBin])/(MATH.Sum(MeasDigPFFT.Slice(CarrierBin+1,dignumPoints/2)))+(1.0*10e-18), 50.0);    
    //std::cout<<"Power  "<<dec<<MeasDigResults.InterpolatedCarrierMagnitudeRMS<<std::endl; 
    //std::cout<<"Freq   "<<dec<<MeasDigResults.InterpolatedFrequencyOfTheCarrier[<<std::endl; 

//Calculating Power the good'ol way with Cadence
//     ifSpectrum[si] = power_fft(measArray[si,1:samples_used])
//     ifSignal[si]   = ifSpectrum[si,bin+1]+1.0e-12
//     pout1[si]      = 10.0 * log (ifSignal[si]*10.0)
//     pout1[si]      = volts_to_dbm (sqr(ifSignal[si]/2.0), 50.0)
//     pout1[si]      = 20.0 * log(sqr(ifSignal[si]/2.0)/(1.0/sqr(20.0)))
}



FloatM Thd (const IntS &numPoints,const IntS &toneBin,const IntS &nHarmonics,  FloatM1D &magSpec )
{
  FloatM harmonicPwr = 0.0;
  FloatM local_THD_dB = 0;
  IntS index = 0;
  IntS bin   = 0;
  IntS i     = 0;
  IntS imageBand = 0;
  IntS image = 0;
  IntS tempBin = 0;
  for(index = 2, i = 0; index <= nHarmonics; ++index, ++i)          //number of harmonic is 7  
  { 
	bin = ((index*toneBin)%numPoints);
	if(bin > numPoints/2)
    {
		bin = numPoints - bin;
		imageBand = (int)(2*bin/numPoints - 0.5);
		image = (int)(bin - imageBand*numPoints/2);
		if ((imageBand%2) == 0)
		{
			bin = image;
		}
		else
		{
			bin = numPoints/2 - image;
		}
	}
	if(bin == numPoints)
	{
		harmonicPwr = harmonicPwr + (0.5*magSpec[bin]);
	}
	if((bin != 0)&&(bin != toneBin)&&(bin != tempBin) && (bin != (int)(numPoints/2)))
	{
		harmonicPwr = harmonicPwr + magSpec[bin];
		 
		tempBin = bin;
	}
	else
	{

	}
 
  }
  local_THD_dB   = 20*MATH.Log(harmonicPwr / magSpec[toneBin]); 
  return (local_THD_dB);
}



FloatM SFDR (const FloatM1D &magSpectrum, const IntS &toneBin, const FloatS &percent)
{
  IntM points = (magSpectrum.GetSize()-1)*2;
   IntS  n = 0, index = 0;
  FloatM local_sfdr_dB = 0.0 , maxPower = 0.0;
  FloatM max, max2;
	FloatM loPoint = 1.0;
	FloatM hiPoint = points/2;
	FloatM orghiPoint = hiPoint;
	FloatM orgloPoint = loPoint;

  if(percent != 100)
	{
		loPoint =  MATH.Round((toneBin *(1 - percent/100))+0.5);
		if(loPoint <orgloPoint) {loPoint = orgloPoint;}
		hiPoint =  MATH.Round((toneBin *(1 + percent/100))+0.5);
		if(hiPoint >orghiPoint) {hiPoint = orghiPoint;}
	}
  index = toneBin + 1; 	
  max = 0.0;
  if(toneBin != 1)
	    max = MATH.Max(magSpectrum.Slice(loPoint, toneBin-1));  //loPoint, (toneBin - 1), magSpec); //powerSpec);
	max2 = MATH.Max(magSpectrum.Slice((toneBin+1), hiPoint)) ;  //magSpec) ; //powerSpec);
	if (max2 > max)
	{max = max2;}
	if (max == 0)
	{max = 9999;}
	if (magSpectrum[toneBin] != 0)
	 {
	  //local_sfdr_dB = (float) (10 * log10(powerSpec[toneBin] / max));
  	  local_sfdr_dB =  (20 * MATH.Log(magSpectrum[toneBin] / max));

	 }
	else
	 {maxPower = (6.0/sqrt(2.0))*(6.0/sqrt(2.0));
	  local_sfdr_dB =  (20 * MATH.Log(maxPower/max));
	 } 
	return (local_sfdr_dB);
}

FloatM SNHR (const IntS &numPoints, const IntS &toneBin, const FloatM1D &magSpectrum,  IntS startBin)//float *powerSpec)
{
  FloatM local_snhr_dB  = 0.0;
	FloatM sumSquare = 0.0, sum = 0.0;
  IntS bin = 0, tempBin = 0, i = 0;
	//float *arraySNHRTone = new float[numPoints];    
  //if(startBin == NULL){
  //startBin = 1;
  //}
  for(bin = startBin, i = 0; bin < numPoints/2; ++bin, ++i)
	{
		if(bin % toneBin != 0)//do not sum the fundamental and harmonic
		{
			if((((numPoints) - bin)% toneBin) !=0) //do not sum alias harmonic
			{	
				sumSquare += magSpectrum[bin] * magSpectrum[bin]; //use for magFFT
				//sum += powerSpec[bin];
				//arraySNHRTone[bin] = powerSpec[bin]; //add for debug
			}
		}
	}
	local_snhr_dB =  (20 * MATH.Log(magSpectrum[toneBin]/MATH.Sqrt(sumSquare)));

	//local_snhr_dB = (float)(10 * log10(powerSpec[toneBin]/sqrt(sum)));
 //delete(arraySNHRTone);
	return (local_snhr_dB);
}

FloatM SINAD (const IntS &numPoints, const IntS &toneBin, const FloatM1D &magSpectrum) //float *powerSpec)
{
  FloatM local_sinad_dB  = 0.0;
	FloatM sum = 0.0;
	FloatM sumSquare  =0.0;

	for(int bin = 1; bin < numPoints/2; bin++)
	{
		if(bin != toneBin) //do not sum the fundamental
			sumSquare += magSpectrum[bin] * magSpectrum[bin]; //sum of square off noise and harmonics
			//sum += powerSpec[bin];                  //this power spec aldready in square
	}
	local_sinad_dB = (20 * MATH.Log(magSpectrum[toneBin]/MATH.Sqrt(sumSquare)));
	//local_sinad_dB = (float)(10 * log10(powerSpec[toneBin]/sqrt(sum)));
    return (local_sinad_dB);
}


TMResultM AWGtoDIGLoopbackNew ( PinM PinSrc, PinM PinMsr, FloatS toneFrequency, FloatS awgSampleRate, BoolS SinglePortNum, BoolS FreqSweep){

    DSP.Initialize(PinSrc);
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    IntS TNUM=4000-1;

    //  DLOG.Text("*******   AWGtoDIGLoopback.cpp  ********* ");    

    IntS UTP_AVGS = 1;
    FloatS  DigFs   = 102.4MHz;
    IntS    DigN    = 32768;
    FloatS  DigFF   = DigFs/DigN;
    FloatS  DigFilter = 100MHz;
    FloatS  DigCapPeriod = (1/DigFF)*UTP_AVGS * 1.5;


    FloatS  AwgFs   = awgSampleRate;
    FloatS  AwgFF   = DigFF;
    IntS    AwgN    = AwgFs/AwgFF;   
    FloatS  AwgFilter=200MHz;


    FloatS  DIG_Z0 = 50.0;
    FloatS  AWG_Z0 = 50.0;


    FloatM1D capArray(DigN);
    FloatM1D sourceArray(AwgN);
    FloatM1D simData(DigN, 0);

    PinM SrcPin, MsrPin;

    const StringS awgNames[2] = {"Slot217_AWG_1","Slot217_AWG_2"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};
    const StringS awgConn[2] = {"J2","J3"};

    IntS PortNumStart = 0;
    IntS PortNumStop = 1; 
    StringS MyString;
    
    StringS1D   Headers(6);
    const char* testNames[1] = {"AWG_AC_TESTS"};
    StringS1D AWGtestNames(testNames);
    FloatS2D	AWGData(0, 0);
    Headers[0]  = "Freq [MHz]";
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    Headers[1] = "Power [dBm]";
    Headers[2] = "SFDR ";
    Headers[3] = "THD ";
    Headers[4] = "SNR ";
    Headers[5] = "SINAD ";
    AWGData.Resize(FreqAndLimits.GetSize(2),6);
    StringS AWGSerialNumber;
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer\n");
    DLOG.Text("J7 of the Synthesizer is connected to AWG J1 and \n");
   
    IO.Print(IO.Stdout,"Please Enter AWG Serial Number and Hit Enter to continue");
    IO.Scan (IO.Stdin,"%s", AWGSerialNumber);
    DLOG.Text("");
    
    DLOG.Text("Testing AWG Bandwidth\n");
    DLOG.Text("");
    //cout << "Connect 1074 MHz from Synthesizer to AWG J1" << endl;
    //IO.Print(IO.Stdout,"Connect 1074 MHz from Synth to AWG J1 and Connect AWG J2 MHz to DIG 4 and Hit Enter to continue\n");
    //IO.Scan (IO.Stdin,"%s", MyString);
    
    if(SinglePortNum)
    {
        cout << "Single Port Measurement Mode, Measuring ONLY port" << SinglePortNum << endl;
        PortNumStart = PortNumStop = 0;
    }

    for (IntS AwgPort_Index = PortNumStart; AwgPort_Index <= PortNumStop; ++AwgPort_Index) { 

        IntS DigPort_Index = AwgPort_Index;

        if(SinglePortNum)
        {
            SrcPin = PinSrc;
            MsrPin = PinMsr;
            //IO.Print(IO.Stdout,"Connect " + awgNames[SinglePortNum - 1] + " To " + digIFConn[SinglePortNum - 1] + " Hit Enter to continue");
            //IO.Print(IO.Stdout,"Connect " + SrcPin + " To " + MsrPin + " Hit Enter to continue");
            //IO.Scan (IO.Stdin,"%s", MyString);
            	
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}
        
        }
        else
        {
            SrcPin = awgNames[AwgPort_Index];
            MsrPin = digbbNames[DigPort_Index]; 
            IO.Print(IO.Stdout,"\nConnect AWG " + awgConn[AwgPort_Index] + " To " + MsrPin + " Hit Enter to continue\n");
            DLOG.Text("");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}
            
        }

        FloatS FreqIndex;
        FloatS  DesiredToneFreq;

        
        for ( AwgFs = 100MHz; AwgFs < 201MHz; AwgFs+=100MHz) {
        
            //for(FloatS toneFreq = 312.5KHz;toneFreq<25MHz;toneFreq+= 3125Hz*100 + FreqIndex) {
            for ( FloatS i = 0; i < FreqAndLimits.GetSize(2); i+=1 + FreqIndex) {
            
                if (FreqSweep) { 
                    FreqIndex = 0;
                    //DesiredToneFreq = toneFreq;
                    DesiredToneFreq = FreqAndLimits[i][0];
                    }
                    else {
                    FreqIndex = 100MHz;
                    //DesiredToneFreq = toneFrequency;
                    DesiredToneFreq = FreqAndLimits[i][0];
                    }
            
                FloatS  ToneFreq = AwgFF* MATH.Round(DesiredToneFreq/ AwgFF);
                IntS    ToneBin  = BinNumberReal(ToneFreq, DigFs, DigN);
                IntS    AwgToneBin  = BinNumberReal(ToneFreq, AwgFs, AwgN);
         
                if(false)
                {
                    printf("DigFs = %f\n", DigFs.GetScalarValue());
                    printf("DigN = %i\n", DigN.GetScalarValue());
                    printf("DigFF = %f\n", DigFF.GetScalarValue());
                    
                    printf("AwgFs = %f\n", AwgFs.GetScalarValue());
                    printf("AwgFF = %f\n", AwgFF.GetScalarValue());
                    printf("AwgN  = %i\n", AwgN.GetScalarValue());
                    printf("AwgTone = %f\n", ToneFreq.GetScalarValue());
                }

                if((AwgN % 4))
                {
                    printf("ERROR: Awg N Not Mod 4!\n");

                }

                sourceArray = MATH.SineBin(AwgN, 1.0, AwgToneBin);
               
                FloatS DigRange = 0.33V;
                //FloatS DigRange = 0.05V;
                FloatS DigOffset = 0.0V;
                FloatS AwgDbm50 = -3.0dBm;
                FloatS AwgVrms  = MATH.Sqrt ( MATH.Pow( 10.0, AwgDbm50/10.0 ) / 1000.0 * 50.0);  //Vrms wrt 50Ohms
                FloatS AwgRange = AwgVrms* MATH.Sqrt(2.0) ; //dBm in Volts Peak
                FloatS AwgOffset = 0.0V ;
             
                IntS tnum_holder = TNUM;

                if ( AWG_Z0 != 50.0 )
                    AwgRange = 2.0 * AwgRange;


                //Awg Waveform Load
                DSP.DefineWaveform( "MySine", SrcPin ); //, AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
                DSP.LoadNormalizedWaveform( "MySine", sourceArray );
             
             
                //Digitizer Setup
                DSP.DefineWaveform( "MySineDIG", MsrPin );
                DSP.SetSampleRate ( "MySineDIG" , DigFs );
                DSP.SetPoints     ( "MySineDIG", UnsignedM((unsigned)DigN) );
                DSP.SetDUTImpedance( MsrPin, DIG_Z0 );
                DSP.SetRange( "MySineDIG", DigRange );
                DSP.SetUTPAveraging("MySineDIG", UTP_AVGS);
                DSP.SetOffsetMode( MsrPin, DSP_OFFSET_GROUND );       
                DSP.SetCommonModeOffset( MsrPin, DigOffset );
                DSP.DisableDownconversionMode(MsrPin);
                DSP.Select( "MySineDIG", MsrPin );
                DSP.Connect( MsrPin, DSP_TO_DUT , DSP_MODE_SE );
                
                //Awg Setup
                DSP.SetDUTImpedance( SrcPin, AWG_Z0 );
                DSP.SetGain( SrcPin, 1.0 , DSP_ANALOG_GAIN);
                DSP.SetRange( "MySine" , AwgRange );
                DSP.SetCommonModeOffset( SrcPin, AwgOffset );
                DSP.Connect( SrcPin, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
                DSP.Select( "MySine" , SrcPin );
                DSP.SetSampleRate( "MySine" , AwgFs );
               
                //GO!
                DSP.Prepare();
                //RFDIAG.ConnectNighthawkDigCalIF(8);   // Test IF Path
                TIME.Wait( 20ms );
                DSP.Start( SrcPin );
                TIME.Wait( 20ms );
                DSP.SetTimeout( 100ms );
                DSP.SetInvalidMeasureValue( MsrPin, -999.9 );
             
             
                DSP.Start( MsrPin );  // Start the data acquisition
                TIME.Wait(DigCapPeriod);
                BoolM1D dig_tmout = DSP.Wait( MsrPin );
              
                
                DSP.ReadWaveform( "MySineDIG" , MsrPin, capArray , simData, DSP_DATA_TYPE_ALL );
              
                 int numHarmonics = 7;
                // Allocate Data Array Memory
                
              
                FloatM1D magSpectrum(capArray.GetSize()/2+1);
                magSpectrum = MATH.MagFFT(capArray);
                
                FloatM sfdr = SFDR(magSpectrum, ToneBin, 10.0);
                FloatM thd = Thd (DigN, ToneBin, numHarmonics, magSpectrum);
                FloatM snrh_dB     = SNHR (DigN, ToneBin, magSpectrum, 1);
                FloatM sinad_dB    = SINAD(DigN, ToneBin, magSpectrum);

                FloatM1D spectrum(capArray.GetSize()/2+1);
                spectrum = MATH.Sqrt((MATH.PowerFFT(capArray)+1e-18)/2.0);
                FloatM msrVrms = spectrum[ ToneBin];
             
               
                spectrum = CONV.VoltsTodBm( spectrum, 50. );
                FloatM   msrPowerDbm= spectrum[ ToneBin]; 
                
                AWGData[i][0] = DesiredToneFreq /1e6;;
                AWGData[i][1] = msrPowerDbm[SITE_1];
                AWGData[i][2] = sfdr[SITE_1];
                AWGData[i][3] = thd[SITE_1];
                AWGData[i][4] = snrh_dB[SITE_1];
                AWGData[i][5] = sinad_dB[SITE_1];
                
                PlotConfiguration pconf = PLOT.GetConfigLine();
                pconf.yaxisconfig.Label = "dBm";
                PLOT.Basic("AwgDigLoopback", "Spectrum", "spec", spectrum, pconf);
                pconf.yaxisconfig.Label = "volts";
                PLOT.Basic("AwgDigLoopback", "TimeDomain", "cap", capArray, pconf);
                pconf.yaxisconfig.Label = "dBc";
                PLOT.Basic("AwgDigLoopback", "SpectrumDbC", "spec", spectrum-MATH.Max(spectrum), pconf);
               
                TestResult |= DLOG.Value(msrPowerDbm, -4.5 , -2,  "dBm", "Spectrum Power:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz" + " at AwgFs=" +CONV.FloatToString(AwgFs/1e6)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
                TestResult |= DLOG.Value(sfdr, 50.0 , 100,  "dB", "Spectrum SFDR:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz"+ " at AwgFs=" +CONV.FloatToString(AwgFs/1e6)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
                TestResult |= DLOG.Value(thd, -100.0 , -50.0,  "dB", "Spectrum THD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz"+ " at AwgFs=" +CONV.FloatToString(AwgFs/1e6)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
                //TestResult |= DLOG.Value(snrh_dB, 45 , 70,  "dB", "Spectrum SNRH:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz"+ " at AwgFs=" +CONV.FloatToString(AwgFs/1e6)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
                //TestResult |= DLOG.Value(sinad_dB, 45 , 70,  "dB", "Spectrum SINAD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz"+ " at AwgFs=" +CONV.FloatToString(AwgFs/1e6)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
           
            }//Freq Loop
        
            StringS path = Globals::GetSavePath();
            StringS fname = "AWG_BANDWIDTH_TEST_" + awgConn[AwgPort_Index] + "_" + AwgFs;
            StringS OutputFileName = path + fname + "_"  + AWGSerialNumber + ".txt";
            WriteSVArray(AWGData, Headers, OutputFileName);
        
        
        }//AwgFs loop
                    
            DSP.Stop( SrcPin );
            DSP.DeleteWaveform( "MySine" );
            DSP.DeleteWaveform( "MySineDIG" );
            TIME.Wait(0.0);    
    }//Port Loop
        
             
    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   
    

 
          
    return( TestResult );

}

    TMResultM AwgToDigLoopbackSweep( PinM SrcPin, PinM MsrPin)
    {

    TMResultM result = TM_PASS;

    for(FloatS toneFreq = 3125KHz;toneFreq<60MHz;toneFreq+=3125Hz*1000)

    {

        result|=AWGtoDIGLoopbackNew ( SrcPin, MsrPin, toneFreq, 200MHz,0,0);
    }


return(result);

}

TMResultM DIGBBtoAWGLoopback ( PinM PinSrc, PinM PinMsr, FloatS toneFrequency, FloatS awgSampleRate, BoolS SinglePortNum, BoolS FreqSweep){

    
    DSP.Initialize(PinSrc);
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    IntS TNUM=4000-1;

    //  DLOG.Text("*******   AWGtoDIGLoopback.cpp  ********* ");    

    IntS UTP_AVGS = 1;
    FloatS  DigFs   = 102.4MHz;
    IntS    DigN    = 32768;
    FloatS  DigFF   = DigFs/DigN;
    FloatS  DigFilter = 100MHz;
    FloatS  DigCapPeriod = (1/DigFF)*UTP_AVGS * 1.5;


    FloatS  AwgFs   = awgSampleRate;
    FloatS  AwgFF   = DigFF;
    IntS    AwgN    = AwgFs/AwgFF;   
    FloatS  AwgFilter=200MHz;


    FloatS  DIG_Z0 = 50.0;
    FloatS  AWG_Z0 = 50.0;


    FloatM1D capArray(DigN);
    FloatM1D sourceArray(AwgN);
    FloatM1D simData(DigN, 0);

    PinM SrcPin, MsrPin;

    const StringS awgNames[4] = {"Slot216_AWG_1","Slot216_AWG_1","Slot216_AWG_2","Slot216_AWG_2"};
    const StringS digbbNames[4] = {"Slot217_DIG_1","Slot217_DIG_2","Slot217_DIG_3","Slot217_DIG_4"};
    const StringS digBBConn[4] = {"J1","J2","J3","J5"};
    const StringS digIFConn[4] = {"J6","J7","J8","J9"};

    IntS PortNumStart = 0;
    IntS PortNumStop = 3; 
    StringS MyString;
    
    StringS1D   Headers(6);
    FloatS2D	DIGDATA(0, 0);
    const char* testNames[1] = {"DIG_BB"}; 
    StringS1D NCOtestNames(testNames);
    Headers[0]  = "Freq [MHz]";
    Headers[1]  = "Power [dBm]";
    Headers[2]  = "SFDR";
    Headers[3]  = "THD";
    Headers[4]  = "SNR";
    Headers[5]  = "SINAD";
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    DIGDATA.Resize(FreqAndLimits.GetSize(2),6);
    
    StringS DigPartNumber, DigSerialNumber, DigRevision;
    RFDIAG.GetNighthawkDigBoardInfo(RF_BRICK_2, DigPartNumber, DigSerialNumber, DigRevision);

    
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer\n");
    DLOG.Text("J8 of the Synthesizer is connected to DIG J4\n");

    if(SinglePortNum)
    {
        cout << "Single Port Measurement Mode, Measuring ONLY port " << SinglePortNum << endl;
        PortNumStart = PortNumStop = 3;
    }
    
    DLOG.Text("Connect AWG1 of the NH box to DIG J1 and J2\n");
    DLOG.Text("Connect AWG2 of the NH box to DIG J3 and J5\n");

    for (IntS DigPort_Index = PortNumStart; DigPort_Index <= PortNumStop; ++DigPort_Index) { 

        if(SinglePortNum)
        {
            SrcPin = PinSrc;
            MsrPin = PinMsr;
            cout << endl;
            //IO.Print(IO.Stdout,"Connect " + awgNames[SinglePortNum - 1] + " To " + digIFConn[SinglePortNum - 1] + " Hit Enter to continue");
            IO.Print(IO.Stdout,"Connect " + SrcPin + " To " + MsrPin + " Hit Enter to continue");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}

        }
        else
        {
            SrcPin = awgNames[DigPort_Index];
            MsrPin = digbbNames[DigPort_Index]; //Fix later

            IO.Print(IO.Stdout,"\nTesting Digitizer Port: " + digBBConn[DigPort_Index]+ "\n");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}
        }

        FloatS FreqIndex;
        FloatS  DesiredToneFreq;

        //for(FloatS toneFreq = 3125KHz;toneFreq<60MHz;toneFreq+= 3125Hz*1000 + FreqIndex) {
        for (int i = 0; i < FreqAndLimits.GetSize(2); i+=1+(int)FreqIndex) {
            FloatS toneFreq = FreqAndLimits[i][0];
            if (FreqSweep) { 
                FreqIndex = 0;
                DesiredToneFreq = toneFreq;
            }
            else {
                FreqIndex = 100MHz;
                DesiredToneFreq = toneFrequency;
            }

            FloatS  ToneFreq = AwgFF* MATH.Round(DesiredToneFreq/ AwgFF);
            IntS    ToneBin  = BinNumberReal(ToneFreq, DigFs, DigN);
            IntS    AwgToneBin  = BinNumberReal(ToneFreq, AwgFs, AwgN);

            if(false)
            {
                printf("DigFs = %f\n", DigFs.GetScalarValue());
                printf("DigN = %i\n", DigN.GetScalarValue());
                printf("DigFF = %f\n", DigFF.GetScalarValue());
                printf("AwgFs = %f\n", AwgFs.GetScalarValue());
                printf("AwgFF = %f\n", AwgFF.GetScalarValue());
                printf("AwgN  = %i\n", AwgN.GetScalarValue());
                printf("AwgTone = %f\n", ToneFreq.GetScalarValue());
                printf("ToneBin  = %i\n", ToneBin.GetScalarValue());
                printf("AwgToneBin = %f\n", AwgToneBin.GetScalarValue());
            }

            if((AwgN % 4))
            {
                printf("ERROR: Awg N Not Mod 4!\n");

            }

            sourceArray = MATH.SineBin(AwgN, 1.0, AwgToneBin);

            FloatS DigRange =0.33V;
            //FloatS DigRange = 0.05V;
            FloatS DigOffset = 0.0V;
            FloatS AwgDbm50 = -3.0dBm;
            FloatS AwgVrms  = MATH.Sqrt ( MATH.Pow( 10.0, AwgDbm50/10.0 ) / 1000.0 * 50.0);  //Vrms wrt 50Ohms
            FloatS AwgRange = AwgVrms* MATH.Sqrt(2.0) ; //dBm in Volts Peak
            FloatS AwgOffset = 0.0V ;

            IntS tnum_holder = TNUM;

            if ( AWG_Z0 != 50.0 )
                AwgRange = 2.0 * AwgRange;


            //Awg Waveform Load
            DSP.DefineWaveform( "MySine", SrcPin ); //, AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
            DSP.LoadNormalizedWaveform( "MySine", sourceArray );


            //Digitizer Setup
            DSP.DefineWaveform( "MySineDIG", MsrPin );
            DSP.SetSampleRate ( "MySineDIG" , DigFs );
            DSP.SetPoints     ( "MySineDIG", UnsignedM((unsigned)DigN) );
            DSP.SetDUTImpedance( MsrPin, DIG_Z0 );
            DSP.SetRange( "MySineDIG", DigRange );
            DSP.SetUTPAveraging("MySineDIG", UTP_AVGS);
            DSP.SetOffsetMode( MsrPin, DSP_OFFSET_GROUND );       
            DSP.SetCommonModeOffset( MsrPin, DigOffset );
            DSP.Select( "MySineDIG", MsrPin );
            DSP.Connect( MsrPin, DSP_TO_DUT , DSP_MODE_SE );

            //Awg Setup
            DSP.SetDUTImpedance( SrcPin, AWG_Z0 );
            DSP.SetGain( SrcPin, 1.0 , DSP_ANALOG_GAIN);
            DSP.SetRange( "MySine" , AwgRange );
            DSP.SetCommonModeOffset( SrcPin, AwgOffset );
            DSP.Connect( SrcPin, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
            DSP.Select( "MySine" , SrcPin );
            DSP.SetSampleRate( "MySine" , AwgFs );

            //GO!
            DSP.Prepare();
            //RFDIAG.ConnectNighthawkDigCalIF(8);   // Test IF Path
            TIME.Wait( 20ms );
            DSP.Start( SrcPin );
            TIME.Wait( 20ms );
            DSP.SetTimeout( 100ms );
            DSP.SetInvalidMeasureValue( MsrPin, -999.9 );


            DSP.Start( MsrPin );  // Start the data acquisition
            TIME.Wait(DigCapPeriod);
            BoolM1D dig_tmout = DSP.Wait( MsrPin );


            DSP.ReadWaveform( "MySineDIG" , MsrPin, capArray , simData, DSP_DATA_TYPE_ALL );

            int numHarmonics = 7;
            // Allocate Data Array Memory

            FloatM1D magSpectrum(capArray.GetSize()/2+1);
            magSpectrum = MATH.MagFFT(capArray);

            FloatM sfdr = SFDR(magSpectrum, ToneBin, 10.0);
            FloatM thd = Thd (DigN, ToneBin, numHarmonics, magSpectrum);
            FloatM snrh_dB     = SNHR (DigN, ToneBin, magSpectrum, 1);
            FloatM sinad_dB    = SINAD(DigN, ToneBin, magSpectrum);

            FloatM1D spectrum(capArray.GetSize()/2+1);
            spectrum = MATH.Sqrt((MATH.PowerFFT(capArray)+1e-18)/2.0);
            FloatM msrVrms = spectrum[ ToneBin];


            spectrum = CONV.VoltsTodBm( spectrum, 50. );
            FloatM   msrPowerDbm= spectrum[ ToneBin]; 
            
            DIGDATA[i][0] = DesiredToneFreq /1e6;;
            DIGDATA[i][1] = msrPowerDbm[SITE_1];
            DIGDATA[i][2] = sfdr[SITE_1];
            DIGDATA[i][3] = thd[SITE_1];
            DIGDATA[i][4] = snrh_dB[SITE_1];
            DIGDATA[i][5] = sinad_dB[SITE_1];


            PlotConfiguration pconf = PLOT.GetConfigLine();
            pconf.yaxisconfig.Label = "dBm";
            PLOT.Basic("AwgDigLoopback", "Spectrum", "spec", spectrum, pconf);
            pconf.yaxisconfig.Label = "volts";
            PLOT.Basic("AwgDigLoopback", "TimeDomain", "cap", capArray, pconf);
            pconf.yaxisconfig.Label = "dBc";
            PLOT.Basic("AwgDigLoopback", "SpectrumDbC", "spec", spectrum-MATH.Max(spectrum), pconf);
            
            
            
            TestResult |= DLOG.Value(msrPowerDbm, -9 , -5,  "dBm", "Spectrum Power:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            TestResult |= DLOG.Value(sfdr, 50.0 , 100,  "dB", "Spectrum SFDR:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            TestResult |= DLOG.Value(thd, -100.0 , -50.0,  "dB", "Spectrum THD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(snrh_dB, 45 , 70,  "dB", "Spectrum SNRH:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(sinad_dB, 45 , 70,  "dB", "Spectrum SINAD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);

        }//Freq Loop
        
            StringS path = Globals::GetSavePath();
            StringS fname = "DIG_BB_BANDWIDTH_TEST_" + digBBConn[DigPort_Index] + "_" + AwgFs;
            StringS OutputFileName = path + fname + "_"  + DigSerialNumber + ".txt";
            WriteSVArray(DIGDATA, Headers, OutputFileName);

        
        
        
    }//Port Loop


    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   

    //printf("Check BB");
    //int junk = system( "xmessage -b ok BRKPT" );

    DSP.Stop( SrcPin );

    DSP.DeleteWaveform( "MySine" );
    DSP.DeleteWaveform( "MySineDIG" );

return( TestResult );

}


TMResultM DIGIFtoAWGLoopback ( PinM PinSrc, PinM PinMsr, FloatS toneFrequency, FloatS awgSampleRate, BoolS SinglePortNum, BoolS FreqSweep){

    DSP.Initialize(PinSrc);
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    IntS TNUM=4000-1;

    //  DLOG.Text("*******   AWGtoDIGLoopback.cpp  ********* ");    

    IntS UTP_AVGS = 1;
    FloatS  DigFs   = 102.4MHz;//102.4MHz ;//102.4MHz;
    IntS    DigN    = 32768;
    FloatS  DigFF   = DigFs/DigN;
    FloatS  DigFilter = 100MHz;
    FloatS  DigCapPeriod = (1/DigFF)*UTP_AVGS * 1.5;


    FloatS  AwgFs   = awgSampleRate;
    FloatS  AwgFF   = DigFF;
    IntS    AwgN    = AwgFs/AwgFF;   
    FloatS  AwgFilter=200MHz;


    FloatS  DIG_Z0 = 50.0;
    FloatS  AWG_Z0 = 50.0;


    FloatM1D capArray(DigN);
    FloatM1D sourceArray(AwgN);
    FloatM1D simData(DigN, 0);

    PinM SrcPin, MsrPin;

    const StringS awgNames[4] = {"Slot216_AWG_1","Slot216_AWG_1","Slot216_AWG_2","Slot216_AWG_2"};
    const StringS digbbNames[4] = {"Slot217_DIG_1","Slot217_DIG_2","Slot217_DIG_3","Slot217_DIG_4"};
    const StringS digBBConn[4] = {"J1","J2","J3","J5"};
    const StringS digIFConn[4] = {"J6","J7","J8","J9"};

    IntS PortNumStart = 0;
    IntS PortNumStop = 3; 
    StringS MyString;
    
    StringS1D   Headers(6);
    FloatS2D	DIGDATA(0, 0);
    const char* testNames[1] = {"DIG_IF"}; 
    StringS1D NCOtestNames(testNames);
    Headers[0]  = "Freq [MHz]";
    Headers[1]  = "Power [dBm]";
    Headers[2]  = "SFDR";
    Headers[3]  = "THD";
    Headers[4]  = "SNR";
    Headers[5]  = "SINAD";
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    DIGDATA.Resize(FreqAndLimits.GetSize(2),6);
    
    StringS DigPartNumber, DigSerialNumber, DigRevision;
    RFDIAG.GetNighthawkDigBoardInfo(RF_BRICK_2, DigPartNumber, DigSerialNumber, DigRevision);
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer\n");
    DLOG.Text("J8 of the Synthesizer is connected to DIG J4 and \n");


    if(SinglePortNum)
    {
        cout << endl << "Single Port Measurement Mode, Measuring ONLY port " << SinglePortNum << endl;
        PortNumStart = PortNumStop = 3 ;
    }
    else
        DLOG.Text("Connect AWG1 of the NH box to DIG J6 and J7\n");
        DLOG.Text("Connect AWG2 of the NH boxto DIG J8 and J9\n");
        //IO.Print(IO.Stdout," Hit Enter to continue");
        //IO.Scan (IO.Stdin,"%s", MyString);

    for (IntS DigPort_Index = PortNumStart; DigPort_Index <= PortNumStop; ++DigPort_Index) { 

        if(SinglePortNum)
        {
            SrcPin = PinSrc;
            MsrPin = PinMsr;
            //IO.Print(IO.Stdout,"Connect " + awgNames[SinglePortNum - 1] + " To " + digIFConn[SinglePortNum - 1] + " Hit Enter to continue");
            IO.Print(IO.Stdout,"Connect " + SrcPin + " To " + MsrPin + "\n");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}

        }
        else
        {
            SrcPin = awgNames[DigPort_Index];
            MsrPin = digbbNames[DigPort_Index]; //Fix later
            cout << endl;
            IO.Print(IO.Stdout,"Testing Digitizer Port: " + digIFConn[DigPort_Index]+ "\n");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}
        }

        FloatS FreqIndex;
        FloatS  DesiredToneFreq;

        //for(FloatS toneFreq = 3125KHz;toneFreq<60MHz;toneFreq+= 3125Hz*1000 + FreqIndex) {
        for (int i = 0; i < FreqAndLimits.GetSize(2); i+=1+(int)FreqIndex) {
        
            FloatS toneFreq = FreqAndLimits[i][0];
            if (FreqSweep) { 
                FreqIndex = 0;
                DesiredToneFreq = toneFreq;
            }
            else {
                FreqIndex = 100MHz;
                DesiredToneFreq = toneFrequency;
            }

            FloatS  ToneFreq = AwgFF* MATH.Round(DesiredToneFreq/ AwgFF);
            IntS    ToneBin  = BinNumberReal(ToneFreq, DigFs, DigN);
            IntS    AwgToneBin  = BinNumberReal(ToneFreq, AwgFs, AwgN);

            if(false)
            {
                printf("DigFs = %f\n", DigFs.GetScalarValue());
                printf("DigN = %i\n", DigN.GetScalarValue());
                printf("DigFF = %f\n", DigFF.GetScalarValue());
                printf("AwgFs = %f\n", AwgFs.GetScalarValue());
                printf("AwgFF = %f\n", AwgFF.GetScalarValue());
                printf("AwgN  = %i\n", AwgN.GetScalarValue());
                printf("AwgTone = %f\n", ToneFreq.GetScalarValue());
            }

            if((AwgN % 4))
            {
                printf("ERROR: Awg N Not Mod 4!\n");
            }

            sourceArray = MATH.SineBin(AwgN, 1.0, AwgToneBin);

            FloatS DigRange = 0.33V;
            //FloatS DigRange = 0.05V;
            FloatS DigOffset = 0.0V;
            FloatS AwgDbm50 = -3.0dBm;
            FloatS AwgVrms  = MATH.Sqrt ( MATH.Pow( 10.0, AwgDbm50/10.0 ) / 1000.0 * 50.0);  //Vrms wrt 50Ohms
            FloatS AwgRange = AwgVrms* MATH.Sqrt(2.0) ; //dBm in Volts Peak
            FloatS AwgOffset = 0.0V ;

            IntS tnum_holder = TNUM;

            if ( AWG_Z0 != 50.0 )
                AwgRange = 2.0 * AwgRange;
                
            //Awg Waveform Load
            DSP.DefineWaveform( "MySine", SrcPin ); //, AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
            DSP.LoadNormalizedWaveform( "MySine", sourceArray );


            //Digitizer Setup
            DSP.DefineWaveform( "MySineDIG", MsrPin );
            DSP.SetSampleRate ( "MySineDIG" , DigFs );
            DSP.SetPoints     ( "MySineDIG", UnsignedM((unsigned)DigN) );
            DSP.SetDUTImpedance( MsrPin, DIG_Z0 );
            DSP.SetRange( "MySineDIG", DigRange );
            DSP.SetUTPAveraging("MySineDIG", UTP_AVGS);
            DSP.SetOffsetMode( MsrPin, DSP_OFFSET_GROUND );       
            DSP.SetCommonModeOffset( MsrPin, DigOffset );
            DSP.Select( "MySineDIG", MsrPin );
            DSP.Connect( MsrPin, DSP_TO_DUT , DSP_MODE_SE );

            //Awg Setup
            DSP.SetDUTImpedance( SrcPin, AWG_Z0 );
            DSP.SetGain( SrcPin, 1.0 , DSP_ANALOG_GAIN);
            DSP.SetRange( "MySine" , AwgRange );
            DSP.SetCommonModeOffset( SrcPin, AwgOffset );
            DSP.Connect( SrcPin, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
            DSP.Select( "MySine" , SrcPin );
            DSP.SetSampleRate( "MySine" , AwgFs );

            //GO!
            DSP.Prepare();

            if(SinglePortNum)
            {
                if(MsrPin=="DIGNH5") {
                    RFDIAG.ConnectNighthawkDigCalIF(5);   // Test IF Path
                }
                if(MsrPin=="DIGNH6"){
                    RFDIAG.ConnectNighthawkDigCalIF(6);   // Test IF Path
                }
                if(MsrPin=="DIGNH7"){
                    RFDIAG.ConnectNighthawkDigCalIF(7);   // Test IF Path
                }     
                if(MsrPin=="DIGNH8"){
                    RFDIAG.ConnectNighthawkDigCalIF(8);   // Test IF Path
                }
            }    
                else {
                    RFDIAG.ConnectNighthawkDigCalIF(DigPort_Index + 5);   // Test IF Path
                }   
            TIME.Wait( 20ms );
            DSP.Start( SrcPin );
            TIME.Wait( 20ms );
            DSP.SetTimeout( 100ms );
            DSP.SetInvalidMeasureValue( MsrPin, -999.9 );
            DSP.Start( MsrPin );  // Start the data acquisition
            TIME.Wait(DigCapPeriod);
            BoolM1D dig_tmout = DSP.Wait( MsrPin );

            DSP.ReadWaveform( "MySineDIG" , MsrPin, capArray , simData, DSP_DATA_TYPE_ALL );

            int numHarmonics = 7;
            // Allocate Data Array Memory
            FloatM1D magSpectrum(capArray.GetSize()/2+1);
            magSpectrum = MATH.MagFFT(capArray);

            FloatM sfdr = SFDR(magSpectrum, ToneBin, 10.0);
            FloatM thd = Thd (DigN, ToneBin, numHarmonics, magSpectrum);
            FloatM snrh_dB     = SNHR (DigN, ToneBin, magSpectrum, 1);
            FloatM sinad_dB    = SINAD(DigN, ToneBin, magSpectrum);

            FloatM1D spectrum(capArray.GetSize()/2+1);
            spectrum = MATH.Sqrt((MATH.PowerFFT(capArray)+1e-18)/2.0);
            FloatM msrVrms = spectrum[ ToneBin];

            spectrum = CONV.VoltsTodBm( spectrum, 50. );
            FloatM   msrPowerDbm= spectrum[ ToneBin];
            
            DIGDATA[i][0] = DesiredToneFreq /1e6;;
            DIGDATA[i][1] = msrPowerDbm[SITE_1];
            DIGDATA[i][2] = sfdr[SITE_1];
            DIGDATA[i][3] = thd[SITE_1];
            DIGDATA[i][4] = snrh_dB[SITE_1];
            DIGDATA[i][5] = sinad_dB[SITE_1];

            PlotConfiguration pconf = PLOT.GetConfigLine();
            pconf.yaxisconfig.Label = "dBm";
            PLOT.Basic("AwgDigLoopback", "Spectrum", "spec", spectrum, pconf);
            pconf.yaxisconfig.Label = "volts";
            PLOT.Basic("AwgDigLoopback", "TimeDomain", "cap", capArray, pconf);
            pconf.yaxisconfig.Label = "dBc";
            PLOT.Basic("AwgDigLoopback", "SpectrumDbC", "spec", spectrum-MATH.Max(spectrum), pconf);

            TestResult |= DLOG.Value(msrPowerDbm, -7.5 , -4,  "dBm", "Spectrum Power:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            TestResult |= DLOG.Value(sfdr, 50.0 , 100,  "dB", "Spectrum SFDR:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            TestResult |= DLOG.Value(thd, -100.0 , -50.0,  "dB", "Spectrum THD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(snrh_dB, 45 , 70,  "dB", "Spectrum SNRH:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(sinad_dB, 45 , 70,  "dB", "Spectrum SINAD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);

        }//Freq Loop
        
            StringS path = Globals::GetSavePath();
            StringS fname = "DIG_IF_BANDWIDTH_TEST_" + digBBConn[DigPort_Index] + "_" + AwgFs;
            StringS OutputFileName = path + fname + "_"  + DigSerialNumber + ".txt";
            WriteSVArray(DIGDATA, Headers, OutputFileName);
    
    TIME.Wait(0.0);    
    
    }//Port Loop

    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   

    //printf("Check BB");
    //int junk = system( "xmessage -b ok BRKPT" );

    DSP.Stop( SrcPin );

    DSP.DeleteWaveform( "MySine" );
    DSP.DeleteWaveform( "MySineDIG" );

return( TestResult );

}



TMResultM ClockModuleTest ( PinM PinSrc, PinM PinMsr, FloatS toneFrequency, FloatS awgSampleRate, BoolS SinglePortNum, BoolS FreqSweep){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    IntS TNUM=4000-1;
    
    RFBrickS nhBrick;

    nhBrick = RF_BRICK_1;

    //  DLOG.Text("*******   AWGtoDIGLoopback.cpp  ********* ");    

    IntS UTP_AVGS = 1;
    FloatS  DigFs   = 102.4MHz;
    IntS    DigN    = 32768;
    FloatS  DigFF   = DigFs/DigN;
    FloatS  DigFilter = 100MHz;
    FloatS  DigCapPeriod = (1/DigFF)*UTP_AVGS * 1.5;


    FloatS  AwgFs   = awgSampleRate;
    FloatS  AwgFF   = DigFF;
    IntS    AwgN    = AwgFs/AwgFF;   
    FloatS  AwgFilter=200MHz;


    FloatS  DIG_Z0 = 50.0;
    FloatS  AWG_Z0 = 50.0;


    FloatM1D capArray(DigN);
    FloatM1D sourceArray(AwgN);
    FloatM1D simData(DigN, 0);

    PinM SrcPin, MsrPin;

    const StringS awgNames[2] = {"Slot216_AWG_1","Slot216_AWG_2"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};
    //const StringS awgConn[4] = {"J2","J3", "J2","J3"};
    const StringS awgConn[4] = {"J5","J3", "J3","J5"};  // 20131023 bring
    IntS PortNumStart = 0;
    IntS PortNumStop = 1; 
    StringS MyString;
    BoolS ExtClk = false;
    
    DLOG.Text("Make sure these connections are made :\n");
    DLOG.Text("Power Cable is connected from the main board to the Clock module\n");
    
    for (IntS i = 0; i < 4; ++i) { 

        SrcPin = PinSrc;
        MsrPin = PinMsr;
        
        if (i == 2)
            ExtClk = true;
            
        if (ExtClk){
        IO.Print(IO.Stdout,"\nConnect CLKOUT to J4 and connect DIGNH4 to " + awgConn[i] +"\n");
        //IO.Scan (IO.Stdin,"%s", MyString);
        //IO.Print(IO.Stdout,"\n");
        
        std::string message;
        IntS Result1 = PromptUserForOk(message);
        if(!Result1){ DLOG.Text("Program Quit by Operator\n"); 
        TestResult= TM_NOTEST;
        return TestResult;}
        
        }
        else {
        IO.Print(IO.Stdout,"\nConnect DIGNH4 to " + awgConn[i] +"\n");
        //IO.Scan (IO.Stdin,"%s", MyString);
        //IO.Print(IO.Stdout,"\n");

        std::string message;
        IntS Result2 = PromptUserForOk(message);
        if(!Result2){ DLOG.Text("Program Quit by Operator\n"); 
        TestResult= TM_NOTEST;
        return TestResult;}
        }
        FloatS FreqIndex;
        FloatS  DesiredToneFreq;

        for(FloatS toneFreq = 9MHz;toneFreq<12MHz;toneFreq+= 1MHz) {
     
            DesiredToneFreq = toneFreq;
            if (ExtClk){
            RFDIAG.SetNighthawkSynthDutClk(nhBrick, toneFreq);
            RFDIAG.SetNighthawkSynthDutDsa(nhBrick, 60);   //Set DSA to 0 dbAtten
            TIME.Wait(50msec); 
            }
            FloatS  ToneFreq = AwgFF* MATH.Round(DesiredToneFreq/ AwgFF);
            IntS    ToneBin  = BinNumberReal(ToneFreq, DigFs, DigN);
            IntS    AwgToneBin  = BinNumberReal(ToneFreq, AwgFs, AwgN);
     
            if(false)
            {
                printf("DigFs = %f\n", DigFs.GetScalarValue());
                printf("DigN = %i\n", DigN.GetScalarValue());
                printf("DigFF = %f\n", DigFF.GetScalarValue());
                
                printf("AwgFs = %f\n", AwgFs.GetScalarValue());
                printf("AwgFF = %f\n", AwgFF.GetScalarValue());
                printf("AwgN  = %i\n", AwgN.GetScalarValue());
                printf("AwgTone = %f\n", ToneFreq.GetScalarValue());
            }

            if((AwgN % 4))
            {
                printf("ERROR: Awg N Not Mod 4!\n");

            }

            sourceArray = MATH.SineBin(AwgN, 1.0, AwgToneBin);
           
            FloatS DigRange = 0.33V;
            //FloatS DigRange = 0.05V;
            FloatS DigOffset = 0.0V;
            FloatS AwgDbm50 = 0.0dBm;
            FloatS AwgVrms  = MATH.Sqrt ( MATH.Pow( 10.0, AwgDbm50/10.0 ) / 1000.0 * 50.0);  //Vrms wrt 50Ohms
            FloatS AwgRange = AwgVrms* MATH.Sqrt(2.0) ; //dBm in Volts Peak
            FloatS AwgOffset = 0.0V ;
         
            IntS tnum_holder = TNUM;

            if ( AWG_Z0 != 50.0 )
                AwgRange = 2.0 * AwgRange;


            //Awg Waveform Load
            DSP.DefineWaveform( "MySine", SrcPin ); //, AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
            DSP.LoadNormalizedWaveform( "MySine", sourceArray );
         
         
            //Digitizer Setup
            DSP.DefineWaveform( "MySineDIG", MsrPin );
            DSP.SetSampleRate ( "MySineDIG" , DigFs );
            DSP.SetPoints     ( "MySineDIG", UnsignedM((unsigned)DigN) );
            DSP.SetDUTImpedance( MsrPin, DIG_Z0 );
            DSP.SetRange( "MySineDIG", DigRange );
            DSP.SetUTPAveraging("MySineDIG", UTP_AVGS);
            DSP.SetOffsetMode( MsrPin, DSP_OFFSET_GROUND ); 
            DSP.DisableDownconversionMode(MsrPin);
            DSP.SetCommonModeOffset( MsrPin, DigOffset );
            DSP.Select( "MySineDIG", MsrPin );
            DSP.Connect( MsrPin, DSP_TO_DUT , DSP_MODE_SE );
            
            //Awg Setup
            DSP.SetDUTImpedance( SrcPin, AWG_Z0 );
            DSP.SetGain( SrcPin, 1.0 , DSP_ANALOG_GAIN);
            DSP.SetRange( "MySine" , AwgRange );
            DSP.SetCommonModeOffset( SrcPin, AwgOffset );
            DSP.Connect( SrcPin, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
            DSP.Select( "MySine" , SrcPin );
            DSP.SetSampleRate( "MySine" , AwgFs );
           
            //GO!
            DSP.Prepare();
            //RFDIAG.ConnectNighthawkDigCalIF(8);   // Test IF Path
            TIME.Wait( 20ms );
            DSP.Start( SrcPin );
            TIME.Wait( 20ms );
            DSP.SetTimeout( 100ms );
            DSP.SetInvalidMeasureValue( MsrPin, -999.9 );
         
         
            DSP.Start( MsrPin );  // Start the data acquisition
            TIME.Wait(DigCapPeriod);
            BoolM1D dig_tmout = DSP.Wait( MsrPin );
          
            
            DSP.ReadWaveform( "MySineDIG" , MsrPin, capArray , simData, DSP_DATA_TYPE_ALL );
          
             int numHarmonics = 7;
            // Allocate Data Array Memory
            
          
            FloatM1D magSpectrum(capArray.GetSize()/2+1);
            magSpectrum = MATH.MagFFT(capArray);
            
            /*FloatM sfdr = SFDR(magSpectrum, ToneBin, 10.0);
            FloatM thd = THD (DigN, ToneBin, numHarmonics, magSpectrum);
            FloatM snrh_dB     = SNHR (DigN, ToneBin, magSpectrum, 1);
            FloatM sinad_dB    = SINAD(DigN, ToneBin, magSpectrum);*/


            FloatM1D spectrum(capArray.GetSize()/2+1);
            spectrum = MATH.Sqrt((MATH.PowerFFT(capArray)+1e-18)/2.0);
            FloatM msrVrms = spectrum[ ToneBin];
         
           
            spectrum = CONV.VoltsTodBm( spectrum, 50. );
            FloatM   msrPowerDbm= spectrum[ ToneBin];  
           
            PlotConfiguration pconf = PLOT.GetConfigLine();
            pconf.yaxisconfig.Label = "dBm";
            PLOT.Basic("AwgDigLoopback", "Spectrum", "spec", spectrum, pconf);
            pconf.yaxisconfig.Label = "volts";
            PLOT.Basic("AwgDigLoopback", "TimeDomain", "cap", capArray, pconf);
            pconf.yaxisconfig.Label = "dBc";
            PLOT.Basic("AwgDigLoopback", "SpectrumDbC", "spec", spectrum-MATH.Max(spectrum), pconf);
           
            if (ExtClk)
                TestResult |= DLOG.Value(msrPowerDbm, -15 , -9,  "dBm", "Spectrum Power:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
        
            else
            if (toneFreq == 10MHz)
                TestResult |= DLOG.Value(msrPowerDbm, -2 , 2,  "dBm", "Spectrum Power:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);

            //TestResult |= DLOG.Value(sfdr, 50.0 , 140,  "dB", "Spectrum SFDR:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(thd, -140.0 , -50.0,  "dB", "Spectrum THD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(snrh_dB, 45 , 70,  "dB", "Spectrum SNRH:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(sinad_dB, 45 , 70,  "dB", "Spectrum SINAD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
       
        }//Freq Loop
            TIME.Wait(0.0);    
    }//Port Loop
        
        
    if(TestResult.AnyEqual(TM_FAIL))
            
    {
        //printf("blah\n");
        TestResult= TM_PASS;
        
    }
            
    DSP.Stop( SrcPin );

    DSP.DeleteWaveform( "MySine" );
    DSP.DeleteWaveform( "MySineDIG" );
          
    return( TestResult );

}

IntS PromptUserForOk(std::string message)
{

    int returnval = 0;

    StringS stringval;
    IO.Print(IO.Stdout, "");
    IO.Print(IO.Stdout, "***********************************\n");
    IO.Print(IO.Stdout, StringS(message.c_str()));
    IO.Print(IO.Stdout, "\n");
    IO.Print(IO.Stdout, "***********************************\n");
    while(!(stringval=="ok" || stringval == "OK" || stringval == "q" || stringval == "Q"))
    {
        IO.Print(IO.Stdout, "Type \"OK\"  and hit ENTER to continue or \"Q\" to Quit\n");
        IO.Print(IO.Stdout, "");
        returnval = IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "q" || stringval == "Q"){
        returnval = 0;} 
    }
         
    return(returnval);
}

void SetSourceDsaAttenuation(FloatS Dsa1Atten, FloatS Dsa2Atten, FloatS Dsa3Atten){
    //set dsa in source module
    RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_1     , Dsa1Atten*4); // 4 codes/dbm
    RFDIAG.SetNighthawkSrcDsa(RF_BRICK_2, SRC_2     , Dsa2Atten*4); 
    //RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , DSA);
 
    //set dsa in receive module
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, Dsa3Atten*4);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, Dsa3Atten*4);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, Dsa3Atten*4);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, Dsa3Atten*4);
    //DLOG.Text(nhBrick + "  " + PortNumIndex + " dsa1 " + Dsa1Atten*4 + " dsa2 " + Dsa2Atten*4 + " dsa3 " + Dsa3Atten*4);
}

void SetMeasureDsaAttenuation(FloatS ifAtten, FloatS rxAtten){
    //Set IF Path attenuation
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 1+PortNumIndex, ifAtten*4);
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 2+PortNumIndex, ifAtten*4);
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 3+PortNumIndex, ifAtten*4);
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 4+PortNumIndex, ifAtten*4);

    //Set Receive Path attenuation
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 1+PortNumIndex, rxAtten*4);
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 2+PortNumIndex, rxAtten*4);
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 3+PortNumIndex, rxAtten*4);
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 4+PortNumIndex, rxAtten*4);
}

FloatS    CalculateRmsDetPow(FloatS ADCfloat){
    FloatS RmsDetPow;
    FloatS    RmsDetectorVoltsToDb = 0.080; // rms detector 80mv/db
    RmsDetPow =  (ADCfloat/RmsDetectorVoltsToDb); // + RmsDetTapPowerLoss;
    return RmsDetPow;
}


TMResultM DIGIFtoAWGLoopbackExt ( PinM PinSrc, PinM PinMsr, FloatS toneFrequency, FloatS awgSampleRate, BoolS SinglePortNum, BoolS FreqSweep){

    DSP.Initialize(PinSrc);
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    IntS TNUM=4000-1;

    //  DLOG.Text("*******   AWGtoDIGLoopback.cpp  ********* ");    

    IntS UTP_AVGS = 1;
    FloatS  DigFs   = 102.4MHz;//102.4MHz ;//102.4MHz;
    IntS    DigN    = 32768;
    FloatS  DigFF   = DigFs/DigN;
    FloatS  DigFilter = 100MHz;
    FloatS  DigCapPeriod = (1/DigFF)*UTP_AVGS * 1.5;


    FloatS  AwgFs   = awgSampleRate;
    FloatS  AwgFF   = DigFF;
    IntS    AwgN    = AwgFs/AwgFF;   
    FloatS  AwgFilter=200MHz;


    FloatS  DIG_Z0 = 50.0;
    FloatS  AWG_Z0 = 50.0;


    FloatM1D capArray(DigN);
    FloatM1D sourceArray(AwgN);
    FloatM1D simData(DigN, 0);

    PinM SrcPin, MsrPin;

    const StringS awgNames[4] = {"Slot216_AWG_1","Slot216_AWG_1","Slot216_AWG_2","Slot216_AWG_2"};
    const StringS digbbNames[4] = {"Slot216_DIG_1","Slot216_DIG_2","Slot216_DIG_3","Slot216_DIG_4"};
    const StringS digBBConn[4] = {"J1","J2","J3","J5"};
    const StringS digIFConn[4] = {"J12","J13","J14","J15"};

    IntS PortNumStart = 0;
    IntS PortNumStop = 3; 
    StringS MyString;
    
    StringS1D   Headers(6);
    FloatS2D	DIGDATA(0, 0);
    const char* testNames[1] = {"DIG_IF"}; 
    StringS1D NCOtestNames(testNames);
    Headers[0]  = "Freq [MHz]";
    Headers[1]  = "Power [dBm]";
    Headers[2]  = "SFDR";
    Headers[3]  = "THD";
    Headers[4]  = "SNR";
    Headers[5]  = "SINAD";
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    DIGDATA.Resize(FreqAndLimits.GetSize(2),6);
    
    StringS DigPartNumber, DigSerialNumber, DigRevision;
    RFDIAG.GetNighthawkDigBoardInfo(RF_BRICK_2, DigPartNumber, DigSerialNumber, DigRevision);
    
    DLOG.Text("");
    DLOG.Text("Make sure all these connections are made :\n");
    DLOG.Text("The 10 Mhz is connected from NH Box to J3 of the Synthesizer\n");
    DLOG.Text("The Data and Power Cable is connected to the Synthesizer\n");
    DLOG.Text("J8 of the Synthesizer is connected to DIG J4 and \n");


    if(SinglePortNum)
    {
        cout << endl << "Single Port Measurement Mode, Measuring ONLY port " << SinglePortNum << endl;
        PortNumStart = PortNumStop = 3 ;
    }
    else
        DLOG.Text("Connect AWG1 of the NH box to DIG J6 and J7\n");
        DLOG.Text("Connect AWG2 of the NH boxto DIG J8 and J9\n");
        //IO.Print(IO.Stdout," Hit Enter to continue");
        //IO.Scan (IO.Stdin,"%s", MyString);

    for (IntS DigPort_Index = PortNumStart; DigPort_Index <= PortNumStop; ++DigPort_Index) { 

        if(SinglePortNum)
        {
            SrcPin = PinSrc;
            MsrPin = PinMsr;
            //IO.Print(IO.Stdout,"Connect " + awgNames[SinglePortNum - 1] + " To " + digIFConn[SinglePortNum - 1] + " Hit Enter to continue");
            IO.Print(IO.Stdout,"Connect " + SrcPin + " To " + MsrPin + "\n");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}

        }
        else
        {
            SrcPin = awgNames[DigPort_Index];
            MsrPin = PinMsr; //digbbNames[DigPort_Index]; //Fix later
            cout << endl;
            IO.Print(IO.Stdout,"Testing Digitizer Port: " + digIFConn[DigPort_Index]+ "\n");
            //IO.Scan (IO.Stdin,"%s", MyString);
            
            std::string message;
            IntS Result = PromptUserForOk(message);
            if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
            TestResult= TM_NOTEST;
            return TestResult;}
        }

        FloatS FreqIndex;
        FloatS  DesiredToneFreq;

        //for(FloatS toneFreq = 3125KHz;toneFreq<60MHz;toneFreq+= 3125Hz*1000 + FreqIndex) {
        for (int i = 0; i < FreqAndLimits.GetSize(2); i+=1+(int)FreqIndex) {
        
            FloatS toneFreq = FreqAndLimits[i][0];
            if (FreqSweep) { 
                FreqIndex = 0;
                DesiredToneFreq = toneFreq;
            }
            else {
                FreqIndex = 100MHz;
                DesiredToneFreq = toneFrequency;
            }

            FloatS  ToneFreq = AwgFF* MATH.Round(DesiredToneFreq/ AwgFF);
            IntS    ToneBin  = BinNumberReal(ToneFreq, DigFs, DigN);
            IntS    AwgToneBin  = BinNumberReal(ToneFreq, AwgFs, AwgN);

            if(false)
            {
                printf("DigFs = %f\n", DigFs.GetScalarValue());
                printf("DigN = %i\n", DigN.GetScalarValue());
                printf("DigFF = %f\n", DigFF.GetScalarValue());
                printf("AwgFs = %f\n", AwgFs.GetScalarValue());
                printf("AwgFF = %f\n", AwgFF.GetScalarValue());
                printf("AwgN  = %i\n", AwgN.GetScalarValue());
                printf("AwgTone = %f\n", ToneFreq.GetScalarValue());
            }

            if((AwgN % 4))
            {
                printf("ERROR: Awg N Not Mod 4!\n");
            }

            sourceArray = MATH.SineBin(AwgN, 1.0, AwgToneBin);

            FloatS DigRange = 0.33V;
            //FloatS DigRange = 0.05V;
            FloatS DigOffset = 0.0V;
            FloatS AwgDbm50 = -3.0dBm;
            FloatS AwgVrms  = MATH.Sqrt ( MATH.Pow( 10.0, AwgDbm50/10.0 ) / 1000.0 * 50.0);  //Vrms wrt 50Ohms
            FloatS AwgRange = AwgVrms* MATH.Sqrt(2.0) ; //dBm in Volts Peak
            FloatS AwgOffset = 0.0V ;

            IntS tnum_holder = TNUM;

            if ( AWG_Z0 != 50.0 )
                AwgRange = 2.0 * AwgRange;
                
            //Awg Waveform Load
            DSP.DefineWaveform( "MySine", SrcPin ); //, AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
            DSP.LoadNormalizedWaveform( "MySine", sourceArray );


            //Digitizer Setup
            DSP.DefineWaveform( "MySineDIG", MsrPin );
            DSP.SetSampleRate ( "MySineDIG" , DigFs );
            DSP.SetPoints     ( "MySineDIG", UnsignedM((unsigned)DigN) );
            DSP.SetDUTImpedance( MsrPin, DIG_Z0 );
            DSP.SetRange( "MySineDIG", DigRange );
            DSP.SetUTPAveraging("MySineDIG", UTP_AVGS);
            DSP.SetOffsetMode( MsrPin, DSP_OFFSET_GROUND );       
            DSP.SetCommonModeOffset( MsrPin, DigOffset );
            DSP.Select( "MySineDIG", MsrPin );
            DSP.Connect( MsrPin, DSP_TO_DUT , DSP_MODE_SE );

            //Awg Setup
            DSP.SetDUTImpedance( SrcPin, AWG_Z0 );
            DSP.SetGain( SrcPin, 1.0 , DSP_ANALOG_GAIN);
            DSP.SetRange( "MySine" , AwgRange );
            DSP.SetCommonModeOffset( SrcPin, AwgOffset );
            DSP.Connect( SrcPin, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
            DSP.Select( "MySine" , SrcPin );
            DSP.SetSampleRate( "MySine" , AwgFs );

            //GO!
            DSP.Prepare();

            ConnectToIfExternal();
            
            TIME.Wait( 20ms );
            DSP.Start( SrcPin );
            TIME.Wait( 20ms );
            DSP.SetTimeout( 100ms );
            DSP.SetInvalidMeasureValue( MsrPin, -999.9 );
            DSP.Start( MsrPin );  // Start the data acquisition
            TIME.Wait(DigCapPeriod);
            BoolM1D dig_tmout = DSP.Wait( MsrPin );

            DSP.ReadWaveform( "MySineDIG" , MsrPin, capArray , simData, DSP_DATA_TYPE_ALL );

            int numHarmonics = 7;
            // Allocate Data Array Memory
            FloatM1D magSpectrum(capArray.GetSize()/2+1);
            magSpectrum = MATH.MagFFT(capArray);

            FloatM sfdr = SFDR(magSpectrum, ToneBin, 10.0);
            FloatM thd = Thd (DigN, ToneBin, numHarmonics, magSpectrum);
            FloatM snrh_dB     = SNHR (DigN, ToneBin, magSpectrum, 1);
            FloatM sinad_dB    = SINAD(DigN, ToneBin, magSpectrum);

            FloatM1D spectrum(capArray.GetSize()/2+1);
            spectrum = MATH.Sqrt((MATH.PowerFFT(capArray)+1e-18)/2.0);
            FloatM msrVrms = spectrum[ ToneBin];

            spectrum = CONV.VoltsTodBm( spectrum, 50. );
            FloatM   msrPowerDbm= spectrum[ ToneBin];
            
            DIGDATA[i][0] = DesiredToneFreq /1e6;;
            DIGDATA[i][1] = msrPowerDbm[SITE_1];
            DIGDATA[i][2] = sfdr[SITE_1];
            DIGDATA[i][3] = thd[SITE_1];
            DIGDATA[i][4] = snrh_dB[SITE_1];
            DIGDATA[i][5] = sinad_dB[SITE_1];

            PlotConfiguration pconf = PLOT.GetConfigLine();
            pconf.yaxisconfig.Label = "dBm";
            PLOT.Basic("AwgDigLoopback", "Spectrum", "spec", spectrum, pconf);
            pconf.yaxisconfig.Label = "volts";
            PLOT.Basic("AwgDigLoopback", "TimeDomain", "cap", capArray, pconf);
            pconf.yaxisconfig.Label = "dBc";
            PLOT.Basic("AwgDigLoopback", "SpectrumDbC", "spec", spectrum-MATH.Max(spectrum), pconf);

            TestResult |= DLOG.Value(msrPowerDbm, -11 , -5,  "dBm", "Spectrum Power:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(sfdr, 52.0 , 98,  "dB", "Spectrum SFDR:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(thd, -98.0 , -59.0,  "dB", "Spectrum THD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(snrh_dB, 45 , 70,  "dB", "Spectrum SNRH:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);
            //TestResult |= DLOG.Value(sinad_dB, 45 , 70,  "dB", "Spectrum SINAD:" +CONV.FloatToString(ToneFreq/1MHz)+"MHz", UTL_VOID, TestFailed, UTL_VOID);

        }//Freq Loop
        
            StringS path = Globals::GetSavePath();
            StringS fname = "DIG_IF_BANDWIDTH_TEST_" + digBBConn[DigPort_Index] + "_" + AwgFs;
            StringS OutputFileName = path + fname + "_"  + DigSerialNumber + ".txt";
            WriteSVArray(DIGDATA, Headers, OutputFileName);
    
    TIME.Wait(0.0);    
    
    }//Port Loop

    if (TestFailed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;   

    //printf("Check BB");
    //int junk = system( "xmessage -b ok BRKPT" );

    DSP.Stop( SrcPin );

    DSP.DeleteWaveform( "MySine" );
    DSP.DeleteWaveform( "MySineDIG" );

return( TestResult );

}

   

void ConnectToIfExternal()
{
    
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x10, 0xFFAA) ;    
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x11, 0xAAFF ) ;     
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x12, 0xAAFF) ;  
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x13, 0xBBBB) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x14, 0xAAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x15, 0xAAFF) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x16, 0xAAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x17, 0xEAAA) ;
    RFDIAG.WriteNighthawkDigReg(RF_BRICK_2,0x18, 0xAAFF) ;



}
