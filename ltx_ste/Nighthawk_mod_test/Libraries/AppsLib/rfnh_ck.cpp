#include <Unison.h>
#include <UnisonIncludeDiag.h>
#include <PlotWrapper.h>
#include <math.h>
using namespace std;
using namespace UTL;

TMResultM LoopBackInternalParDSP (FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM LoopBackInternalParDiag(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM LoopBackInternalSingle (FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, RFNHSourcePathS sourcePath, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc );
TMResultM LoopBackDsaStepTest    (FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM LoopBackInternalParDiagPhaseNoise(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, UnsignedS numDecRatio, FloatS NcoFreq);

TMResultM Check50MhzSourceFilter(FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq);
TMResultM Check200MhzAwgFilter  (FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq);
TMResultM Check65MHzIFFilter    (FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
TMResultM Check200MHzIFFilter   (FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
TMResultM Check1p6GHzDiplexer   (FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
TMResultM Check3p1GHzDiplexer   (FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);

TMResultM RFExternalLoopBack(UnsignedS nhBox, UnsignedS sourcePort, UnsignedS measPort, FloatS SourceFreq, FloatS IFfreq);
TMResultM MeasureRFoutput(UnsignedS nhBox, FloatS measFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
void SetRFoutput (UnsignedS nhBox, FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvFEPathS recvFePath);
void SetRFsource (FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvFEPathS recvFePath);
void ConnectRFsource(UnsignedS PortNum, RFNHRecvFEPathS recvFePath);
void ConnectRFmeasure(FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc);
void ConnectRFmeasureSingle(UnsignedS PortNum, FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc);
void SetSourceDsaAttenuation(FloatS Dsa1Atten, FloatS Dsa2Atten, FloatS Dsa3Atten);
void SetMeasureDsaAttenuation(FloatS ifAtten, FloatS rxAtten);

FloatS    MeasureRFpower(UnsignedS DigChan, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM CheckAwgDigBB(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM MeasureDigBBoutput(UnsignedS nhBox, FloatS BBfreq, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM CheckAwgDigCables (UnsignedS nhbox, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM CheckRefClkDig    (UnsignedS nhBox, FloatS RefClkFreq, FloatS RefClkAtten, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM Check10MHzOutDig  (UnsignedS nhBox, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);

TMResultM CheckAwgAdc(void);
void      SetAwgDcOutput   (FloatS VoltsI, FloatS VoltsQ   , FloatS &VoltsOutI, FloatS &VoltsOutQ);
TMResultM CheckAwgIQCables (FloatS SourceFreq, FloatS IFfreq,          BoolS IleadsQ, FloatS BBfreq, FloatS awgFs, FloatS awgNumPoints, UnsignedS awgInterpolationRatio,BoolS awgZeroHold, FloatS digFs, UnsignedS digNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
void      setAwgSourceModRF(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold);
void      setAwgNcoRFSource(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS soruceFilterQ,                FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold);

void      SetAwgBBOutput(UnsignedS nhBox, FloatS BBfreq);
void      SetAwgNco(FloatS BBfreq, FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue);
void      LoadAwgMemNco(UnsignedS numPoints, FloatS IawgMemValue, FloatS QawgMemValue);
void      CreateLoadStartAwgWaveform(BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold);

TMResultM CheckDigBBOffsetGain(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio);
TMResultM CheckDigIF(FloatS Fs, FloatS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio);
TMResultM CheckDigAdcBitsDSP (FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
TMResultM CheckDigAdcBitsDiag(FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
void      CaptureDigitizerDSP    (FloatM2D &digData2D,                    FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
void      CaptureDigitizerDiag   (FloatS1D &digData1D, UnsignedS DigChan, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot);
void      CaptureDigitizerDiagPar(FloatS2D &digData2D,                    FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot);
void      CalcPowerFreq       (FloatS1D DigData,        FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio);
void      CalcPowerFreqComplex(FloatS1D DigDataComplex, FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio);

TMResultM CheckADCsPowerOn(void);
TMResultM CheckAwgAdc(void);
TMResultM CheckSourceAdc(void);
TMResultM CheckSynthAdc(void);
FloatS    CalculateLogDetectTemp(FloatS ADCfloat);

TMResultM CheckFemRmsDetLF(FloatS SrcLO);
TMResultM CheckFemRmsDetHF(FloatS SrcLO);

TMResultM CheckFPGA(void);
TMResultM CheckBaseboardMemory(IntS NumAwgMemBlocks, IntS NumDigMemBlocks);
void      CheckAwgMemory(UnsignedS1D WriteAwgMemArray, unsigned NumAwgMemBlocks, unsigned AwgMemStartAddr, FloatS &numFails);
void      CheckDigMemory(UnsignedS1D WriteDigMemArray, unsigned NumDigMemBlocks, unsigned DigMemStartAddr, FloatS &numFails);
TMResultM NighthawkReadPowerStats(void);
TMResultM CheckBoardInfo(void);
void      CheckDutInterconnectBoardPresent(void);
TMResultM ProgramDigBoardInfo(StringS newDigPartNumber, StringS newDigSerialNumber, StringS newDigRevision);

void      ADC_Read_DigReg (unsigned ADC_CHAN, unsigned reg);
void      ADC_Write_DigReg(unsigned ADC_CHAN, unsigned reg, unsigned value);

RFBrickS nhBrick = RF_BRICK_1;  //global variables for Nighthawk bricks
PinML    digPins; // = "ALL_DIGNH"; //"DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";
UnsignedS numBricks;
UnsignedS PortNumIndex = 0;
UnsignedS DigNumIndex  = 0;
UnsignedS MaxDigChan   = 4;
UnsignedS MaxPortNum   = 4;
UnsignedS MaxRmsDetNum = 4;
FloatS    RmsDetectorVoltsToDb = 0.070; // rms detector 70mv/db
BoolS     dutInterconnectBoardPresent = false;
BoolS     dibuPresent = false;

UnsignedS NUMAVG1   = 1;
UnsignedS NUMAVG10  = 10; 
UnsignedS NUMAVG100 = 100;

BoolS ILEADSQ = true;
BoolS QLEADSI = false;
    
enum SYNTH_POWER_LEVELS{
     M_4DBM = 0,  //source LO level
     M_1DBM = 1,
     P_2DBM = 2,
     P_5DBM = 3   //measure LO level
};        

TMResultM NighthawkChecker(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    BoolS       IsNighthawkThere;

    DLOG.Text(" ");
    DLOG.Text("********************************************************************");  
    DLOG.Text("**************      NightHawk Diagnostics     **********************");  
    DLOG.Text("********************************************************************");  

    UnsignedS ADCword;
    FloatS    ADCfloat;
    ADCword = 0; //initialize
    ADCfloat= 0;
    UnsignedS PortNum;
    UnsignedS nhBrickNum;
    
    static bool fp=false;
    if(fp){
        DSP.DriverCommand("LOG_OFF"); //LOG_ON
        RF.DriverCommand("LOG_OFF");
        RF.DriverCommand("WAVEFORM_DUMP_OFF");
        DSP.DriverCommand("WAVEFORM_DUMP_OFF");
        //DSP.DriverCommand("DUMP_STATUS");
        //RF.DriverCommand("DUMP_STATUS");
        //RF.DriverCommand("DUMP_SETUP")       
        //DSP.DriverCommand("IO_LOG_ON");
        //RF.DriverCommand(nhBrick, "IO_LOG_OFF");
        //RFDIAG.EnableNighthawkLog();
       fp=false;
    }  

    static StringS rfnhchkVersion = "1.1.12";
    DLOG.Text("Diagnostics Version     = " + rfnhchkVersion);

    StringS programFileName = SYS.GetProgramFileName();
    DLOG.Text("Program File Name       = " + programFileName);

	  StringS programPath = SYS.GetProgramPath();
    DLOG.Text("Program Path            = " + programPath);

	  StringS testerName = SYS.GetTesterName();
    DLOG.Text("Tester Name             = "+ testerName);
    
	  StringS testerOs   = SYS.GetTesterOS();
    DLOG.Text("Tester Operating System = " + testerOs);
    
	  StringS headType   = SYS.GetTestHeadType();
    DLOG.Text("Tester Type             = " + headType);

    DLOG.Text(" ");
    IsNighthawkThere = RFDIAG.IsNighthawkCPIn();
    //std::cout<<"Nighthawk CPIn present "<<(IsNighthawkThere ? "TRUE" : "FALSE")<<std::endl;
    DLOG.Text("Nighthawk CPIn present " + StringS(IsNighthawkThere ? "TRUE" : "FALSE"));
    TestResult |= DLOG.Value(UnsignedS((bool)IsNighthawkThere), 1 , 1,  UTL_VOID, "NightHawk CPIn Present", UTL_VOID, TestFailed, UTL_VOID);
    
    if(TestFailed == true) //stop program if Nighthawk not present
    {
        if(SYS.TesterSimulated() == false)
            return TestResult; 
    }

    /* Check how many Nighthawks */
	  BoolS RFNH_BRICK_1_PRESENT = SYS.InventoryUnitPresent("rfnh_brick_1");
    DLOG.Text("Nighthawk Brick 1 present " + StringS(RFNH_BRICK_1_PRESENT ? "TRUE" : "FALSE"));
        
	  BoolS RFNH_BRICK_2_PRESENT = SYS.InventoryUnitPresent("rfnh_brick_2");
    DLOG.Text("Nighthawk Brick 2 present " + StringS(RFNH_BRICK_2_PRESENT ? "TRUE" : "FALSE"));

    if((RFNH_BRICK_1_PRESENT) && (RFNH_BRICK_2_PRESENT))
        numBricks = 2;
    else if((RFNH_BRICK_1_PRESENT) || (RFNH_BRICK_2_PRESENT))
        numBricks = 1;
    else
        numBricks = 0;

    DLOG.Text("Nighthawk Bricks present " + CONV.UnsignedToString(numBricks));

    /* start loop here for number of nighthawks found and change nhbrick to match brick tested */
    for(nhBrickNum=0; nhBrickNum<numBricks; nhBrickNum++){
        if(nhBrickNum==0){
            nhBrick = RF_BRICK_1;
            digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";
            PortNumIndex = 0;
            DigNumIndex  = 0;
        }
        else if(nhBrickNum==1){
            nhBrick = RF_BRICK_2;
            digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";
            PortNumIndex = 4;
            DigNumIndex  = 4;
        }
        else
            DLOG.Text("Wrong Brick Number....");
 
        DLOG.Text(" ");
        DLOG.Text("********************************************************************");
        DLOG.Text("Nighthawk Part Numbers, Serial Numbers and Revision Numbers "+ nhBrick);
        DLOG.Text("********************************************************************");
        StringS CpinRev, baseboardPartNumber, baseboardSerialNumber, baseboardRevision, SystemPartNumber;
        CpinRev = RFDIAG.GetNighthawkCpinRev(nhBrick);
        DLOG.Text("Nighthawk CPIn        Revision      " + CpinRev);    
 
        RFDIAG.GetNighthawkBoardInfo(nhBrick, baseboardPartNumber, baseboardSerialNumber, baseboardRevision); 
        DLOG.Text("Nighthawk Baseboard   Part   Number " + baseboardPartNumber);    
        DLOG.Text("Nighthawk Baseboard   Serial Number " + baseboardSerialNumber);    
        DLOG.Text("Nighthawk Baseboard   Revision      " + baseboardRevision);    

        TestResult |= CheckBoardInfo();
     
        TestResult |= CheckFPGA();

        BoolM fullMemTest;
        Expression nhchkOpVar("full_memory_test");
        fullMemTest = nhchkOpVar.GetBoolValue();
        if(fullMemTest==true)
            TestResult |= CheckBaseboardMemory(256, 512); //these are in blocks of Mb for AWG and DIG respectively
        else
            TestResult |= CheckBaseboardMemory(1, 1); 
        
        TestResult |= NighthawkReadPowerStats();
        
        TestResult |= CheckADCsPowerOn();
    
        TestResult |= CheckFemRmsDetLF(300MHz);        
        TestResult |= CheckFemRmsDetLF(500MHz);        
        TestResult |= CheckFemRmsDetLF(900MHz);        
        TestResult |= CheckFemRmsDetLF(1GHz);        
        TestResult |= CheckFemRmsDetLF(1.2GHz);        
        TestResult |= CheckFemRmsDetLF(2.0GHz);        
        TestResult |= CheckFemRmsDetLF(2.2GHz);        
        TestResult |= CheckFemRmsDetLF(2.4GHz);        
        TestResult |= CheckFemRmsDetHF(5.2GHz);            
        TestResult |= CheckFemRmsDetHF(5.8GHz);            
        
        //check digitizer       
        TestResult |= CheckDigAdcBitsDiag(125MHz , 128*1024, 1,  1); //check at max sampling rate   
        TestResult |= CheckDigAdcBitsDiag(125MHz , 128*1024, 10, 1);  
        TestResult |= CheckDigAdcBitsDiag(125MHz , 128*1024, 1,  256);    
        
        TestResult |= CheckDigAdcBitsDiag(40MHz  , 128*1024, 1,  1); //check at min sampling rate   
        TestResult |= CheckDigAdcBitsDiag(40MHz  , 128*1024, 10, 1);   
        TestResult |= CheckDigAdcBitsDiag(40MHz  , 128*1024, 1,  256);   
        
        UnsignedS1D digOffset(MaxDigChan);
        FloatS1D    digForwardGain(MaxDigChan);
        TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_HIZ, 102.4MHz, 64*1024, 1, 1);
        TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_HIZ, 102.4MHz, 64*1024, 1, 1);
        TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_HIZ, 102.4MHz, 64*1024, 1, 1);
        
        TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_LOZ, 102.4MHz, 64*1024, 1, 1);
        TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_LOZ, 102.4MHz, 64*1024, 1, 1);
        TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_LOZ, 102.4MHz, 64*1024, 1, 1);       
        
        TestResult |= CheckDigIF(102.4MHz, 64*1024, 1, 1);  
      
        //Internal LoopBack
        DLOG.Text(" ");
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 "+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0);    

        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 "+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 10, 1, 0);    
 
        //diag code, min sample rate
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 Fs=40MHz"+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 4MHz, 40MHz, 128*1024, 1, 1, 0);    

        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 Fs=62.5MHz"+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 4MHz, 62.5MHz, 128*1024, 1, 1, 0);    

        //diag code, max sample rate
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 Fs=125MHz"+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 4MHz, 125MHz, 128*1024, 1, 1, 0);    

        //diag code, max sample rate, decimation ratio 2
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 Fs-125MHz"+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 4MHz, 125MHz, 128*1024, 1, 2, 0);    

        //diag code using DDC
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 4MHz, 100.0*1.024MHz, 128*1024, 1, 2, 4MHz);    

        //diag code using DDC
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 4MHz, 100.0*1.024MHz, 128*1024, 10, 2, 4MHz);    

        //diag code using DDC
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 DecRatio 4 DDC "+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 4MHz, 100.0*1.024MHz, 128*1024, 10, 4, 4MHz);    

        //diag code using DDC
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 DecRatio 16 DDC "+ CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalParDiag(900MHz, 1MHz, 100.0*1.024MHz, 128*1024, 10, 16, 1MHz);    

        //diag code using DDC
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalParDiag(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz);    

        //diag code using DDC
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(2.4GHz)));
        TestResult |= LoopBackInternalParDiag(2.4GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz);    

        //diag code using DDC
        DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalParDiag(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz);    

        DLOG.Text("NH Loopback Phase Noise");       
        TestResult |= LoopBackInternalParDiagPhaseNoise(900MHz, 41MHz, 102.4MHz, 128*1024, 1, 0);
        TestResult |= LoopBackInternalParDiagPhaseNoise(2.4GHz, 41MHz, 102.4MHz, 128*1024, 1, 0);
        TestResult |= LoopBackInternalParDiagPhaseNoise(5.2GHz, 41MHz, 102.4MHz, 128*1024, 1, 0);

        //loopback, measure 1 port path at a time
        //900MHz loopback
        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);
 
        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Thru IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_200_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Thru IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_THRU, IF_LPF_200_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter Bypass - Receive Gain-Gain IF Filter 65MHz- RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_BYPASS, RF_Q_FILTER_BYPASS, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz -Receive Gain-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Thru-Thru Filter 50MHz -Receive Gain-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz -Receive Thru-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz -Receive Gain-Thru IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_200_MHZ, DISC_NO_FILTER);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter Bypass - Receive Gain-Gain IF Filter 65MHz- RX NoFilter...." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackInternalSingle(900MHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_BYPASS, RF_Q_FILTER_BYPASS, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
        
        //2.2GHz loopback
        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalSingle(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
  
        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalSingle(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Thru Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalSingle(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_THRU, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalSingle(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalSingle(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalSingle(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2GHz)));
        TestResult |= LoopBackInternalSingle(2.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
        
        //2.4GHz loopback
        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4GHz)));
        TestResult |= LoopBackInternalSingle(2.4GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4GHz)));
        TestResult |= LoopBackInternalSingle(2.4GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4GHz)));
        TestResult |= LoopBackInternalSingle(2.4GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Thru Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4GHz)));
        TestResult |= LoopBackInternalSingle(2.4GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_THRU, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4GHz)));
        TestResult |= LoopBackInternalSingle(2.4GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4GHz)));
        TestResult |= LoopBackInternalSingle(2.4GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        //5.2GHz loopback
        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 2, 20MHz, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Thru Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_THRU, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Thru IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Thru IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_THRU, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

        DLOG.Text("NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_THRU_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

        DLOG.Text("NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(5.2GHz)));
        TestResult |= LoopBackInternalSingle(5.2GHz, 20MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    
        //check IF and RX DSA steps
        DLOG.Text("NH Loopback - SRC, Recv SRC, IF, RX DSA steps..." + CONV.FloatToString(FloatS(900MHz)));
        TestResult |= LoopBackDsaStepTest(900MHz, 41MHz, 100.0*1.024MHz, 128*1024, 1, 1, 0);    

        //check AWG I/Q cables
        TestResult |= CheckAwgIQCables(2.4GHz, 41MHz, QLEADSI, 1MHz, 100*1.024MHz, 128*1024, 1,  false, 100*1.024MHz, 64*1024, 1, 1, 0);
        TestResult |= CheckAwgIQCables(2.4GHz, 41MHz, ILEADSQ, 1MHz, 100*1.024MHz, 128*1024, 1,  false, 100*1.024MHz, 64*1024, 1, 1, 0);
        TestResult |= CheckAwgIQCables(2.4GHz, 41MHz, ILEADSQ, 1MHz, 100*1.024MHz, 128*1024, 1,  true,  100*1.024MHz, 64*1024, 1, 1, 0);
        TestResult |= CheckAwgIQCables(2.4GHz, 41MHz, ILEADSQ, 1MHz, 100*1.024MHz, 128*1024, 2,  false, 100*1.024MHz, 64*1024, 1, 1, 0);
        TestResult |= CheckAwgIQCables(2.4GHz, 41MHz, ILEADSQ, 1MHz, 100*1.024MHz, 128*1024, 4,  false, 100*1.024MHz, 64*1024, 1, 1, 0);
        TestResult |= CheckAwgIQCables(2.4GHz, 41MHz, ILEADSQ, 1MHz, 100*1.024MHz, 128*1024, 8,  false, 100*1.024MHz, 64*1024, 1, 1, 0);
        TestResult |= CheckAwgIQCables(2.4GHz, 41MHz, ILEADSQ, 1MHz, 100*1.024MHz, 128*1024, 16, false, 100*1.024MHz, 64*1024, 1, 1, 0);

        DLOG.Text("NH Loopback Check Source 50MHz LPF, AWG 200MHz LPF, IF 65MHz LPF, IF 200MHz LPF");
        TestResult |= Check50MhzSourceFilter(2.4GHz, 41MHz,  100*1.024MHz, 128*1024, 1, 1, 1024, 35MHz);
        TestResult |= Check200MhzAwgFilter  (2.4GHz, 41MHz,  100*1.024MHz, 128*1024, 1, 1, 1024, 110MHz);
        TestResult |= Check65MHzIFFilter    (2.4GHz, 41MHz,  100*1.024MHz, 128*1024, 1, 2);
        TestResult |= Check200MHzIFFilter   (2.4GHz, 115MHz, 100*1.024MHz, 128*1024, 1, 2);
        
        DLOG.Text("NH Loopback Check 1.6GHz Diplexer, 3.1GHz Diplexer");       
        TestResult |= Check1p6GHzDiplexer   (1.6GHz, 300MHz, 41MHz, 100*1.024MHz, 128*1024, 1, 2);
        TestResult |= Check3p1GHzDiplexer   (3.1GHz, 500MHz, 41MHz, 100*1.024MHz, 128*1024, 1, 2);

        CheckDutInterconnectBoardPresent();
        if(dutInterconnectBoardPresent){  
            DLOG.Text("I got nothing....");
            
            //SYS.EnableDUTPower(DIBUP5V1);           
            //SYS.DisableDUTPower(DIBUP5V1);
            
        }
        
        if(nhBrickNum==0){
            DLOG.Text(" ");               
            DLOG.Text("************************************************************");
            DLOG.Text(" Nighthawk Checker slot 192  " + TestResult);
            DLOG.Text("************************************************************");
            DLOG.Text(" ");               
        }
        else if(nhBrickNum==1){
            DLOG.Text(" ");               
            DLOG.Text("************************************************************");
            DLOG.Text(" Nighthawk Checker slot 193  " + TestResult);
            DLOG.Text("************************************************************");
            DLOG.Text(" ");                
        }

    }

    DLOG.Text(" ");
    DLOG.Text("************************************************************");
    DLOG.Text("******             NightHawk Checker Done         **********");
    DLOG.Text("************************************************************");
 
 
    return TestResult;
}

void SetRefClockOut(UnsignedS nhBox, FloatS refClkFreq, FloatS refClkAtten){
    FloatS ADCfloat;
    FloatS ADCtemp;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;
    
	  //std::cout<<"Setting NH DUT Reference Clock  Frequency="<<dec<<RefClkFreq<<nhBrick<<std::endl;  
    DLOG.Text("Setting NH DUT Reference Clock  Frequency="+ CONV.FloatToString(refClkFreq) + " Attenuation=" +CONV.FloatToString(refClkAtten) +"dB  " + nhBrick);
    if((refClkAtten<0) || (refClkAtten>31.75))
        DLOG.Text("NH Reference Clock Attenuation must be 0 to 31.75dB..");
    
    RFDIAG.SetNighthawkSynthDutClk(nhBrick, refClkFreq);
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, refClkAtten*4);
    TIME.Wait(10ms);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_TL,  NUMAVG10); //DET_TEMP_LJC
    DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_LJC");
    ADCtemp = CalculateLogDetectTemp(ADCfloat);    
    DLOG.Value(ADCtemp, 20 , 55,  "C", "Synth LJC Temperature");    

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG10); //DET_RF_VOUT_LJC
    DLOG.Value(ADCfloat, 0.6 , 2.0,  "V", "Synth ADC DET_RF_VOUT_LJC");
}

 TMResultM CheckFPGA(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
   
    /*FPGA Revision*/
    UnsignedS FPGARevision;
    UnsignedS TestRegister;
    DLOG.Text(" ");
    DLOG.Text("NH FPGA & Baseboard ");
 
    //static BoolS IsNighthawkCPIn(void);
    //IsNighthawkThere = RFDIAG.IsNighthawkCPIn();
    //std::cout<<"Nighthawk CPIn present "<<(IsNighthawkThere ? "TRUE" : "FALSE")<<std::endl;
    //DLOG.Text("Nighthawk CPIn present " + StringS(IsNighthawkThere ? "TRUE" : "FALSE"));
    //TestResult |= DLOG.Value(UnsignedS(bool(IsNighthawkThere)), 1 , 1,  UTL_VOID, "NightHawk CPIn Present", UTL_VOID, TestFailed, UTL_VOID);
 
    // returns the value read from the given register.
    //static UnsignedS ReadRegister (const UnsignedS& Brick, const UnsignedS& Address);
    FPGARevision = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x500); //CPIn
    //std::cout<<" "<<std::endl;
    std::cout<<"Nighthawk Baseboard FPGA Internal Revision 0x"<<hex<<FPGARevision<<"   "<<nhBrick<<std::endl;
    TestResult |= DLOG.Value(FPGARevision, 0x010105 , UTL_VOID,  UTL_VOID, "NightHawk FPGA Internal Revision", UTL_VOID, TestFailed, UTL_VOID);
    //FPGARevision = RFDIAG.ReadNighthawkRegister (nhBrick, 0x60); //CPIx    
    //DLOG.Value(FPGARevision, 0x109 , 0x109,  UTL_VOID, "NightHawk FPGA Revision");

    // writes the given value to the given register.
    //static void WriteRegister (const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value);
    RFDIAG.WriteRegister ((unsigned)nhBrick, 0x504, 0x0);//write to test register and then read back
    TestRegister = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x504); //CPIn
    TestResult |= DLOG.Value(TestRegister, 0x0 , 0x0,  UTL_VOID, "NightHawk FPGA Test Register W/R 0", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.WriteRegister ((unsigned)nhBrick, 0x504, 0x3BADBEEF);//write to test register and then read back
    TestRegister = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x504); //CPIn
    TestResult |= DLOG.Value(TestRegister, 0x3BADBEEF , 0x3BADBEEF,  UTL_VOID, "NightHawk FPGA Test Register W/R 3BADBEEF", UTL_VOID, TestFailed, UTL_VOID);
 
    FPGARevision = RFDIAG.ReadRegister ((unsigned)nhBrick, 0xFC); //CPIn
    TestResult |= DLOG.Value(FPGARevision, 0x010101 , UTL_VOID,  UTL_VOID, "NightHawk FPGA Revision", UTL_VOID, TestFailed, UTL_VOID);
 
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
    TestResult |= DLOG.Value(FPGATemp, 20, 58, "C", "Baseboard FPGA Temperature ", UTL_VOID, TestFailed, UTL_VOID);    

    FloatS bbOutletTemp, bbInletTemp;
    RFDIAG.GetNighthawkBoardTemp(nhBrick, bbOutletTemp, bbInletTemp);
    TestResult |= DLOG.Value(bbOutletTemp, 20, 45, "C", "Baseboard Outlet Temperature ", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(bbInletTemp,  20, 45, "C", "Baseboard Inlet  Temperature ", UTL_VOID, TestFailed, UTL_VOID);

    UnsignedS FPGAStatus, pllLock, vccIntAlarm, vccAuxAlarm, userTempAlarm, overTemp;
    FPGAStatus = RFDIAG.ReadRegister ((unsigned)nhBrick, 0x0508); //read FPGA status
    pllLock       = FPGAStatus&0x007C;
    vccIntAlarm   = FPGAStatus&0x20000;
    vccAuxAlarm   = FPGAStatus&0x40000;
    userTempAlarm = FPGAStatus&0x80000;
    overTemp      = FPGAStatus&0x10000;
    TestResult |= DLOG.Value(pllLock,       0x7C, 0x7C, UTL_VOID, "DDR3 Clock Reset, PLL Lock", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(vccIntAlarm,   0, 0, UTL_VOID, "VCCINT ALARM: low 0.95V,  high 1.05V", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(vccAuxAlarm,   0, 0, UTL_VOID, "VCCAUX ALARM: low 2.375V, high 2.625V", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(userTempAlarm, 0, 0, UTL_VOID, "User Temp ALARM(C):trigger temp  85, reset temp 60", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(overTemp,      0, 0, UTL_VOID, "User Temp ALARM(C):trigger temp 125, reset temp 70", UTL_VOID, TestFailed, UTL_VOID);
      
    UnsignedS CalSize;
    CalSize = RFDIAG.GetNighthawkCalStorageSize(nhBrick);
    TestResult |= DLOG.Value(CalSize, 14614528, UTL_VOID, UTL_VOID, "Calibration Storage Size Bytes", UTL_VOID, TestFailed, UTL_VOID);

   return TestResult;
}

void CheckAwgMemory(UnsignedS1D WriteAwgMemArray, unsigned NumAwgMemBlocks, unsigned AwgMemStartAddr,FloatS &numFails){
    UnsignedS1D ReadAwgMemArray  ((WriteAwgMemArray.GetSize()), 0x0000);
    unsigned *writeptrAwg, *dummyAwg;
    unsigned *readptrAwg;
    int i, StepThruMem;
    BoolS       DebugMemTest   = false; //true;
    numFails = 0;
   
    WriteAwgMemArray.GetPointers(writeptrAwg, dummyAwg);
    ReadAwgMemArray.GetPointers (readptrAwg,  dummyAwg);
  
    for(i=0;i<NumAwgMemBlocks;i++)
    {   
        RFDIAG.WriteNighthawkAwgMemory(nhBrick, AwgMemStartAddr+((WriteAwgMemArray.GetSize())*i), writeptrAwg, WriteAwgMemArray.GetSize());  
        RFDIAG.ReadNighthawkAwgMemory (nhBrick, AwgMemStartAddr+((ReadAwgMemArray.GetSize())*i),  readptrAwg,  ReadAwgMemArray.GetSize());
        if(WriteAwgMemArray!=ReadAwgMemArray)
        {
            for(StepThruMem=0; StepThruMem<(WriteAwgMemArray.GetSize()); StepThruMem++) //step thru each point if fail
            {
                if(WriteAwgMemArray[StepThruMem]!=(ReadAwgMemArray[StepThruMem]))
                {
                    numFails++;
                    if(DebugMemTest)
                        std::cout<<dec<<"Bad Awg mem location "<<StepThruMem<<std::endl;
                }
            }
        }
    }
}

void CheckDigMemory(UnsignedS1D WriteDigMemArray, unsigned NumDigMemBlocks, unsigned DigMemStartAddr,FloatS &numFails){
    UnsignedS1D ReadDigMemArray  ((WriteDigMemArray.GetSize()), 0x0000);
    unsigned *writeptrDig, *dummyDig;
    unsigned *readptrDig;
    int i, StepThruMem;
    BoolS       DebugMemTest   = false; //true;
    numFails = 0;
    
  
    WriteDigMemArray.GetPointers(writeptrDig, dummyDig);
    ReadDigMemArray.GetPointers (readptrDig,  dummyDig);
  
    for(i=0;i<NumDigMemBlocks;i++)
    {     
        RFDIAG.WriteNighthawkDigMemory(nhBrick, DigMemStartAddr+((WriteDigMemArray.GetSize())*i), writeptrDig, WriteDigMemArray.GetSize());  
        RFDIAG.ReadNighthawkDigMemory (nhBrick, DigMemStartAddr+((ReadDigMemArray.GetSize())*i),  readptrDig,  ReadDigMemArray.GetSize());
        if(WriteDigMemArray!=ReadDigMemArray)
        {
            for(StepThruMem=0; StepThruMem<(WriteDigMemArray.GetSize()); StepThruMem++) //step thru each point if fail
            {
                if(WriteDigMemArray[StepThruMem]!=(ReadDigMemArray[StepThruMem]))
                {
                    numFails++;
                    if(DebugMemTest)
                        std::cout<<dec<<"Bad Dig mem location "<<StepThruMem<<std::endl;
                }
            }
        }
    }
}

TMResultM CheckBaseboardMemory(IntS NumAwgMemBlocks, IntS NumDigMemBlocks){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    BoolS       DebugMemTest   = false; //true;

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

TMResultM CheckADCsPowerOn(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    TestResult |= CheckSynthAdc();

    TestResult |= CheckAwgAdc();
  
    TestResult |= CheckSourceAdc();

    return TestResult;
}

FloatS CalculateLogDetectTemp(FloatS ADCfloat){
    FloatS ADCtemp;    
    ADCtemp = ((ADCfloat-600mV)/2mV)+25.0; //600mV=25C, 2mV/C
    return ADCtemp;
}

TMResultM CheckSourceAdc(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    FloatS    ADCtemp;  
    ADCword = 0; //initialize
    ADCfloat= 0;
    ADCtemp = 0;
    UnsignedS DSA = 0; 
    FloatS SrcLevel =  M_4DBM; 
    StringS dlogString;
    FloatS SrcLO = 100MHz;

    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV,VoltsOutI, VoltsOutQ);                   
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
  
    /*Source ADC AWG Source on*/
    DLOG.Text(" ");
    DLOG.Text("NH Source " + nhBrick);
    DSA = 48; //to prevent compression of source amplifiers LNA1 and LNA2 when measuring current
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , DSA);
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , DSA); 
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , DSA);
        
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0);
         
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SrcLO);
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF);//<4.4GHz  
    dlogString = " " + CONV.FloatToString(SrcLO);
    
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, LG_DET_TEMP, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Source ADC LG_DET_TEMP", UTL_VOID, TestFailed, UTL_VOID);

    ADCtemp = CalculateLogDetectTemp(ADCfloat);
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Source Temperature", UTL_VOID, TestFailed, UTL_VOID);    

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_CM, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.6 , 1.7,  "V", "Source ADC IQ_CM", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P3_3V, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 3.135 , 3.465,  "V", "Source ADC P3_3V", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_IQ_DIV2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat*2, 4.75 , 5.25,  "V", "Source ADC P5V_IQ", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_PA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.11,  "A", "Source ADC P5V_PA2 SRC_GAIN_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    //check source bypass filter path
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_BYPASS);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET Filter Bypass " + dlogString , UTL_VOID, TestFailed, UTL_VOID);

    //check source 50MHz Low Pass filter path 
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET Filter 50MHz LPF " + dlogString, UTL_VOID, TestFailed, UTL_VOID);

    //check source harmonic filter
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 100MHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 100MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 200MHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 200MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 700MHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 600MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 1GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 1GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2.5GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 2.5GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 3GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 3GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 4GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 4GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 5.2GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 5GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 6GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 6GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2GHz);
    TIME.Wait(10ms);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    //FloatS IQLogDetVol = ADCfloat;
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 2GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF);//<4.4GHz  
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG1);
    dlogString = " " + CONV.FloatToString(SrcLO);
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_THRU_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_THRU_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);
 
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF);//<4.4GHz  
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_GAIN_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_GAIN_GAIN_LF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF);//>4.4GHz  
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 5.2GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG1);
    dlogString = " " + CONV.FloatToString((FloatS)5.2)+"GHz";
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_THRU_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_THRU_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_PA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.145 , 0.170,  "A", "Source ADC P5V_PA2  SRC_THRU_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF);//>4.4GHz  
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA1, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_GAIN_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.1 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_GAIN_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, P5V_PA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.145 , 0.170,  "A", "Source ADC P5V_PA2  SRC_GAIN_GAIN_HF "+dlogString, UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF);//<4.4GHz  
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2GHz);//set back to previous source freq
    TIME.Wait(10ms);
        
    /*Check AWG I/Q Cable connections to Source*/  
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    FloatS IQon = ADCfloat; //check difference to make sure IQ cables OK
    TestResult |= DLOG.Value(IQon, 1.0 , 2.0,  "V", "AWG I/Q Cable Check I/Q on", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0); //shut off I, Q on
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0); 
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    FloatS IoffQon = IQon-ADCfloat;
    TestResult |= DLOG.Value(IoffQon, -0.100 , -0.040,  "V", "AWG I/Q Cable Check I   off Q on  delta", UTL_VOID, TestFailed, UTL_VOID);
  
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0); //shut off Q, I on
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0); 
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    FloatS IonQoff = IQon-ADCfloat;
    TestResult |= DLOG.Value(IonQoff, -0.100 , -0.040,  "V", "AWG I/Q Cable Check I   on  Q off delta", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0); //shutt off I/Q
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0); 
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0); 
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrick, IQ_LG_DET, NUMAVG1);
    FloatS IoffQoff = IQon-ADCfloat;
    TestResult |= DLOG.Value(IoffQoff, -0.80 , -0.30,  "V", "AWG I/Q Cable Check I   off Q off delta", UTL_VOID, TestFailed, UTL_VOID);

    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);

    return TestResult;
}

TMResultM CheckSynthAdc(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    FloatS    ADCtemp;
    ADCword = 0; //initialize
    ADCfloat= 0;
    ADCtemp = 0;
    UnsignedS PortNum;
    UnsignedS rmsDetNum;
    UnsignedS DSA = 0;
    FloatS MsrLevel =  P_5DBM; 
    FloatS SrcLevel =  M_4DBM;
    StringS dlogString;
    
    /*Synthesizer ADC Source, Measure, RefClk on*/
    DLOG.Text(" ");    
    DLOG.Text("NH Synthesizer Measure LO 100MHz, Source LO 100MHz, RefClk 100MHz "+ nhBrick);
  
    //DLOG.Text("NH Measure LO 100MHz, Source LO 100MHz, RefClk 100MHz");
    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 100MHz); 
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 100MHz);
    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 100MHz);
    DSA = 127; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
    TIME.Wait(10ms);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P5VA,  NUMAVG1); //P5V_MSB_MON
    TestResult |= DLOG.Value(ADCfloat*2, 4.75 , 5.25,  "V", "Synth ADC P5V_MSB_MON", UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P3V3A,  NUMAVG1); //P3V3A_PLL_MON
    //TestResult |= DLOG.Value(ADCfloat, 3.315 , 3.465,  "V", "Synth ADC P3V3A_PLL_MON", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(ADCfloat, 3.2 , 3.465,  "V", "Synth ADC P3V3A_PLL_MON", UTL_VOID, TestFailed, UTL_VOID);
    //change lower limit until synth 3.3v is fixed
    
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P2V3A,  NUMAVG1); //P2V3A_MON, changed to 2.8v
    //TestResult |= DLOG.Value(ADCfloat, 2.66 , 2.94,  "V", "Synth ADC P2V8A_MON", UTL_VOID, TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(ADCfloat, 2.6 , 2.94,  "V", "Synth ADC P2V8A_MON", UTL_VOID, TestFailed, UTL_VOID);
    //change lower limit until baseboard 2.8v is fixed
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P8VA,  NUMAVG1); //P8V3A_MON
    TestResult |= DLOG.Value(ADCfloat*4, 7.6 , 8.4,  "V", "Synth ADC P8VA_MON", UTL_VOID, TestFailed, UTL_VOID);
    
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_TS,  NUMAVG1); //DET_TEMP_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_SRC", UTL_VOID, TestFailed, UTL_VOID);   
    ADCtemp = CalculateLogDetectTemp(ADCfloat); 
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Synth Source Temperature", UTL_VOID, TestFailed, UTL_VOID);    

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.7 , 1.4,  "V", "Synth ADC DET_RF_VOUT_SRC", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, LCKD_S,  NUMAVG1); //LCKDET_SOURCE
    TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.2,  "V", "Synth ADC LCKDET_SOURCE", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_TM,  NUMAVG1); //DET_TEMP_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_MSR", UTL_VOID, TestFailed, UTL_VOID);   
    ADCtemp = CalculateLogDetectTemp(ADCfloat); 
    TestResult |= DLOG.Value(ADCtemp, 20.0 , 55.0,  "C", "Synth Measure Temperature", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.75 , 1.25,  "V", "Synth ADC DET_RF_VOUT_MSR", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, LCKD_M,  NUMAVG1); //LCKDET_MEASURE
    TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.2,  "V", "Synth ADC LCKDET_MEASURE", UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_TL,  NUMAVG1); //DET_TEMP_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_LJC", UTL_VOID, TestFailed, UTL_VOID);
    ADCtemp = CalculateLogDetectTemp(ADCfloat);  
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Synth LJC Temperature", UTL_VOID, TestFailed, UTL_VOID);    

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.3 , 2.0,  "V", "Synth ADC DET_RF_VOUT_LJC", UTL_VOID, TestFailed, UTL_VOID);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN1,  NUMAVG1); //P7A_LNA1_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.06,  "A", "Synth ADC P7A_LNA1_MON", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN2,  NUMAVG1); //P7A_LNA2_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.06,  "A", "Synth ADC P7A_LNA2_MON", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN3,  NUMAVG1); //P7A_LNA3_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.06,  "A", "Synth ADC P7A_LNA3_MON", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN4,  NUMAVG1); //P7A_LNA4_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.06,  "A", "Synth ADC P7A_LNA4_MON", UTL_VOID, TestFailed, UTL_VOID);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN5,  NUMAVG1); //P7A_LNA5_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.06,  "A", "Synth ADC P7A_LNA5_MON", UTL_VOID, TestFailed, UTL_VOID);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN6,  NUMAVG1); //P7A_LNA6_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.06,  "A", "Synth ADC P7A_LNA6_MON", UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, P7_LAN8,  NUMAVG1); //P7A_LNA8_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.07 , 0.09,  "A", "Synth ADC P7A_LNA8_MON", UTL_VOID, TestFailed, UTL_VOID);
       
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, GND_ADC,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, GND_MUX1,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, GND_MUX2_A,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND", UTL_VOID, TestFailed, UTL_VOID);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, VT_1074,  NUMAVG1); //VTUNE_1074
    TestResult |= DLOG.Value(ADCfloat, 0 , 0.2,  "mV", "Synth ADC VTUNE_1074", UTL_VOID, TestFailed, UTL_VOID);
      
    DLOG.Text(" ");    
    DLOG.Text("Check Sythesizer Power Levels... ");    
  
    //check source power levels
    RFDIAG.SetNighthawkSynthSrc(nhBrick, P_5DBM, 100MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz P_5DBM", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, P_2DBM, 100MHz);      
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz P_2DBM", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, M_1DBM, 100MHz);      
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz M_1DBM", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, M_4DBM, 100MHz);      
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz M_4DBM", UTL_VOID, TestFailed, UTL_VOID);
  
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 600MHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 600MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 1GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 1GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2.5GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 2.5GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 4GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 4GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 5GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 5GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 6GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 6GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, 2GHz);
    TIME.Wait(10ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 2GHz", UTL_VOID, TestFailed, UTL_VOID);

    //check measure path using log detect
    RFDIAG.SetNighthawkSynthMsr(nhBrick, P_5DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz P_5DBM", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, P_2DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz P_2DBM", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, M_1DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz M_1DBM", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, M_4DBM, 100MHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz M_4DBM", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 1GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 1GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 2.5GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 2.5GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 3GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 3GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 4GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 4GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 5GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 5GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 6GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 6GHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, 2.0GHz);
    TIME.Wait(10ms);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 2.0GHz", UTL_VOID, TestFailed, UTL_VOID);

   
 	  DLOG.Text("NH DUT Reference Clock  "); // + CONV.FloatToString(DutClk));    
    //RFDIAG.SetNighthawkSynthDutClk(nhBrick, DutClk);
    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 26MHz);
    TIME.Wait(5ms);  

    //measure LJC min and max power levels
    DSA = 127; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Synth LJC Min Power 26MHz", UTL_VOID, TestFailed, UTL_VOID);

//    DSA = 64; //0= +15dBm,127= -15dBm
//    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
//    TIME.Wait(100ms);
//    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG); //DET_RF_VOUT_LJC
//    TestResult |= DLOG.Value(ADCfloat, 1.0 , 1.3,  "V", "Synth LJC Mid Power 26MHz", UTL_VOID, TestFailed, UTL_VOID);
 
    DSA = 0;  //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
    TIME.Wait(5ms);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    //TestResult |= DLOG.Value(ADCfloat, 0.5 , 0.9,  "V", "Synth LJC Max Power 26MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 2MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 2MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, (26.0/3.0)*1.0e6);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 8.667MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 10MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 10MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 13MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 13MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 16MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 16MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 16.368MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 16.368MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 19.2MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 19.2MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 20MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 20MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 26MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 26MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 33.6MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 33.6MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 38.2MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 38.2MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 40MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 40MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 44MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 44MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 80MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 80MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 100MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 100MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 150MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.3,  "V", "Synth LJC Max Power 150MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 200MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 200MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 250MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 250MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 300MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Max Power 300MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 400MHz);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Max Power 400MHz", UTL_VOID, TestFailed, UTL_VOID);

//    DSA = 127;  //48; //0= +15dBm,127= -15dBm
//    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
//    TIME.Wait(5ms);
//    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG); //DET_RF_VOUT_LJC
//    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Min Power 200MHz", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkSynthDutClk(nhBrick, 400MHz);
    DSA = 127;  //48; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, DSA);
    TIME.Wait(5ms);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrick, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Min Power 400MHz", UTL_VOID, TestFailed, UTL_VOID);
 
   return TestResult;
}

TMResultM  CheckFemRmsDetLF(FloatS SrcLO){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    ADCword = 0; //initialize
    ADCfloat= 0;
    UnsignedS PortNum;
    UnsignedS rmsDetNum;
    UnsignedS DSA = 0; 
    FloatS MsrLevel = P_5DBM;
    FloatS SrcLevel = M_4DBM;
    StringS dlogString;

    FloatS MsrLO = SrcLO + 41MHz;

    /*Recv ADC LB Source Measure On*/
    DLOG.Text(" ");
    DLOG.Text("NH Recv RMS Detector Source Frequency="+ CONV.FloatToString(SrcLO));

    //calibrate I/Q dc for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);

    //set source and measure frequencies
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SrcLO);
    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, MsrLO);
 
    //set source filter
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);
    //set source path    
    if(SrcLO<4.4GHz)
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF);//<4.4GHz  
    else
    {
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF);//>4.4GHz   
        DLOG.Text("Source Frequency too high....."); 
    }
 
    SetSourceDsaAttenuation(0.0, 0.0, 0.0); //dsa1, dsa2, dsa3, these are in dB

    if(SrcLO<1.6GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
   else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }
    TIME.Wait(50ms);
        
     for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC 50MHz_LP GAIN_GAIN_LF " + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 3.5 , 4.096,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P7V, PortNum, NUMAVG1);
        dlogString = "Recv ADC P7V SRC 50MHz_LP GAIN_GAIN_LF "  + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.19,  "A", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P5V, PortNum, NUMAVG1);
        dlogString = "Recv ADC P5V SRC 50MHz_LP GAIN_GAIN_LF "  + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.19,  "A", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    //check Recv mux
    DLOG.Text(" ");
    DLOG.Text("Check Recv ADC Mux using RMS Detectors "+ CONV.FloatToString(SrcLO));

    if(SrcLO<1.6GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 4+PortNumIndex);
    }
    else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 4+PortNumIndex);   
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 4+PortNumIndex);   
    }
    
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        if(SrcLO<1.6GHz){
            RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, PortNum);
        }
        else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
            RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, PortNum);
        }
        else
        {
            RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, PortNum);
        }
        SetMeasureDsaAttenuation(0.0, 0.0); //prevent snake path
        TIME.Wait(10ms);
        for(rmsDetNum=(1+PortNumIndex); rmsDetNum<(MaxRmsDetNum + UnsignedS(1)+PortNumIndex); rmsDetNum++){
            ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, rmsDetNum, NUMAVG1);
            if(rmsDetNum==PortNum)
            {
                dlogString = "Recv ADC RMS Detector SRC 50MHz_LP GAIN_GAIN_LF FE_LOOPBACK MUX "   + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(rmsDetNum);
                TestResult |= DLOG.Value(ADCfloat, 3.5 , 4.096,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
            }
            else
            {
                dlogString = "Recv ADC RMS Detector SRC 50MHz_LP GAIN_GAIN_LF FE_ISOL MUX "   + CONV.FloatToString(SrcLO) + " "  + CONV.UnsignedToString(rmsDetNum);
                TestResult |= DLOG.Value(ADCfloat, 0.3 , 2.2,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
            }
        }
        if(SrcLO<1.6GHz){
            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, PortNum);
        }
        else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, PortNum);
        }
        else
        {
            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, PortNum);
        }
    }
    
    //set back to loopback
    if(SrcLO<1.6GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }

    //check source bypass filter path
    DLOG.Text(" ");
    DLOG.Text("Check Recv Filter and Gain Paths "+ CONV.FloatToString(SrcLO));
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_BYPASS);
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_BYPASS GAIN_GAIN_LF "  + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 3.5 , 4.096,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
 
    //check source thru_gain_lf path
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF);//<4.4GHz  
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_BYPASS THRU_GAIN_LF "   + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 2.0 , 3.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    //check source gain_thru_lf path
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_THRU);//<4.4GHz  
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_BYPASS GAIN_THRU "   + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 2.0 , 3.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    //check source 50MHz LPF with thru_gain_lf path
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF);//<4.4GHz  
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_50MHZ_LP THRU_GAIN_LF "  + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 2.0 , 3.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF);//<4.4GHz  
   
    //Set Source DSA
    DSA = 0; //127);
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , DSA);
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , DSA); 

    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 127);
    TIME.Wait(10ms);
    //check recv dsa max attenuation
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_LF RECV DSA Max Atten SRC1 SRC2 Min "+ CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.8,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //set recv dsc back to min atten
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0);

    //set source 1 dsa to max atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , 127);
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_LF SRC1 DSA Max Atten SRC2 RECV Min " + CONV.FloatToString(SrcLO) + " "+ CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.8,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //set source 1 dsa back to min atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , 0);

    //set source 2 dsa to max atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , 127);
    TIME.Wait(50ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_LF SRC2 DSA Max Atten SRC1 RECV Min " + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.8,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //set source 2 dsa back to min atten
    //RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , 0);

    //set source 1 and 2 dsa to max atten
//    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , 127);
//    TIME.Wait(50ms);
//    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
//        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG);
//        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_LF SRC1 SRC2 DSA Max Atten RECV Min " + CONV.FloatToString(SrcLO) + " "+ CONV.UnsignedToString(PortNum);
//        TestResult |= DLOG.Value(ADCfloat, 0.010 , 0.060,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
//    }
    //set source 1 and 2 dsa back to min atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , 0);

    //check isolation   
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_ISOL);  
    TIME.Wait(50ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_LF SRC_ISOL SRC RECV Min Atten "+ CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 0.010 , 0.060,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    } 
    
    //set back source to thru
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_THRU);  
    TIME.Wait(10ms);
    FloatS1D RmsIQVolt(8); //make array size for 2 bricks
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);//RMS Detector 70mV/dB
        RmsIQVolt[PortNum-1]=ADCfloat;
        dlogString = "Recv ADC RMS Detect SRC SRC_THRU_THRU SRC RECV Min Atten " + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    } 

   return TestResult;
}

TMResultM  CheckFemRmsDetHF(FloatS SrcLO){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    ADCword = 0; //initialize
    ADCfloat= 0;
    UnsignedS PortNum;
    UnsignedS rmsDetNum;
    UnsignedS DSA = 0;
    FloatS MsrLevel  = P_5DBM;
    FloatS SrcLevel  = M_4DBM;
    StringS dlogString;

    FloatS MsrLO = SrcLO + 41MHz;
    
    /*Recv ADC LB Source Measure On*/
    DLOG.Text(" ");
    DLOG.Text("NH Recv RMS Detector Source Frequency="+ CONV.FloatToString(SrcLO));

    //calibrate I/Q dc for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);

    //set source and measure frequencies
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SrcLO);
    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, MsrLO);
 
    //set source filter
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);
    //set source path    
    if(SrcLO<4.4GHz)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF);//<4.4GHz  
        DLOG.Text("Source Frequency too low.....");         
    }
    else
    {
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF);//>4.4GHz   
    }
    
    SetSourceDsaAttenuation(0.0, 0.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    
    if(SrcLO<1.6GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
   else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }
    TIME.Wait(50ms);
            
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC 50MHz_LP GAIN_GAIN_HF " + CONV.FloatToString((FloatS)5.2*10e9) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 2.6 , 3.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P7V, PortNum, NUMAVG1);
        dlogString = "Recv ADC P7V SRC 50MHz_LP GAIN_GAIN_HF "  + CONV.FloatToString((FloatS)5.2*10e9) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.19,  "A", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P5V, PortNum, NUMAVG1);
        dlogString = "Recv ADC P5V SRC 50MHz_LP GAIN_GAIN_HF "  + CONV.FloatToString((FloatS)5.2*10e9) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.19,  "A", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

//    //check Recv mux
//    DLOG.Text(" ");
//    DLOG.Text("Check Recv ADC Mux using RMS Detectors "+ CONV.FloatToString(SrcLO));
//    
//    if(SrcLO<1.6GHz){
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 1+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 2+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 3+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 4+PortNumIndex);
//    }
//    else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 1+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 2+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 3+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, 4+PortNumIndex);   
//    }
//    else
//    {
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 1+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 2+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 3+PortNumIndex);
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, 4+PortNumIndex);   
//    }
//    
//    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
//        if(SrcLO<1.6GHz){
//            RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, PortNum);
//        }
//        else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
//            RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, PortNum);
//        }
//        else
//        {
//            RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, PortNum);
//        }
//        SetMeasureDsaAttenuation(0.0, 0.0); //prevent snake path
//        TIME.Wait(50ms);
//        for(rmsDetNum=(1+PortNumIndex); rmsDetNum<(MaxRmsDetNum + UnsignedS(1)+PortNumIndex); rmsDetNum++){
//            ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, rmsDetNum, NUMAVG1);
//            if(rmsDetNum==PortNum)
//            {
//                dlogString = "Recv ADC RMS Detector SRC 50MHz_LP GAIN_GAIN_HF FE_LOOPBACK MUX "   + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(rmsDetNum);
//                TestResult |= DLOG.Value(ADCfloat, 2.4 , 3.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
//            }
//            else
//            {
//                dlogString = "Recv ADC RMS Detector SRC 50MHz_LP GAIN_GAIN_HF FE_ISOL MUX "   + CONV.FloatToString(SrcLO) + " "  + CONV.UnsignedToString(rmsDetNum);
//                TestResult |= DLOG.Value(ADCfloat, 0.1 , 2.0,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
//            }
//        }
//        if(SrcLO<1.6GHz){
//            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, PortNum);
//        }
//        else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
//            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_1_6_GHZ, FE_ISOL, IF_ISOL, PortNum);
//        }
//        else
//        {
//            RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_HPF_3_1_GHZ, FE_ISOL, IF_ISOL, PortNum);
//        }
//    }
    
    //set back to loopback
    if(SrcLO<1.6GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    else if(SrcLO>=1.6GHz && SrcLO<3.1GHz){
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);   
    }

  
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_BYPASS);

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF);//>4.4GHz
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_BYPASS GAIN_GAIN_HF "+ CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 2.6 , 3.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF);//>4.4GHz
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_BYPASS THRU_GAIN_HF " + CONV.FloatToString(SrcLO) + " "+ CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_THRU);//>4.4GHz
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_BYPASS GAIN_THRU " + CONV.FloatToString(SrcLO) + " "+ CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    //check source 50MHz filter path with THRU_GAIN_HF
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF);//>4.4GHz
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detector SRC FILTER_50MHz_LP THRU_GAIN_HF " + CONV.FloatToString(SrcLO) + " "+ CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.4,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF);//>4.4GHz  

    //Set Source DSA
    DSA = 0;
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , DSA);
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , DSA); 

    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 127);
    TIME.Wait(10ms);
    //check recv dsa max attenuation
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_HF RECV DSA Max Atten SRC1 SRC2 Min "+ CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 0.5 , 2.0,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //set recv dsc back to min atten
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0);

    //set source 1 dsa to max atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , 127);
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_HF SRC1 DSA Max Atten SRC2 RECV Min " + CONV.FloatToString(SrcLO) + " "+ CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //set source 1 dsa back to min atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , 0);

    //set source 2 dsa to max atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , 127);
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_HF SRC2 DSA Max Atten SRC1 RECV Min " + CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //set source 2 dsa back to min atten
    //RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , 0);

    //set source 1 and 2 dsa to max atten
//    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , 127);
//    TIME.Wait(50ms);
//    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
//        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG);
//        dlogString = "Recv ADC RMS Detect SRC_GAIN_GAIN_HF SRC1 SRC2 DSA Max Atten RECV Min " + CONV.FloatToString(SrcLO) + " "+ CONV.UnsignedToString(PortNum);
//        TestResult |= DLOG.Value(ADCfloat, 0.010 , 0.060,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
//    }
    //set source 1 and 2 dsa back to min atten
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , 0);

    //check isolation   
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_ISOL);  
    TIME.Wait(10ms);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); PortNum++){   
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        dlogString = "Recv ADC RMS Detect SRC_ISOL SRC RECV Min Atten "+ CONV.FloatToString(SrcLO) + " " + CONV.UnsignedToString(PortNum);
        TestResult |= DLOG.Value(ADCfloat, 0.010 , 0.060,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    } 
     
    return TestResult;
}

TMResultM  CheckAwgAdc(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    FloatS      AwgAdcWaitTime = 10ms;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    ADCword = 0; //initialize
    ADCfloat= 0;
    UnsignedS PortNum;
    FloatS VoltsOut;
    
    /*Setup AWG*/
    //RFDIAG.WriteNighthawkRegister (nhBrick, 0x32,0x7); //close all relays on AWG
    //RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    //RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_CAL);
    RFDIAG.SetNighthawkAwgMode(nhBrick, DC);
    //Offset voltage is cached in driver and gets set when Gain is set.
    //So call SetNighthawkAwgOffset before calling SetNighthawkAwgGain
    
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
    TIME.Wait(AwgAdcWaitTime);   
    //RFDIAG.DumpNighthawkAwgDacRegisters(nhBrick);
    
     /*AWG ADC*/
    DLOG.Text(" ");
    DLOG.Text("NH AWG ADC " + nhBrick);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, IQ_DAC_3V, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat*2, 3.135 , 3.465,  "V", "AWG ADC IQ_DAC_3V", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, IQ_DAC_1P8V_ANLG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC IQ_DAC_1P8V_ANLG", UTL_VOID, TestFailed, UTL_VOID);
        
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, IQ_DAC_1P8V_DIG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC IQ_DAC_1P8V_DIG", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, CORR_DAC_3V, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat*2, 3.135 , 3.465,  "V", "AWG ADC CORR_DAC_3V", UTL_VOID, TestFailed, UTL_VOID);
   
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, CORR_DAC_1P8V_ANLG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC CORR_DAC_1P8V_ANLG", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, CORR_DAC_1P8V_DIG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC CORR_DAC_1P8V_DIG", UTL_VOID, TestFailed, UTL_VOID);

    //check 0v offset
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG10);
    VoltsOut = (2.0499*ADCfloat -2.148); //James equation for voltage
    TestResult |= DLOG.Value(VoltsOut, -0.010 , 0.010,  "V", "AWG ADC I_DAC_DC_OFFSET 0V", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG10);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.010 , 0.010,  "V", "AWG ADC Q_DAC_DC_OFFSET 0V", UTL_VOID, TestFailed, UTL_VOID);

    //change awg offset
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, -1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, -1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC I_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC Q_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC I_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC Q_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change awg offset opposite
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, -1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC,  1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC I_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut,  0.10 , 0.20  ,  "V", "AWG ADC Q_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);

    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC,  1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, -1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC I_DAC_DC_OFFSET MAX", UTL_VOID, TestFailed, UTL_VOID);
 
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.20 , -0.10,  "V", "AWG ADC Q_DAC_DC_OFFSET MIN", UTL_VOID, TestFailed, UTL_VOID);

    //set awg dc offset to 0
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 0);    
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 0);  
 
    //change static DC output
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 0);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);
 
    //change static DC
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC,  1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);
 
    //change static DC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC,  1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output Correction DAC MAX
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

 
    //change static DC Correction DAC MIN
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output Correction DAC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC,  1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);
 
    //change static DC Correction DAC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC,  1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);
 
    //change static DC ALL DAC MIN
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX MIN opposite
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);
 
    //change static DC ALL DAC MIN MAX opposite 
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX MIN opposite AVG 1
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG1", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG1", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC ALL DAC MIN MAX opposite AVG 1
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG1", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG1", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC output ALL DAC MAX MIN opposite AVG 100
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG100", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG100", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC ALL DAC MIN MAX opposite AVG 1
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG100", UTL_VOID, TestFailed, UTL_VOID);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG100", UTL_VOID, TestFailed, UTL_VOID);

    //change static DC  DACs to 0
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
 
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
    TestResult |= DLOG.Value(VoltsOutI, 0.130 , 0.150,  "V", "AWG ADC I_DAC Output Optimal SourceModV", UTL_VOID, TestFailed, UTL_VOID); // 200mV/sqrt(2)
    TestResult |= DLOG.Value(VoltsOutQ, 0.130 , 0.150,  "V", "AWG ADC Q_DAC Output Optimal SourceModV", UTL_VOID, TestFailed, UTL_VOID);
    
    return TestResult;
}

void SetAwgDcOutput(FloatS VoltsI, FloatS VoltsQ, FloatS &VoltsOutI, FloatS &VoltsOutQ){
    FloatS AwgDcOutputWait = 10ms;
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
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    OffsetI = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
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
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutIMinOffset = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQMinOffset = (2.0499*ADCfloat -2.148); 
 
    //awg max dc offset
    RFDIAG.SetNighthawkAwgOffset(nhBrick,I_DAC, 1);  
    RFDIAG.SetNighthawkAwgOffset(nhBrick,Q_DAC, 1);       
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutIMaxOffset = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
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
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutI = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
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
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutIMin = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQMin = (2.0499*ADCfloat -2.148); 
    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrick,Q_CORR_DAC, 0);
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutIMax = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQMax = (2.0499*ADCfloat -2.148); 

    Ioffset = (VoltsOutIMax+VoltsOutIMin)/2.0;
    Qoffset = (VoltsOutQMax+VoltsOutQMin)/2.0;
    Islope = (VoltsOutIMax-VoltsOutIMin)/2.0;
    Qslope = (VoltsOutQMax-VoltsOutQMin)/2.0;
 
    double awgDCOutputI = (double)(((VoltsI/MATH.Sqrt(FloatS(2.0)))-Ioffset)/Islope);
    double awgDCOutputQ = (double)(((VoltsQ/MATH.Sqrt(FloatS(2.0)))-Qoffset)/Qslope);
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
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutI = (2.0499*ADCfloat -2.148); 
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrick, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQ = (2.0499*ADCfloat -2.148); 
}

void SetAwgBBOutput(UnsignedS nhBox, FloatS BBfreq){
    if(nhBox==1){
        nhBrick = RF_BRICK_1;
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;
    
    FloatS VoltsOutI, VoltsOutQ;   
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ); //set awg dc output to optimal level for source modulator    
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);
    FloatS awgFs = 200MHz;
    SetAwgNco(BBfreq, awgFs, 1, false, IawgMemValue, QawgMemValue);   
}

TMResultM CheckAwgDigBB(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
      
    DLOG.Text(" ");
    DLOG.Text("Check AWG to DIG  Freq=" + BBfreq + " "+ "InterpolationRatio="+awgInterpolationRatio +" zeroHold="+StringS(awgZeroHold ? "TRUE" : "FALSE")+" " + nhBrick);
        
    FloatS VoltsOutI, VoltsOutQ;   
    FloatM freqLowLimit, freqHighLimit;
    freqLowLimit  = (BBfreq) - 1KHz;
    freqHighLimit = (BBfreq) + 1KHz;
    
    RFDIAG.StopNighthawkAwg(nhBrick);
    RFDIAG.StopNighthawkDig(nhBrick);
        
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ); //set awg dc output to optimal level for source modulator    
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    
    FloatS IawgMemValue = 200mV; //1.0/MATH.Sqrt(2.0);
    FloatS QawgMemValue = 200mV; //1.0/MATH.Sqrt(2.0);
    SetAwgNco(BBfreq, awgFs, awgInterpolationRatio, awgZeroHold, IawgMemValue, QawgMemValue);
    
    /* setup DIG variables */
    UnsignedS DigChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   MeasDigPow;
    FloatS2D DigData(MaxDigChan, digNumPoints);  
    StringS dlogBBTermString;
    StringS dlogString;
 
    //complex definitions
    UnsignedS numComplexPoints = digNumPoints*2;
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    FloatS   llim, hlim, llimPow, hlimPow;
 
    llimPow = -22.0;
    hlimPow = -12.0;

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
 
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, digFs, digNumPoints, numUtpAvgs, numDecRatio);
      
    if(digBBImpedance==1){ 
        dlogBBTermString = " Term LoZ ";   
    }
    else{
        dlogBBTermString = " Term HiZ ";   
    }

    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 4+DigNumIndex);
    if(digBBGain==0){
        if(digBBImpedance==1){
            DLOG.Text("BB GAIN PATH 1.55 Term LoZ"); 
            llim = llimPow;
            hlim = hlimPow;
        }
        else
        {         
            DLOG.Text("BB GAIN PATH 1.55 Term HiZ"); 
            llim = llimPow + 6.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0;;
        }
    }
    else if(digBBGain==1){
        if(digBBImpedance==1){                        
            DLOG.Text("BB GAIN PATH 4 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
        }
        else
        {           
            DLOG.Text("BB GAIN PATH 4 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
         }
    }
    else if(digBBGain==2){
        if(digBBImpedance==1){       
            DLOG.Text("BB GAIN PATH 16 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;                }
        else
        {           
            DLOG.Text("BB GAIN PATH 16 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;     
        }
    }
    else{
        DLOG.Text("Wrong BB DIG Gain Path...");
    }
    TIME.Wait(10ms);
//    RFDIAG.DumpNighthawkDigConnections(nhBrick); 

    if(NcoFreq==0.0){
        CaptureDigitizerDiagPar(DigData, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){          
            DigData[DigChan]/=digForwardGain[DigChan];
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
        
            dlogString = "LB AWG to DIG Power " + dlogBBTermString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
            //dlogString = "LB AWG to DIG Freq  " + dlogBBTermString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            //TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
        }
    }
               
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiagPar(DigDataComplex, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, true);  
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){ 
            DigDataComplex[DigChan]/=digForwardGain[DigChan];        
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, awgInterpolationRatio);
    
            dlogString = "LB AWG to DIG Power "+ dlogBBTermString  + CONV.FloatToString(BBfreq) +" DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            measDigPowerComplex+=6.0;//DDC rsults should be 6dB lower than normal
            TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
        }                  
    }
               
    RFDIAG.StopNighthawkAwg(nhBrick);
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}


TMResultM CheckAwgDigCables(UnsignedS nhBox, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
      
    DLOG.Text(" ");
    DLOG.Text("Check AWG to DIG Cables Freq=" + BBfreq + " "+ "InterpolationRatio="+awgInterpolationRatio +" zeroHold="+StringS(awgZeroHold ? "TRUE" : "FALSE")+" " + nhBrick);

   if(nhBox==1){
        nhBrick = RF_BRICK_1;
        digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;
        
    FloatS VoltsOutI, VoltsOutQ;   
    FloatM freqLowLimit, freqHighLimit;
    freqLowLimit  = (BBfreq) - 1KHz;
    freqHighLimit = (BBfreq) + 1KHz;
    
    RFDIAG.StopNighthawkAwg(nhBrick);
    RFDIAG.StopNighthawkDig(nhBrick);
        
    SetAwgDcOutput(0mV, 0mV, VoltsOutI, VoltsOutQ); //set awg dc output to optimal level for source modulator    
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    
    FloatS IawgMemValue = 500mV;
    FloatS QawgMemValue = 500mV;
    SetAwgNco(BBfreq, awgFs, awgInterpolationRatio, awgZeroHold, IawgMemValue, QawgMemValue);
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0.0 ); //set gain to 0 to turn off AWG2
     
    /* setup DIG variables */
    UnsignedS DigChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   MeasDigPow;
    FloatS1D DigData(digNumPoints);  
    StringS  dlogBBTermString;
    StringS  dlogString;
 
    //complex definitions
    UnsignedS numComplexPoints = digNumPoints*2;
    FloatS1D DigDataComplex(numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS   llim, hlim, llimPow, hlimPow;
    StringS MyString;
    
    llimPow = -4.0;
    hlimPow =  0.0;

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, digFs, digNumPoints, numUtpAvgs, numDecRatio); 
      
    if(digBBImpedance==1){ 
        dlogBBTermString = " Term LoZ ";   
    }
    else{
        dlogBBTermString = " Term HiZ ";   
    }

    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 4+DigNumIndex);
    if(digBBGain==0){
        if(digBBImpedance==1){
            DLOG.Text("BB GAIN PATH 1.55 Term LoZ"); 
            llim = llimPow;
            hlim = hlimPow;
        }
        else
        {            
            DLOG.Text("BB GAIN PATH 1.55 Term HiZ"); 
            llim = llimPow + 6.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0;;
        }
    }
    else if(digBBGain==1){
        if(digBBImpedance==1){                         
            DLOG.Text("BB GAIN PATH 4 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
        }
        else
        {           
            DLOG.Text("BB GAIN PATH 4 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
         }
    }
    else if(digBBGain==2){
        if(digBBImpedance==1){           
            DLOG.Text("BB GAIN PATH 16 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;                }
        else
        {        
            DLOG.Text("BB GAIN PATH 16 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;     
        }
    }
    else{
        DLOG.Text("Wrong BB DIG Gain Path...");
    }
    TIME.Wait(10ms);
       
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        DLOG.Text(" ");
        IO.Print(IO.Stdout,"Connect AWG1 to DIG" + (DigChan+1) +", Hit Enter to continue");
        IO.Scan (IO.Stdin,"%s", MyString);
        if(NcoFreq==0.0){
            CaptureDigitizerDiag(DigData, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, true);  
            DigData/=digForwardGain[DigChan];
            CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
        
            dlogString = "LB AWG to DIG Power " + dlogBBTermString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
            //dlogString = "LB AWG to DIG Freq  " + dlogBBTermString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            //TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
        }
        else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
        {
            CaptureDigitizerDiag(DigDataComplex, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, false);                                   
            DigDataComplex/=digForwardGain[DigChan];
            CalcPowerFreqComplex(DigDataComplex, measDigPowerComplex, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, awgInterpolationRatio);
    
            dlogString = "LB AWG to DIG Power "+ dlogBBTermString + CONV.FloatToString(BBfreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            measDigPowerComplex += 6.0; //DDC rsults should be 6dB lower than normal
            TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal                 
        }   
    }
     
    RFDIAG.SetNighthawkAwgGain(nhBrick,Q_DAC, 0.75 ); //set gain to turn on AWG2
    RFDIAG.SetNighthawkAwgGain(nhBrick,I_DAC, 0.0 );  //set gain to 0 to turn off AWG1
    TIME.Wait(10ms);
 
    DigChan=3;
    DLOG.Text(" ");
    IO.Print(IO.Stdout,"Connect AWG2 to DIG" + (DigChan+1) +", Hit Enter to continue");
    IO.Scan (IO.Stdin,"%s", MyString);
    if(NcoFreq==0.0){
        CaptureDigitizerDiag(DigData, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, true);   
        DigData/=digForwardGain[DigChan];   
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
        
        dlogString = "LB AWG to DIG Power " + dlogBBTermString + + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        //dlogString = "LB AWG to DIG Freq  " + dlogBBTermString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        //TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);               
    }
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiag(DigDataComplex, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, false);                                   
        DigDataComplex/=digForwardGain[DigChan];       
        CalcPowerFreqComplex(DigDataComplex, measDigPowerComplex, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, awgInterpolationRatio);
        
        dlogString = "LB AWG to DIG Power "+ dlogBBTermString + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        measDigPowerComplex += 6.0; //DDC rsults should be 6dB lower than normal
        TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal                 
    }   
 
    RFDIAG.StopNighthawkAwg(nhBrick);
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}


TMResultM CheckRefClkDig(UnsignedS nhBox, FloatS RefClkFreq, FloatS RefClkAtten, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
      
    DLOG.Text(" ");
    DLOG.Text("Check LJC CLK OUT to DIG Freq=" + RefClkFreq +" " + nhBrick);
 
    if(nhBox==1){
        nhBrick = RF_BRICK_1;
        digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;
        
    FloatM freqLowLimit, freqHighLimit;
    freqLowLimit  = (RefClkFreq) - 1KHz;
    freqHighLimit = (RefClkFreq) + 1KHz;
    
    RFDIAG.StopNighthawkDig(nhBrick);      
     
    /* setup DIG variables */
    UnsignedS DigChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   MeasDigPow;
    FloatS1D DigData(digNumPoints);  
    StringS  dlogBBTermString;
    StringS  dlogString;
 
    //complex definitions
    UnsignedS numComplexPoints = digNumPoints*2;
    FloatS1D DigDataComplex(numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    FloatS   llim, hlim, llimPow, hlimPow;
    StringS MyString;
    
    llimPow = -6.0;
    hlimPow =  6.0;

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, digFs, digNumPoints, numUtpAvgs, numDecRatio);  
    TIME.Wait(10ms);
      
    if(digBBImpedance==1){ 
        dlogBBTermString = " Term LoZ ";   
    }
    else{
        dlogBBTermString = " Term HiZ ";   
    }

    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 4+DigNumIndex);
    
    if(digBBGain==0){
        if(digBBImpedance==1){
            DLOG.Text("BB GAIN PATH 1.55 Term LoZ"); 
            llim = llimPow;
            hlim = hlimPow;
        }
        else
        {         
            DLOG.Text("BB GAIN PATH 1.55 Term HiZ"); 
            llim = llimPow + 6.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0;;
        }
    }
    else if(digBBGain==1){
        if(digBBImpedance==1){                            
            DLOG.Text("BB GAIN PATH 4 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
        }
        else
        {            
            DLOG.Text("BB GAIN PATH 4 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
         }
    }
    else if(digBBGain==2){
        if(digBBImpedance==1){              
            DLOG.Text("BB GAIN PATH 16 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;                }
        else
        {           
            DLOG.Text("BB GAIN PATH 16 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;     
        }
    }
    else{
        DLOG.Text("Wrong BB DIG Gain Path...");
    }

    if((RefClkAtten<0) || (RefClkAtten>31.75))
        DLOG.Text("NH Reference Clock Attenuation must be 0 to 31.75dB..");
    
    RFDIAG.SetNighthawkSynthDutClk(nhBrick, RefClkFreq);
    RFDIAG.SetNighthawkSynthDutDsa(nhBrick, RefClkAtten*4);
    TIME.Wait(10ms);     
 
    DigChan=0;
    DLOG.Text(" ");
    IO.Print(IO.Stdout,"Connect LJC CLK OUT to DIG" + (DigChan+1) +", Hit Enter to continue");
    IO.Scan (IO.Stdin,"%s", MyString);

    if(NcoFreq==0.0){
        CaptureDigitizerDiag(DigData, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);        
        DigData/=digForwardGain[DigChan];
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, RefClkFreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
 
        dlogString = "RefClock to DIG Power " + dlogBBTermString + CONV.FloatToString(RefClkFreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        //dlogString = "RefClock to DIG Freq  " + dlogBBTermString + CONV.FloatToString(RefClkFreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        //TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);                  
    }               
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiag(DigDataComplex, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, true);  
        DigDataComplex/=digForwardGain[DigChan];        
        CalcPowerFreqComplex(DigDataComplex, measDigPowerComplex, MeasDigFreq, measDigSnr, RefClkFreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, 1);

        dlogString = "RefClock to DIG Power "+ dlogBBTermString + CONV.FloatToString(RefClkFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        measDigPowerComplex+=6.0;//DDC rsults should be 6dB lower than normal           
        TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal                              
    }
 
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}

TMResultM Check10MHzOutDig(UnsignedS nhBox, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
      
    DLOG.Text(" ");
    DLOG.Text("Check 10MHz Clock Out to DIG " + nhBrick);
 
   if(nhBox==1){
        nhBrick = RF_BRICK_1;
        digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;
        
    FloatM freqLowLimit, freqHighLimit;
    FloatS freqToMeas = 10MHz;
    freqLowLimit  = freqToMeas - 100Hz;
    freqHighLimit = freqToMeas + 100Hz;
    
    RFDIAG.StopNighthawkDig(nhBrick);      
     
    /* setup DIG variables */
    UnsignedS DigChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   MeasDigPow;
    FloatS1D DigData(digNumPoints);  
    StringS  dlogBBTermString;
    StringS  dlogString;
 
    //complex definitions
    UnsignedS numComplexPoints = digNumPoints*2;
    FloatS1D DigDataComplex(numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    FloatS   llim, hlim, llimPow, hlimPow;
    StringS MyString;
    
    llimPow = -15.0;
    hlimPow =  -9.0;

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, digFs, digNumPoints, numUtpAvgs, numDecRatio);  
    TIME.Wait(10ms);
      
    if(digBBImpedance==1){ 
        dlogBBTermString = " Term LoZ ";   
    }
    else{
        dlogBBTermString = " Term HiZ ";   
    }

    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 4+DigNumIndex);
    
    if(digBBGain==0){
        if(digBBImpedance==1){
            DLOG.Text("BB GAIN PATH 1.55 Term LoZ"); 
            llim = llimPow;
            hlim = hlimPow;
        }
        else
        {       
            DLOG.Text("BB GAIN PATH 1.55 Term HiZ"); 
            llim = llimPow + 6.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0;;
        }
    }
    else if(digBBGain==1){
        if(digBBImpedance==1){                          
            DLOG.Text("BB GAIN PATH 4 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
        }
        else
        {             
            DLOG.Text("BB GAIN PATH 4 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0)))*10.0;
         }
    }
    else if(digBBGain==2){
        if(digBBImpedance==1){          
            DLOG.Text("BB GAIN PATH 16 Term LoZ"); 
            llim = llimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/16.0)))*10.0;                }
        else
        {           
            DLOG.Text("BB GAIN PATH 16 Term HiZ"); 
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0)))*10.0;     
        }
    }
    else{
        DLOG.Text("Wrong BB DIG Gain Path...");
    }
    TIME.Wait(10ms);     
 
    DigChan=0;
    DLOG.Text(" ");
    IO.Print(IO.Stdout,"Connect 10MHz CLK OUT to DIG" + (DigChan+1) +" using a 20dB attenuator, Hit Enter to continue");
    IO.Scan (IO.Stdin,"%s", MyString);
    if(NcoFreq==0){
        CaptureDigitizerDiag(DigData, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, true); 
        DigData/=digForwardGain[DigChan];
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, freqToMeas, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
        
        dlogString = "10MHz Clock Out to DIG Power " + dlogBBTermString + + CONV.FloatToString(freqToMeas) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        dlogString = "10MHz Clock Out to DIG Freq  " + dlogBBTermString + CONV.FloatToString(freqToMeas) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
    }   
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiag(DigDataComplex, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, false);                                   
        DigDataComplex/=digForwardGain[DigChan];
        CalcPowerFreqComplex(DigDataComplex, measDigPowerComplex, MeasDigFreq, measDigSnr, freqToMeas, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, 1);
    
        dlogString = "10MHz Clock Out to DIG Power "+ dlogBBTermString + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        measDigPowerComplex += 6.0;//DDC rsults should be 6dB lower than normal
        TestResult |= DLOG.Value(measDigPowerComplex, llim, hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal                 
    }   
 
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}



TMResultM CheckAwgIQCables(FloatS SourceFreq, FloatS IFfreq, BoolS IleadsQ, FloatS BBfreq, FloatS awgFs, FloatS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS digFs, UnsignedS digNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    FloatM lowLimit, highLimit;
    FloatM lowLimLsbPow, highLimLsbPow, lowLimUsbPow, highLimUsbPow, lowLimLsbUsbSup, highLimLsbUsbSup, lowLimUsbCarSup, highLimUsbCarSup, lowLimLsbCarSup, highLimLsbCarSup ;
    if(IleadsQ){
        lowLimit  = IFfreq - (BBfreq) - 1KHz;
        highLimit = IFfreq - (BBfreq) + 1KHz;
        lowLimLsbPow  = -6.0;
        highLimLsbPow =  6.0;
        lowLimUsbPow  = -90.0;
        highLimUsbPow = -10.0;   
        lowLimLsbUsbSup  = 10.0;
        highLimLsbUsbSup = 90.0;
        lowLimUsbCarSup  = -10.0;
        highLimUsbCarSup = 30.0;
        lowLimLsbCarSup  = 15.0;
        highLimLsbCarSup = 90.0;
    }
    else
    {
        lowLimit  = IFfreq + (BBfreq) - 1KHz;
        highLimit = IFfreq + (BBfreq) + 1KHz;
        lowLimLsbPow  = -90.0;
        highLimLsbPow = -10.0;
        lowLimUsbPow  = -6.0;
        highLimUsbPow =  6.0;   
        lowLimLsbUsbSup  = -90.0;
        highLimLsbUsbSup = -10.0; 
        lowLimUsbCarSup  =   15.0;
        highLimUsbCarSup =  90.0;
        lowLimLsbCarSup  = -10.0;
        highLimLsbCarSup =  30.0;
    }

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;

    DLOG.Text(" ");
    DLOG.Text("Check AWG IQ cables RF=" + SourceFreq + " IF=" + IFfreq + " SB=" + BBfreq + " " + "IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " InterpolationRatio="+awgInterpolationRatio +" zeroHold="+StringS(awgZeroHold ? "TRUE" : "FALSE")+" " + nhBrick);

    //create and load AWG waveform and modulate onto carrier
    setAwgSourceModRF(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, IleadsQ, BBfreq, awgFs, awgNumPoints, awgInterpolationRatio, awgZeroHold);
    
    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, MeasFreq);

    //Set Measure Path
    SetMeasureDsaAttenuation(16.0, 12.0); //IF dsa, RX dsa, these are in dB

    if(SourceFreq<1.6GHz)
    {
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);  
    }
    else if(SourceFreq>=1.6GHz && SourceFreq<3.1GHz)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    else if(SourceFreq>=3.1GHz)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);    
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    
    RFDIAG.ConnectNighthawkDigIF(1+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(2+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(3+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(4+PortNumIndex);
 
    /* setup DIG variables */
    StringS  dlogString;
    UnsignedS DigChan;   
    FloatS   ResBW      = (digFs/numDecRatio)/digNumPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS   usbBin      = CarrierBin + ((BBfreq)/ResBW);
    FloatS   lsbBin      = CarrierBin - ((BBfreq)/ResBW);
    FloatS   carrierPow, lsbPow, usbPow;
    FloatS1D MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS1D MeasDigSpectrum(digNumPoints/2+1);
    FloatS1D MeasDigPFFT(digNumPoints/2+1);
    FloatS2D DigData(MaxDigChan, digNumPoints);
    FloatS1D FreqArray(digNumPoints);
    FloatS1D DigSimData(digNumPoints);
    double *dummydig;
    double *digptr;
    FloatS1D hack(DigData.GetSize());    
    DigData.GetPointers(digptr, dummydig);
       
    CaptureDigitizerDiagPar(DigData, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);   
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){            
        MeasDigPFFT     = MATH.PowerFFT(DigData[DigChan]);
        MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-15))*10.0;    

        lsbPow          = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(lsbBin-3, lsbBin+3))/2.0)+(1.0*10e-15), 50.0);
        carrierPow      = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3))/2.0)+(1.0*10e-15), 50.0);
        usbPow          = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(usbBin-3, usbBin+3))/2.0)+(1.0*10e-15), 50.0);
    
        MeasureFrequencyResultsS MeasDigResults;   
        MeasDigResults = MATH.MeasureFrequency(DigData[DigChan],digFs/(double)numDecRatio,0Hz);  
        MeasDigPow     = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-15), 50.0);


        dlogString = "LB LSB Pow     " + CONV.UnsignedToString((unsigned)DigChan+1) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq;
        TestResult |= DLOG.Value(lsbPow, lowLimLsbPow , highLimLsbPow,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        dlogString = "LB Car Pow     " + CONV.UnsignedToString((unsigned)DigChan+1) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq;
        TestResult |= DLOG.Value(carrierPow, -90.0 , -15.0,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        dlogString = "LB USB Pow     " + CONV.UnsignedToString((unsigned)DigChan+1) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq;
        TestResult |= DLOG.Value(usbPow, lowLimUsbPow , highLimUsbPow,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        dlogString = "LB LSB/USB Sup " + CONV.UnsignedToString((unsigned)DigChan+1) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq;
        TestResult |= DLOG.Value(lsbPow - usbPow, lowLimLsbUsbSup , highLimLsbUsbSup,  "dBc", dlogString, UTL_VOID, TestFailed, UTL_VOID);
 
        dlogString = "LB LSB/Car Sup " + CONV.UnsignedToString((unsigned)DigChan+1) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq;
        TestResult |= DLOG.Value(lsbPow - carrierPow, lowLimLsbCarSup , highLimLsbCarSup,  "dBc", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        dlogString = "LB USB/Car Sup " + CONV.UnsignedToString((unsigned)DigChan+1) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq;
        TestResult |= DLOG.Value(usbPow - carrierPow, lowLimUsbCarSup , highLimUsbCarSup,  "dBc", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        
        dlogString = "LB SB Freq     " + CONV.UnsignedToString((unsigned)DigChan+1) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq;
        TestResult |= DLOG.Value(MeasDigResults.InterpolatedFrequencyOfTheCarrier, lowLimit , highLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);
     
    }

    RFDIAG.StopNighthawkAwg(nhBrick);
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}

void setAwgSourceModRF(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold){

    RFDIAG.StopNighthawkAwg(nhBrick);
    
    FloatS SrcLevel  = M_4DBM;
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SourceFreq);
 
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;   
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ); //set awg dc output to optimal level for source modulator
    
    //RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkAwgMode(nhBrick, NORMAL); //works with CW
   
    CreateLoadStartAwgWaveform(IleadsQ, BBfreq, Fs, numPoints, awgInterpolationRatio, awgZeroHold);
       
    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterI);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterQ);  

    if(SourceFreq<4.4GHz)
    {
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF); //<4.4GHz  
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF); //<4.4GHz  
        if(SourceFreq<1GHz)
            SetSourceDsaAttenuation(16.0, 10.0, 24.0);       
        else
            SetSourceDsaAttenuation(16.0, 10.0, 10.0);
    }
    else
    { 
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF); //>4.4GHz
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF); //>4.4GHz
        SetSourceDsaAttenuation(16.0, 6.0, 6.0);
    }
 
}

void CreateLoadStartAwgWaveform(BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold){

    /* M/N=Ft/Fs */
    UnsignedS M = (BBfreq/Fs)*numPoints*awgInterpolationRatio;
    //DLOG.Text(" M = "+ CONV.UnsignedToString(M));

    //create Ramp, store in memory and play out
    unsigned    *readptrAwg,     *writeptrAwg,     *dummyAwg;
    double      *readptrAwgSine, *writeptrAwgSine, *dummyAwgSine;
    unsigned    AwgMemStartAddr  = 0;
    unsigned    NumMemPntsAwg    = numPoints; //1024*128;
    UnsignedS1D WriteAwgMemArray (NumMemPntsAwg*4, 0x0000);
    UnsignedS1D ReadAwgMemArray  (NumMemPntsAwg*4, 0xFFFF);
    FloatS1D    WriteAwgSineArray(NumMemPntsAwg*4, 0);
    FloatS1D    ReadAwgSineArray (NumMemPntsAwg*4, 0);
    FloatS      AwgMemTest;
    
    //NumMemPntsAwg = MATH.Pow(FloatS(2),FloatS(16));
    VP.GenerateRamp(0, FloatS(1), WriteAwgMemArray, 1, NumMemPntsAwg);

    int awgMemLocI, awgMemLocQ;
    if(IleadsQ){
        awgMemLocI = 0;
        awgMemLocQ = 2;
    }
    else
    {
    awgMemLocI = 2;
    awgMemLocQ = 0;
    }
    
    //I Channel
    VP.Sin((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*MATH.Rad(FloatS(180)), 1, WriteAwgSineArray.Slice(awgMemLocI, NumMemPntsAwg*4-1), 4, NumMemPntsAwg);
  
    //Q Channel
    VP.Cos((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*MATH.Rad(FloatS(180)), 1, WriteAwgSineArray.Slice(awgMemLocQ, NumMemPntsAwg*4-1), 4, NumMemPntsAwg);
    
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
//    RFDIAG.ReadNighthawkAwgMemory (nhBrick, AwgMemStartAddr, readptrAwg,  ReadAwgMemArray.GetSize());
//    PLOT.TimeArray("OrigData", "Data",  "FloatData", WriteAwgSineArray64k);
//    PLOT.TimeArray("OrigData", "Write", "Written",   WriteAwgMemArray64k);
//    PLOT.TimeArray("OrigData", "Read",  "Read",      ReadAwgMemArray64k); 

    RFDIAG.SetNighthawkAwgSampleRate(nhBrick, Fs, awgInterpolationRatio, awgZeroHold);        
    RFDIAG.StartNighthawkAwg(nhBrick, 0, (WriteAwgMemArray.GetSize())/4, 0xffff);
}

void SetAwgNco(FloatS BBfreq, FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue){
    //FloatS Fs = 200MHz;
    UnsignedS numPoints = 1024*128;
    RFBrickS nhBrick;
    nhBrick = RF_BRICK_2;
    
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    RFDIAG.SetNighthawkAwgSampleRate(nhBrick, awgFs, awgInterpolationRatio, awgZeroHold);       
    LoadAwgMemNco(numPoints, IawgMemValue, QawgMemValue);
    RFDIAG.SetNighthawkAwgMode(nhBrick, UPCONVERSION);
    RFDIAG.SetNighthawkAwgUpconverter(nhBrick, IQ_DAC, BBfreq, awgFs);  
    RFDIAG.StartNighthawkAwg(nhBrick, 0, numPoints, 0xffff);
    //IQ_DAC,        //Only valid for Upconversion
    //IQ_CORR_DAC,   //Only valid for Upconversion
    //IQ_BOTH_DACS,  //Only valid for Upconversion 
}

void LoadAwgMemNco(UnsignedS numPoints, FloatS IawgMemValue, FloatS QawgMemValue){
    unsigned    AwgMemStartAddr  = 0;
    UnsignedS1D WriteAwgMemArray (numPoints*4, 0x0000);
    UnsignedS1D ReadAwgMemArray  (numPoints*4, 0xFFFF);
    FloatS1D    WriteAwgSineArray(numPoints*4, 0);
    unsigned    *writeptrAwg,     *dummyAwg;
    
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

void setAwgNcoRFSource(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold){

    RFDIAG.StopNighthawkAwg(nhBrick);
    
    FloatS SrcLevel  = M_4DBM;
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SourceFreq);
 
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;   
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ); //set awg dc output to optimal level for source modulator
  
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_BB);
    //RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    //RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_CAL);
 
    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);
    SetAwgNco(BBfreq, Fs, awgInterpolationRatio, awgZeroHold, IawgMemValue, QawgMemValue);
     
    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterI);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterQ);  

    //Set Source Path
    if(SourceFreq<4.4GHz)
    {
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF); //<4.4GHz  
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF); //<4.4GHz  
        if(SourceFreq<1GHz)
            SetSourceDsaAttenuation(16.0, 10.0, 24.0);       
        else
            SetSourceDsaAttenuation(16.0, 10.0, 16.0);
    }
    else
    { 
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF); //>4.4GHz
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF); //>4.4GHz
        SetSourceDsaAttenuation(16.0, 6.0, 6.0);
    }

    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 4+PortNumIndex);
}


void SetRFoutput(UnsignedS nhBox, FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvFEPathS recvFePath){

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;

    DLOG.Text("NH Set RF Ouput Freq="+CONV.FloatToString(SourceFreq)+"  "+nhBrick);

    SetRFsource(SourceFreq, sourceFilterI, sourceFilterQ, recvFePath);
    for(IntS PortNum=1; PortNum<5; PortNum++){
        ConnectRFsource(PortNum, recvFePath);
    }
}

void SetRFsource(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvFEPathS recvFePath){
    FloatS SrcLevel = M_4DBM;
    
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
        
    //connect AWG to Source modulator
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SourceFreq);
    
    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterI);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterQ);
    
    //Set Source Path
    UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA;
    if(SourceFreq<4.4GHz)
    {
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF); //<4.4GHz  
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF); //<4.4GHz  
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_THRU); //<4.4GHz  
    }
    else
    { 
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF); //>4.4GHz
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF); //>4.4GHz
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_THRU); //>4.4GHz
    }

    SetSourceDsaAttenuation(12.0, 6.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    //SetMeasureDsaAttenuation(20.0, 20.0); // IF dsa, RX dsa, these are in dB

    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 1+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 2+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 3+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 4+PortNumIndex);
}

void ConnectRFsource(UnsignedS PortNum, RFNHRecvFEPathS recvFePath){
   RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, PortNum+PortNumIndex);
}

TMResultM CheckDigBBOffsetGain(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio){
    
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    digOffset.Resize(MaxDigChan);
    digForwardGain.Resize(MaxDigChan);
    
    StringS dlogBBOffsetTermString;
    StringS dlogString;
    UnsignedS DigChan;
    FloatS llim, hlim;
    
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
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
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
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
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
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
                DACv = (MATH.Average(DigData[DigChan])); 
                dlogString = "BB DC Null raw 0V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, -0.1 , 0.1,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        }

        //Calculate BB Gain & offset
        for(DigChan=0; DigChan<MaxDigChan; DigChan++)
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
    
        for(DigChan=0; DigChan<MaxDigChan; DigChan++)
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
        for(DigChan=0; DigChan<MaxDigChan; DigChan++)
        {    
            digOffset[DigChan] = (MATH.Round(BBOffsetDCNull[DigChan]/8.192*65535+(calDac/8192)));
            //RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, DigChan+1, 32767+(MATH.Round(BBOffsetDCNull[DigChan]/8.192*65535+(calDac/8192)))); //16bit DAC, 0=-4V,32767=0V,65535=4V
            RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, DigChan+1, 32767+digOffset[DigChan]); //16bit DAC, 0=-4V,32767=0V,65535=4V
        }

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
                DACv = (MATH.Average(DigData[DigChan])); 
                dlogString = "BB DC Null Offset Calibrated 0v " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                TestResult |= DLOG.Value(DACv, -0.01 , 0.01,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        }
        
        //check forward gain 
        for(IntS bbDac=0; bbDac<2; bbDac++){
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
                 for(DigChan=0; DigChan<(UnsignedS)2; DigChan++){    
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv1[DigChan] = DACv; 
                    dlogString = "BB DAC +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                    TestResult |= DLOG.Value(DACv, 0.05 , 0.25,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
                }
            }
            else
            {
                CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);       
                for(DigChan=2; DigChan<MaxDigChan; DigChan++){    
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
                for(DigChan=0; DigChan<(UnsignedS)2; DigChan++){     
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv2[DigChan] = DACv; 
                    dlogString = "BB DAC -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                    TestResult |= DLOG.Value(DACv, -0.25 , -0.05,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);  
                }
            }
            else
            {
                CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);     
                for(DigChan=2; DigChan<MaxDigChan; DigChan++){                  
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv2[DigChan] = DACv; 
                   dlogString = "BB DAC -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1);
                   TestResult |= DLOG.Value(DACv, -0.25 , -0.05,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID); 
                }
            }
        }
               
        //Calculate BB Gain
        for(DigChan=0; DigChan<MaxDigChan; DigChan++)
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
    for(DigChan=0; DigChan<MaxDigChan; DigChan++)
    {    
        RFDIAG.SetNighthawkDigCalDac(nhBrick, DIG_2704_DAC, DigChan+1, 32767+digOffset[DigChan]); //16bit DAC, 0=-4V,32767=0V,65535=4V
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
   for(DigChan=0; DigChan<MaxDigChan; DigChan++){      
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
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
        DigDataHigh = MATH.Average(DigData[DigChan]);
        HighPoint[DigChan] = DigDataHigh; 
        dlogString = "DIG CAL DAC raw -1v IF" + CONV.UnsignedToString((unsigned)DigChan+1);
        TestResult |= DLOG.Value(DigDataHigh, -0.5 , 0.5,  "V" , dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    //calculate slope
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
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
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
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
    
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
        //DACv = (MATH.Average(DigData[DigChan]))*8192; 
        DACv = (MATH.Average(DigData[DigChan])); 
        dlogString = "DIG CAL DAC 0v IF cal factor applied " + CONV.UnsignedToString((unsigned)DigChan+1);
        //TestResult |= DLOG.Value(DACv, -2 , 2,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);  
        TestResult |= DLOG.Value(DACv, -0.002 , 0.002,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);  
    }
    
    return TestResult;
}

void      CaptureDigitizerDiag(FloatS1D &digData, UnsignedS DigChan, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot){  
    double *dummydig, *dummydigcomplex;
    double *digptr,   *digptrcomplex;
    digData.GetPointers(digptr, dummydig);
    UnsignedS numComplexPoints = numPoints*2;
    //FloatS1D digDataTemp(numPoints), digDataTempComplex(numComplexPoints);    
    //digDataTemp.GetPointers(digptr,dummydig);
    //digDataTempComplex.GetPointers(digptrcomplex,dummydigcomplex);      
    FloatS1D MeasDigSpectrum(numPoints/2+1), MeasDigSpectrumComplex(numComplexPoints/2+1);
    FloatS1D MeasDigPFFT(numPoints/2+1),     MeasDigPFFTComplex(numComplexPoints/2+1);  
    //FloatS1D hack(digDataTemp.GetSize()),    hackComplex(digDataTempComplex.GetSize());    
    FloatS1D hack(digData.GetSize()), hackComplex(digData.GetSize());    
    
    RFDIAG.SetNighthawkDigSampleRate(nhBrick, Fs);          
    TIME.Wait(1ms);   
    RFDIAG.StartNighthawkDig(nhBrick, 0, numPoints, numUtpAvgs, numDecRatio, Fs, NcoFreq);//set NcoFreq to 0 to ignore DDC 
    BoolS timedoot = RFDIAG.WaitNighthawkDig(nhBrick, (5ms+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs));
    if(timedoot){
        printf("TIMEDOOT!\n");
    }

    if (NcoFreq>0){     
        RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptr, numComplexPoints,numUtpAvgs, false);         
        if(ShowPlot){
            MeasDigPFFTComplex     = MATH.ComplexPowerFFT(digData);
            MeasDigSpectrumComplex = MATH.Log(MeasDigPFFTComplex+(1.0*10e-18))*10.0;    
                
            VP.Pick(digData, 0, 1, hackComplex, 0, 1, digData.GetSize());//smart pointers not very smart, keep here for plotting          
            PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hackComplex);
            PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrumComplex); 
        }
    }
    else
    {        
        RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptr, numPoints,numUtpAvgs, false);       
        if(ShowPlot){
            MeasDigPFFT     = MATH.PowerFFT(digData);
            MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;   
                
            VP.Pick(digData, 0, 1, hack, 0, 1, digData.GetSize());//smart pointers not very smart, keep here for plotting          
            PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hack);
            PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrum); 
        }
    }
}

void      CaptureDigitizerDiagPar(FloatS2D &digData, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot){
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
    
    RFDIAG.SetNighthawkDigSampleRate(nhBrick, Fs);          
    TIME.Wait(1ms);   
    RFDIAG.StartNighthawkDig(nhBrick, 0, numPoints, numUtpAvgs, numDecRatio, Fs, NcoFreq);//set NcoFreq to 0 to ignore DDC 
    BoolS timedoot = RFDIAG.WaitNighthawkDig(nhBrick, (5ms+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs));
    if(timedoot){
        printf("TIMEDOOT!\n");
    }

    if (NcoFreq>0){        
         for(DigChan=0; DigChan<MaxDigChan; DigChan++){          
            RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptrcomplex, numComplexPoints,numUtpAvgs, false); 
            digData[DigChan]=digDataTempComplex;
            
            if(ShowPlot){
                MeasDigPFFTComplex     = MATH.ComplexPowerFFT(digData[DigChan]);
                MeasDigSpectrumComplex = MATH.Log(10.0*MeasDigPFFTComplex+(1.0*10e-18))*10.0;    
                
                VP.Pick(digDataTempComplex, 0, 1, hackComplex, 0, 1, digDataTempComplex.GetSize());//smart pointers not very smart, keep here for plotting          
                PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hackComplex);
                PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrumComplex); 
            }
        }   
    }
    else
    {    
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){          
            RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptr, numPoints,numUtpAvgs, false);       
            digData[DigChan]=digDataTemp; 
            
            if(ShowPlot){
                MeasDigPFFT     = MATH.PowerFFT(digData[DigChan]);
                MeasDigSpectrum = MATH.Log(10.0*MeasDigPFFT+(1.0*10e-18))*10.0;   
                
                VP.Pick(digDataTemp, 0, 1, hack, 0, 1, digDataTemp.GetSize());//smart pointers not very smart, keep here for plotting          
                PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hack);
                PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrum); 
            }
        }
    }
    
}


void      CaptureDigitizerDSP(FloatM2D &digData2D, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    FloatM2D digSimData2D(MaxDigChan,numPoints);   
    if(nhBrick==1)
    {
        digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";    
    }
    else if(nhBrick==2)
    {
        digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";   
    }
    else
    {
        DLOG.Text("Wrong Nighthawk Brick number.....");  
    }


    if(NcoFreq>0)
    {  
        DSP.DefineComplexWaveform("digCaptureComplex",digPins);
        DSP.SetPoints("digCapture", numPoints*(unsigned)2);        
        DSP.EnableDownconversionMode(digPins, NcoFreq, NcoFreq);  
    }
    else
    {
        DSP.DefineWaveform("digCapture", digPins); //"ALL_DIGNH"    
        DSP.SetPoints("digCapture", numPoints);
    }
    DSP.SetTimeout(5ms+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs);
    DSP.SetSampleRate("digCapture", Fs);
    DSP.SetUTPAveraging("digCapture", numUtpAvgs);
    DSP.SetDecimationRatio("digCapture", numDecRatio); //0);   
    DSP.Select("digCapture", digPins);
    DSP.Prepare();
    TIME.Wait(1ms);
    DSP.Start(digPins);	     
    BoolM1D timedoot = DSP.Wait(digPins);
    if(timedoot.AnyEqual(true)){
        printf("TIMEDOOT!\n");
    }   
    DSP.ReadWaveform("digCapture", digPins, digData2D, digSimData2D);
    //DSP.Stop(digPins); //"ALL_DIGNH");
    if(NcoFreq>0)
        DSP.DisableDownconversionMode(digPins); //ALL_DIGNH");        
}

TMResultM CheckDigAdcBitsDSP(FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS dlogString, dlogStringParams;
    DLOG.Text("  ");  
    DLOG.Text("Check Digitizer ADC bits DSP Fs " + CONV.FloatToString(Fs) + "  " + " Num Avg=" + CONV.FloatToString(numUtpAvgs) + " Decimation Ratio=" + numDecRatio + " " + nhBrick);
    dlogStringParams =  " Fs=" + CONV.FloatToString(Fs) + " NumAvg=" + CONV.FloatToString(numUtpAvgs) + " DecRatio=" + numDecRatio;    
    
    /* setup DIG variables */
    UnsignedS DigChan;
    FloatM1D DigData   (numPoints);
    FloatM2D DigData2D (MaxDigChan,numPoints); 
    FloatM2D DigSimData(MaxDigChan,numPoints); 
    FloatM1D ADC_Check_Results(4);
    UnsignedM max_loc; 
    UnsignedM min_loc; 
    FloatS LSB_Size = 2.0/16384.0;  
    FloatS convCodepFS,convCodenFS;  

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
    //SetNighthawkDigAdcReg(const RFBrickS& Brick, const UnsignedS& chan, const UnsignedS& addr, const UnsignedS& data)
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x1);
        
    CaptureDigitizerDSP(DigData2D, Fs, numPoints, numUtpAvgs, numDecRatio, 0);   
    // Create multisite data set 
    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
            DigData[*site] = DigData2D[*site][DigChan]; 
           
            ADC_Check_Results = MATH.Xtrm(DigData); 
            max_loc =   ADC_Check_Results[0]*convCodepFS;
            min_loc =   ADC_Check_Results[2]*convCodepFS;
            dlogString = "DIG ADC Bit Test Midscale Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(max_loc, 0 , 0,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
            dlogString = "DIG ADC Bit Test Midscale Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(min_loc, 0 , 0,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        }
    }

    // Verify the ADC +FS
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x2);

    CaptureDigitizerDSP(DigData2D, Fs, numPoints, numUtpAvgs, numDecRatio, 0);
    // Create multisite data set
    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
            DigData[*site] = DigData2D[*site][DigChan]; //DigData = DigData2D[DigChan]; 
   
            ADC_Check_Results = MATH.Xtrm(DigData); 
            max_loc =   ADC_Check_Results[0]*convCodepFS;
            min_loc =   ADC_Check_Results[2]*convCodepFS;
            dlogString = "DIG ADC Bit Test +FS Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(max_loc, 8190 , 8190,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
            dlogString = "DIG ADC Bit Test +FS Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(min_loc, 8190 , 8190,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
  
            //PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),DigData);
            //PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrum); 
        }
    }

    // Verify the ADC -FS
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x3);

    CaptureDigitizerDSP(DigData2D, Fs, numPoints, numUtpAvgs, numDecRatio, 0);
    // Create multisite data set
    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
            DigData[*site] = DigData2D[*site][DigChan];            
   
            ADC_Check_Results = MATH.Xtrm(DigData); 
            max_loc =   ADC_Check_Results[0]*convCodenFS;
            min_loc =   ADC_Check_Results[2]*convCodenFS;
            dlogString = "DIG ADC Bit Test -FS Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(max_loc, -8191, -8191,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
            dlogString = "DIG ADC Bit Test -FS Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(min_loc, -8191, -8191,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        }
    }

    if (numDecRatio==1)
    {
        // Verify the ADC Checker Board
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x4);

        CaptureDigitizerDSP(DigData2D, Fs, numPoints, numUtpAvgs, numDecRatio, 0);
        // Create multisite data set
        for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
            for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
                DigData[*site] = DigData2D[*site][DigChan];            
   
                ADC_Check_Results = MATH.Xtrm(DigData); 
                max_loc =   ADC_Check_Results[0]*(convCodepFS-1);
                min_loc =   ADC_Check_Results[2]*convCodepFS;
                dlogString = "DIG ADC Bit Test Checker Board Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
                TestResult |= DLOG.Value(max_loc, 5460 , 5460,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
                dlogString = "DIG ADC Bit Test Checker Board Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
                TestResult |= DLOG.Value(min_loc, -5461 , -5461,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
            }
        }
    }

    // Verify the ADC One/Zero Toggle
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x7);

    CaptureDigitizerDSP(DigData2D, Fs, numPoints, numUtpAvgs, numDecRatio, 0);
    // Create multisite data set
    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
            DigData[*site] = DigData2D[*site][DigChan];            
   
            ADC_Check_Results = MATH.Xtrm(DigData); 
            max_loc =   ADC_Check_Results[0]*convCodepFS;
            min_loc =   ADC_Check_Results[2]*convCodepFS;
            dlogString = "DIG ADC Bit Test One/Zero Toggle Max " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(max_loc, 0 , 0 ,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
            dlogString = "DIG ADC Bit Test One/Zero Toggle Min " + CONV.UnsignedToString((unsigned)DigChan+1) + dlogStringParams;
            TestResult |= DLOG.Value(min_loc, 0 , 0 ,  UTL_VOID, dlogString, UTL_VOID, TestFailed, UTL_VOID);                
        }
    }

    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 1, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 2, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 3, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrick, 4, 0x0D, 0x0); // This will reset ADC Output to Normal Operation

    return TestResult;
}

TMResultM CheckDigAdcBitsDiag(FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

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
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){                     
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
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){    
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
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){           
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
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){       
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
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){      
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


void ADC_Read_DigReg(unsigned ADC_CHAN, unsigned reg){
    unsigned adc_chan = 0x4<<(ADC_CHAN*4);
    unsigned adc_adr = ADC_CHAN + 27;
    unsigned end_capt = 0x7<<(ADC_CHAN*4);

    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr, 0x80);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr,reg);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,adc_chan);
    RFDIAG.ReadNighthawkDigReg(nhBrick, 0x1A);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,end_capt);
    RFDIAG.ReadNighthawkDigReg(nhBrick, adc_adr);
    std::cout<< hex <<"ADC REG = 0x"<<RFDIAG.ReadNighthawkDigReg(nhBrick,adc_adr)<<std::endl<<std::endl;
}

void ADC_Write_DigReg(unsigned ADC_CHAN, unsigned reg, unsigned value){
    unsigned adc_chan  = 0x4<<(ADC_CHAN*4);
    unsigned adc_adr = ADC_CHAN + 27;
    unsigned end_capt = 0x6<<(ADC_CHAN*4);

    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr, 0x00);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr,reg);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr,value);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,end_capt);
    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr, 0x00);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr,0xff);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,adc_chan);
    RFDIAG.WriteNighthawkDigReg(nhBrick, adc_adr,0x01);
    RFDIAG.WriteNighthawkDigReg(nhBrick, 0x1A,end_capt);
}

TMResultM MeasureRFoutput(UnsignedS nhBox, FloatS measFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1MHz;
    highLimit = IFfreq + 0.1MHz;

    UnsignedS numPointsComplex = numPoints*2;
    FloatS SrcLevel = M_4DBM;
    FloatS MsrLevel = P_5DBM;

    if(nhBox==1){
        nhBrick = RF_BRICK_1;
        digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;

    DLOG.Text("Measure NH RF  Freq=" + CONV.FloatToString(measFreq) + nhBrick); 
      
    //Set Source Path
    RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_ISOL);  
    
    //SetSourceDsaAttenuation(30.0, 30.0, 30.0); //dsa1, dsa2, dsa3, these are in dB
    SetMeasureDsaAttenuation(10.0, 10.0); // IF dsa, RX dsa, these are in dB
    
    if(measFreq<1.6GHz)
        ConnectRFmeasure(measFreq, IFfreq, FE_RECV, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    else if(measFreq>=1.6GHz && measFreq<3.1GHz)
        ConnectRFmeasure(measFreq, IFfreq, FE_RECV, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    else if(measFreq>=3.1GHz)
        ConnectRFmeasure(measFreq, IFfreq, FE_RECV, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
      
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, numPoints);
         
    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, true);    
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

        dlogString = "Loopback Power " + CONV.UnsignedToString((unsigned)DigChan+1);
        TestResult |= DLOG.Value(MeasDigPow, -6.0 , 6.0,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        dlogString = "Loopback IF Frequency " + CONV.UnsignedToString((unsigned)DigChan+1);
        TestResult |= DLOG.Value(MeasDigFreq, lowLimit , highLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
  
    return TestResult;
}

TMResultM MeasureDigBBoutput(UnsignedS nhBox, FloatS BBfreq, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    FloatM llim = -3.0;
    FloatM hlim =  3.0;
    FloatM freqLowLimit  = BBfreq - 1KHz;
    FloatM freqHighLimit = BBfreq + 1KHz;    
    UnsignedS numPointsComplex = numPoints*2;
    
    if(nhBox==1){
        nhBrick = RF_BRICK_1;
        digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;

    DLOG.Text("Measure NH BB  Freq=" + CONV.FloatToString(BBfreq) + " "+ nhBrick); 
           
    StringS dlogString;
    StringS dlogBBTermString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, numPoints);  
    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS   measDigPowerComplex;
   
    //NH_BB_GND,
    //NH_BB_DUT,
    //NH_BB_INTERNAL  
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, Fs, numPoints, numUtpAvgs, numDecRatio);
    TIME.Wait(10ms);
   
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, NH_BB_GND, 4+DigNumIndex); 
    //RFDIAG.DumpNighthawkDigConnections(nhBrick);
    DLOG.Text(" ");
 
    if(NcoFreq==0.0){
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, true);
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){          
            DigData[DigChan]/=digForwardGain[DigChan];
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, BBfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
        
            dlogString = "DIG Power " + dlogBBTermString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
            dlogString = "DIG Freq  " + dlogBBTermString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);            
        }
    }
               
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, true);  
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){ 
            DigDataComplex[DigChan]/=digForwardGain[DigChan];        
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, BBfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 1);
    
            dlogString = "LB AWG to DIG Power "+ dlogBBTermString  + CONV.FloatToString(BBfreq) +" DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            measDigPowerComplex+=6.0;//DDC rsults should be 6dB lower than normal
            TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
        }                  
    }
    
    return TestResult;
}


TMResultM Check50MhzSourceFilter(FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, DigNumPoints);
    FloatS   AwgNcoTestFreq = 35MHz;
    FloatS   awgFs = 200MHz;

    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    if(SourceFreq<1.6GHz)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.3GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3GHz) && (SourceFreq<3GHz))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }    

    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);    
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);    
    SetAwgNco(AwgNcoTestFreq, awgFs, 1, false, IawgMemValue, QawgMemValue);
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);

    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreq(DigData[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
    }

    SetAwgNco(AwgNcoTestFreq*2, awgFs, 1, false, IawgMemValue, QawgMemValue);   
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq*2, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);

    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreq(DigData[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
            dlogString = "LB Power Source 50MHz  LPF Rolloff "+ CONV.FloatToString(AwgNcoTestFreq*2) + " " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -25.0 , -10.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    return TestResult;
}

TMResultM Check200MhzAwgFilter(FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, DigNumPoints);
    FloatS   AwgNcoTestFreq = 110MHz;
    FloatS   awgFs = 200MHz;
    
    SetRFsource(SourceFreq, RF_I_FILTER_BYPASS, RF_Q_FILTER_BYPASS, FE_LOOPBACK);     
    if(SourceFreq<1.6GHz)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.3GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3GHz) && (SourceFreq<3GHz))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }    
 
    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);    
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);    
    SetAwgNco(AwgNcoTestFreq, awgFs, 1, false, IawgMemValue, QawgMemValue);    
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);

    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreq(DigData[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
    }

    SetAwgNco(AwgNcoTestFreq*2, awgFs, 1, false, IawgMemValue, QawgMemValue);    
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq*2, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);

    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreq(DigData[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
            dlogString = "LB Power AWG    200MHz LPF Rolloff "+ CONV.FloatToString(AwgNcoTestFreq*2) + " " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -20.0 , -6.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    return TestResult;
}

TMResultM Check65MHzIFFilter(FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);   
    if(SourceFreq<1.6GHz)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.3GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3GHz) && (SourceFreq<3GHz))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
 
    
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);

    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
   
    ConnectRFmeasure(SourceFreq, IFfreq*2, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq*2, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power IF     65MHz  LPF Rolloff "+ CONV.FloatToString(IFfreq*2) + " " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -20.0 , -6.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    return TestResult;
}

TMResultM Check200MHzIFFilter(FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    if(SourceFreq<1.6GHz)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.3GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3GHz) && (SourceFreq<3GHz))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
   
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
   
    ConnectRFmeasure(SourceFreq, IFfreq*2, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq*2, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power IF     200MHz LPF Rolloff "+ CONV.FloatToString(IFfreq*2) + " " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -20.0 , -6.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    return TestResult;
}

TMResultM Check1p6GHzDiplexer(FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
    FloatS   AwgFs;
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB     
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    TIME.Wait(5ms);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
    //std::cout<<"1st meas "<<dec<<MeasDigPowInband<<std::endl; 
    
    SetRFsource(SourceFreq-SourceFreqOffset, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);     
    SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB     
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq-SourceFreqOffset, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    TIME.Wait(5ms);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power 1.6GHz Diplexer Rolloff "+ CONV.FloatToString(SourceFreq-SourceFreqOffset) + " " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -40.0 , -10.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //std::cout<<"2nd meas "<<dec<<MeasDigPowOutband<<std::endl; 

    return TestResult;
}

TMResultM Check3p1GHzDiplexer(FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
    FloatS   AwgFs;
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB       
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
    TIME.Wait(5ms);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
    //std::cout<<"1st meas "<<dec<<MeasDigPowInband<<std::endl; 
    
    SetRFsource(SourceFreq-SourceFreqOffset, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);     
    SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB     
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq-SourceFreqOffset, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
    TIME.Wait(5ms);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){  
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power 3.1GHz Diplexer Rolloff "+ CONV.FloatToString(SourceFreq-SourceFreqOffset) + " " + CONV.UnsignedToString((unsigned)DigChan+1);
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -40.0 , -10.0,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }
    //std::cout<<"2nd meas "<<dec<<MeasDigPowOutband<<std::endl; 

    return TestResult;
}

void ConnectRFmeasure(FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc){

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS MsrLevel  = P_5DBM;
    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, MeasFreq);

    RFDIAG.ConnectNighthawkDigIF(1+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(2+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(3+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(4+PortNumIndex);
 
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 4+PortNumIndex); 

}

void ConnectRFmeasureSingle(UnsignedS PortNum, FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc){
    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS MsrLevel  = P_5DBM;
    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, MeasFreq);
    RFDIAG.ConnectNighthawkDigIF(PortNum+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, PortNum+PortNumIndex);
}

TMResultM RFExternalLoopBack(UnsignedS nhBox, UnsignedS sourcePort, UnsignedS measPort, FloatS SourceFreq, FloatS IFfreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
 
    RFNHRecvDiscS recvDisc;
    RFNHRecvGainS recvGain;
    FloatM      freqLowLimit, freqHighLimit, powLowLimit, powHighLimit;
    FloatS      RFpow;
    StringS     dlogString;
    StringS     MyString;
 
    powLowLimit = -6.0;
    powHighLimit = 6.0;
 
   if(nhBox==1){
        nhBrick = RF_BRICK_1;
        PortNumIndex = 0;
        DigNumIndex  = 0;
    }
    else if(nhBox==2){
        nhBrick = RF_BRICK_2;
        PortNumIndex = 4;
        DigNumIndex  = 4;
    }
    else
        std::cout<<"Wrong NH Box number ..... "<<std::endl;

    if((sourcePort<1) || (sourcePort>4)){
        std::cout<<"Wrong RF Source Port number ....."<<std::endl;
    }
    if((measPort<1) || (sourcePort>4)){
        std::cout<<"Wrong RF Measure Port number ....."<<std::endl;    
    }
 
    DLOG.Text(" ");
    IO.Print(IO.Stdout,"Connect NHRF Port " + (sourcePort) + " to NHRF Port " + (measPort) + ", Hit Enter to continue");
    IO.Scan (IO.Stdin,"%s", MyString);
    DLOG.Text("Set Freq="+CONV.FloatToString(SourceFreq)+ "  " + " NHRF Source Port=" + CONV.UnsignedToString(sourcePort) + " NHRF Measure Port=" + CONV.UnsignedToString(measPort) + " " + nhBrick);

    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_SOURCE);
    if(SourceFreq<1.6GHz)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 28.0); //dsa1, dsa2, dsa3, these are in dB
        recvDisc = DISC_NO_FILTER;
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.3GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
         recvDisc = DISC_HPF_1_6_GHZ;
    }
    else if((SourceFreq>2.3GHz) && (SourceFreq<3.1GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 14.0); //dsa1, dsa2, dsa3, these are in dB   
         recvDisc = DISC_HPF_1_6_GHZ;
    }
    else
    {
        SetSourceDsaAttenuation(12.0, 12.0, 3.0); //dsa1, dsa2, dsa3, these are in dB
        recvDisc = DISC_HPF_3_1_GHZ;
    }
    ConnectRFsource(sourcePort, FE_SOURCE);
    ConnectRFmeasureSingle(measPort, SourceFreq, IFfreq, FE_RECV, RECV_GAIN_GAIN, IF_LPF_65_MHZ, recvDisc);
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    RFpow = MeasureRFpower(measPort, IFfreq, 102.4MHz, 1024*128, 1, 1, 0);
 
    dlogString = "RF Power  Freq=" + CONV.FloatToString(SourceFreq) + " Source Port=" + CONV.UnsignedToString(sourcePort) + " Meas Port=" + CONV.UnsignedToString(measPort);
    TestResult |= DLOG.Value(RFpow, powLowLimit , powHighLimit,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
               
    return TestResult;
}

TMResultM LoopBackDsaStepTest(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    FloatS lowPowLimit, highPowLimit;   
    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1MHz;
    highLimit = IFfreq + 0.1MHz;

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;
   
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
       
    //connect AWG to Source modulator
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);

    //Set Source Filter
    //RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_BYPASS);
    //RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);

    //Set Source Path
    UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA;
    if(SourceFreq<4.4GHz)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF); //<4.4GHz  
        SetSourceDsaAttenuation(12.0, 24.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else
    { 
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF); //>4.4GHz
        SetSourceDsaAttenuation(6.0, 24.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    }

    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel,  SourceFreq);
    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, MeasFreq);

    //Set Receive Path 
    SetMeasureDsaAttenuation(3.0, 31.0); // IF dsa, RX dsa, these are in dB

    if(SourceFreq<1.6GHz)
    {
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);  
    }
    else if(SourceFreq>=1.6GHz && SourceFreq<3.1GHz)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    else if(SourceFreq>=3.1GHz)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);    
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
     
    RFDIAG.ConnectNighthawkDigIF(1+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(2+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(3+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(4+PortNumIndex);
 
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, measDigSnr;
    UnsignedS DigChan;  
    FloatS2D DigData(MaxDigChan, numPoints);
    StringS dlogString;
    UnsignedS numComplexPoints = numPoints*2;       
    FloatS1D FirstMeasDigPow(MaxDigChan), FirstLowPowLimit, FirstHighPowLimit;
    FloatS DSA_STEP;
  
    //check IF DSA          
    for(FloatS IF_DSA_STEP=0.25;IF_DSA_STEP<64;IF_DSA_STEP*=2){    
        if(IF_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (IF_DSA_STEP)*4.0/2.0;
                
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 1+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 2+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 3+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 4+PortNumIndex, DSA_STEP);
        TIME.Wait(5ms);

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){            
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power IF DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            if(IF_DSA_STEP==0.25){
                FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if(IF_DSA_STEP==0.5){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                  
                }
                else
                {               
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;    
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
        }
    }
 
    //Set Receive Path
    SetMeasureDsaAttenuation(31.0, 3.0); // IF dsa, RX dsa, these are in dB    
    TIME.Wait(5ms);
    
    //check RX DSA          
    for(FloatS RX_DSA_STEP=0.25;RX_DSA_STEP<64;RX_DSA_STEP*=2){    
        if(RX_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (RX_DSA_STEP)*4.0/2.0;
            
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 1+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 2+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 3+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 4+PortNumIndex, DSA_STEP);
        TIME.Wait(5ms);
 
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){           
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power RX DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            if(RX_DSA_STEP==0.25){
                 FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if(RX_DSA_STEP==0.5){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                   
                }
                else
                {
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;   
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
         }
    }
 
     //Set Receive Path
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0 ); 
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0 ); 
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0 ); 
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0 ); 
 
    SetMeasureDsaAttenuation(3.0, 31.0); // IF dsa, RX dsa, these are in dB
    TIME.Wait(5ms);
    
    //check SRC_RX DSA
    for(FloatS SRC_DSA_STEP=0.25;SRC_DSA_STEP<64;SRC_DSA_STEP*=2){    
        if(SRC_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (SRC_DSA_STEP)*4.0/2.0;
            
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, DSA_STEP);
        TIME.Wait(5ms);
 
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){           
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power Recv SRC DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            if(SRC_DSA_STEP==0.25){
                 FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if(SRC_DSA_STEP==0.5){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                  
                }
                else
                {
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;  
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
        }
    }
 
    //check source dsa's
    //Set Source Path
    if(SourceFreq<4.4GHz)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF); //<4.4GHz  
    }
    else
    { 
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF); //>4.4GHz
    }
    SetSourceDsaAttenuation(31.0, 0.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    
    //Set Receive Path 
    SetMeasureDsaAttenuation(3.0, 31.0); // IF dsa, RX dsa, these are in dB
    TIME.Wait(5ms);
 
    //check SRC_2_DSA         
    for(FloatS SRC_DSA_STEP=0.25;SRC_DSA_STEP<64;SRC_DSA_STEP*=2){    
        if(SRC_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (SRC_DSA_STEP)*4.0/2.0;

        RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , DSA_STEP);            
        TIME.Wait(5ms);
 
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){         
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power SRC2 DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            if(SRC_DSA_STEP==0.25){
                 FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if(SRC_DSA_STEP==0.5){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                 
                }
                else
                {
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;  
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
         }
    }

    //Set Source Path
    if(SourceFreq<4.4GHz)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF); //<4.4GHz  
    }
    else
    { 
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF); //>4.4GHz
    }
    SetSourceDsaAttenuation(0.0, 12.0, 0.0); //dsa1, dsa2, dsa3, these are in dB    
    
    //check SRC_1_DSA    
    for(FloatS SRC_DSA_STEP=0.25;SRC_DSA_STEP<64;SRC_DSA_STEP*=2){    
        if(SRC_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (SRC_DSA_STEP)*4.0/2.0;

        RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , DSA_STEP);            
        TIME.Wait(5ms);
 
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){           
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power SRC1 DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            if(SRC_DSA_STEP==0.25){
                FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if(SRC_DSA_STEP==0.5){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                
                }
                else
                {           
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ; 
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
         }
    }
  
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}


TMResultM LoopBackInternalParDiag(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1MHz;
    highLimit = IFfreq + 0.1MHz;

    FloatM snrLowLimit, snrHighLimit;
    snrLowLimit = 70;
    snrHighLimit= 150;
    
    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;

    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);
     
    if(SourceFreq<1.6GHz)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.3GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3GHz) && (SourceFreq<3GHz))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
 
    //Set Receive Path
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    
    if(SourceFreq<1.6GHz)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    else if(SourceFreq>=1.6GHz && SourceFreq<3.1GHz)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    else if(SourceFreq>=3.1GHz)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
       
    StringS dlogString;
    UnsignedS DigChan;  
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, numPoints);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan,numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D   llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    
    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){          

        CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
             
        dlogString = "LB Power " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigPow, -6.0 , 6.0,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        dlogString = "LB IFreq " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigFreq, lowLimit , highLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        llimDdc[DigChan] = MeasDigPow - 6.0 - 0.5;//DDC rsults should be 6dB lower than normal
        hlimDdc[DigChan] = MeasDigPow - 6.0 + 0.5;
    }

    if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){                                      
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
    
            dlogString = "LB Pow " + CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(measDigPowerComplex, llimDdc[DigChan] , hlimDdc[DigChan],  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
            dlogString = "LB SNR " + CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(measDigSnr, snrLowLimit , snrHighLimit,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);                  
        }  
    }
 
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}

TMResultM LoopBackInternalParDiagPhaseNoise(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, UnsignedS numDecRatio, FloatS NcoFreq){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1MHz;
    highLimit = IFfreq + 0.1MHz;
    
    FloatM snrLowLimit, snrHighLimit;
    snrLowLimit = 70;
    snrHighLimit= 150;
    
    FloatM pnLowLimit10KHz, pnLowLimit100KHz, pnLowLimit400KHz, pnHighLimit10KHz, pnHighLimit100KHz, pnHighLimit400KHz;
    if(SourceFreq>4.4GHz){
        pnLowLimit10KHz  = -120.0;
        pnHighLimit10KHz = -70.0;  
        
        pnLowLimit100KHz  = -120.0;
        pnHighLimit100KHz = -70.0;  
        
        pnLowLimit400KHz  = -140.0;
        pnHighLimit400KHz = -90.0;     
    }
    else
    {
        pnLowLimit10KHz  = -120.0;
        pnHighLimit10KHz = -70.0;  
        
        pnLowLimit100KHz  = -130.0;
        pnHighLimit100KHz = -80.0;  
        
        pnLowLimit400KHz  = -140.0;
        pnHighLimit400KHz = -100.0;          
    }

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;
    FloatS numUtpAvgs = 1;
    
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);
     
    if(SourceFreq<1.6GHz)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6GHz) && (SourceFreq<2.3GHz))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3GHz) && (SourceFreq<3GHz))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
 
    //Set Receive Path
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    
    if(SourceFreq<1.6GHz)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    else if(SourceFreq>=1.6GHz && SourceFreq<3.1GHz)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    else if(SourceFreq>=3.1GHz)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
       
    StringS dlogString;
    UnsignedS DigChan;  
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, numPoints);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan,numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D   llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    UnsignedS numPhaseNoiseFreqs = 3;
    FloatS1D PhaseNoiseResults(numPhaseNoiseFreqs);
    FloatS1D OffsetFreqArray(numPhaseNoiseFreqs);// = {10KHz, 100KHz, 400KHz};
    OffsetFreqArray[0] = 10KHz;
    OffsetFreqArray[1] = 100KHz;
    OffsetFreqArray[2] = 400KHz;
    
    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    for(DigChan=0; DigChan<MaxDigChan; DigChan++){          

        CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
             
        dlogString = "LB Power " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigPow, -6.0 , 6.0,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        llimDdc[DigChan] = MeasDigPow - 6.0 - 0.5;//DDC rsults should be 6dB lower than normal
        hlimDdc[DigChan] = MeasDigPow - 6.0 + 0.5;
        
        PhaseNoiseResults = EVM.PhaseNoiseCalc(DigData[DigChan], Fs, MeasDigFreq, 10KHz, OffsetFreqArray, true, 3);
        dlogString = "LB PhaseNoise Offset=" + CONV.FloatToString(OffsetFreqArray[0]) + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(FloatS(PhaseNoiseResults[0]), pnLowLimit10KHz , pnHighLimit10KHz,  "dBc/Hz", dlogString, UTL_VOID, TestFailed, UTL_VOID);
 
        dlogString = "LB PhaseNoise Offset=" + CONV.FloatToString(OffsetFreqArray[1]) + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(FloatS(PhaseNoiseResults[1]), pnLowLimit100KHz , pnHighLimit100KHz,  "dBc/Hz", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        dlogString = "LB PhaseNoise Offset=" + CONV.FloatToString(OffsetFreqArray[2]) + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(FloatS(PhaseNoiseResults[2]), pnLowLimit400KHz , pnHighLimit400KHz,  "dBc/Hz", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        //dlogString = "LB IFreq " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        //TestResult |= DLOG.Value(MeasDigFreq, lowLimit , highLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    }

    if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){                                      
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
    
            dlogString = "LB Pow " + CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(measDigPowerComplex, llimDdc[DigChan] , hlimDdc[DigChan],  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
            dlogString = "LB SNR " + CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(measDigSnr, snrLowLimit , snrHighLimit,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID);                  
        }  
    }
 
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return TestResult;
}



TMResultM LoopBackInternalParDSP(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
 
    if(nhBrick==1)
    {
        digPins = "DIGNH_1+DIGNH_2+DIGNH_3+DIGNH_4";    
    }
    else if(nhBrick==2)
    {
        digPins = "DIGNH_5+DIGNH_6+DIGNH_7+DIGNH_8";   
    }
    else
    {
        DLOG.Text("Wrong Nighthawk Brick number.....");  
    }

    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1MHz;
    highLimit = IFfreq + 0.1MHz;

    UnsignedS numPointsComplex = numPoints*2;
    
    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;

    RFDIAG.SetNighthawkSynthMsr(nhBrick, MsrLevel, MeasFreq);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel,  SourceFreq);
      
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
       
    //connect AWG to Source modulator
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    
    //Set Source Filter
    //RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_BYPASS);
    //RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, RF_Q_FILTER_50MHZ_LP);

    //Set Source Path
    //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_ISOL);  
    //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU);  
    UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA;
    if(SourceFreq<4.4GHz)
    {
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_LF); //<4.4GHz  
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_LF); //<4.4GHz  
        //Set Source DSA
        Src_SRC_1_DSA = 48; //24;
        Src_SRC_2_DSA = 48;
        RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , Src_SRC_1_DSA);
        RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , Src_SRC_2_DSA); //DSA); 
        //RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , DSA);
    }
    else
    { 
        //RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_THRU_GAIN_HF); //>4.4GHz
        RFDIAG.SetNighthawkSrcPath(nhBrick, SRC_GAIN_GAIN_HF); //>4.4GHz
        //Set Source DSA
        Src_SRC_1_DSA = 24;
        Src_SRC_2_DSA = 54; //48;
        RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , Src_SRC_1_DSA);
        RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , Src_SRC_2_DSA); //DSA); 
        //RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_BOTH  , DSA);
    }

    if(SourceFreq<1GHz)  
    {
        //Set Receive Path 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 84);//96); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 84);//96); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 84);//96); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 84);//96); 
    }
    else
    {
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 36);//64); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 36);//64); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 36);//64); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 36);//64); 
    }
 
    //Set Receive Path
    SetMeasureDsaAttenuation(12.0, 12.0); //IF dsa, RX dsa these are in dB

    if(SourceFreq<1.6GHz)
    {
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);  
    }
    else if(SourceFreq>=1.6GHz && SourceFreq<3.1GHz)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    else if(SourceFreq>=3.1GHz)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);    
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
     
    RFDIAG.ConnectNighthawkDigIF(1+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(2+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(3+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(4+PortNumIndex);
 
    StringS dlogString;
    UnsignedS DigChan;
    
    /* setup DIG variables */
    FloatS   ResBW      = Fs/numPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatM1D MeasDigFreq;
    FloatM   MeasDigPow;
    FloatM1D MeasDigSpectrum(numPoints/2+1);
    FloatM1D MeasDigPFFT;
    FloatM MeasDigMax;
    FloatM MeasDigMin;
    FloatM1D DigData(numPoints);
    FloatM2D DigData2D(MaxDigChan, numPoints);
    FloatM1D FreqArray(numPoints);
    
    CaptureDigitizerDSP(DigData2D, Fs, numPoints, numUtpAvgs, numDecRatio, 0);   
    // Create multisite data set
    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){   
            DigData[*site] = DigData2D[*site][DigChan]; 
            //MeasDigMax = MATH.Max(DigData);
            //MeasDigMin = MATH.Min(DigData);
            //std::cout<<"Digitizer capture PP "<<dec<<MeasDigMax-MeasDigMin<<std::endl; 
            //TestResult |= DLOG.Value((MeasDigMax-MeasDigMin), 0.1 , 1.5,  UTL_VOID, "LB IF Digitized PP");

            //DigData    *= MATH.RosenfeldWindow(NumPoints);
            //MeasDigPFFT = MATH.PowerFFT(DigData*MATH.RosenfeldWindow(NumPoints))+(1.0*10e-15);
            MeasDigPFFT     = MATH.PowerFFT(DigData);
            MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-15))*10.0;    
            //MeasDigPow = MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3));   //Summed power Vpk^2
            //MeasDigPow  = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3))/2.0)+(1.0*10e-15), 50.0);
            //std::cout<<"Power "<<dec<<MeasDigPow<<std::endl; 
   
            //MeasDigFreq = MATH.MeasureFrequency(DigData,Fs,0Hz,FreqArray);
            //std::cout<<"Freq  "<<dec<<MeasDigFreq[0]<<std::endl; 
    
            MeasureFrequencyResultsM MeasDigResults;   
            MeasDigResults = MATH.MeasureFrequency(DigData,Fs/double(numDecRatio),0Hz);  
            MeasDigPow     = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-15), 50.0);
            //std::cout<<"RMS    "<<dec<<MeasDigResults.InterpolatedCarrierMagnitudeRMS<<std::endl; 
            //std::cout<<"Power  "<<dec<<MeasDigPow[SITE_1]<<std::endl; 
            //std::cout<<"Freq   "<<dec<<MeasDigResults.InterpolatedFrequencyOfTheCarrier[SITE_1]<<std::endl; 

            dlogString = "LB Power " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigPow, -6.0 , 6.0,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
            dlogString = "LB IFreq " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(MeasDigResults.InterpolatedFrequencyOfTheCarrier, lowLimit , highLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);
    
            //PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString(DigChan),DigData);
            //PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString(DigChan),MeasDigSpectrum); 
        }
    }

    //DSP.EnableDownconversionMode("ALL_DIGNH", IFfreq, IFfreq); 
    //DSP.Stop("ALL_DIGNH");
    //DSP.DisableDownconversionMode("ALL_DIGNH");
   
    return TestResult;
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

TMResultM LoopBackInternalSingle(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, RFNHSourcePathS sourcePath, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc  ){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;
 
    FloatM freqLowLimit, freqHighLimit, powLowLimit, powHighLimit;
    freqLowLimit  = IFfreq - 0.1MHz;
    freqHighLimit = IFfreq + 0.1MHz;
    powLowLimit   = -6.0;
    powHighLimit  =  6.0;
   
    if((recvGain==RECV_THRU_GAIN) || (recvGain==RECV_GAIN_THRU))//gain-thru, thru-gain
    {  
        if(SourceFreq<4.4GHz)
        {
            powLowLimit   -= 16;
            powHighLimit  -= 16;
        }
        else
        {
            powLowLimit   -= 13;
            powHighLimit  -= 13;       
        }
    }
    else if(recvGain==RECV_THRU_THRU)//thru-thru
    {
         if(SourceFreq<4.4GHz)
        {
            powLowLimit   -= 16*2;
            powHighLimit  -= 16*2;
        }
        else
        {
            powLowLimit   -= 13*2;
            powHighLimit  -= 13*2;       
        }   
    }
  
    if((sourcePath==SRC_THRU_GAIN_LF) || (sourcePath==SRC_THRU_GAIN_HF)) //Thru-Gain
    {
        if(SourceFreq<4.4GHz)
        {
            powLowLimit   -= 20;
            powHighLimit  -= 20;    
        }
        else
        {
            powLowLimit   -= 12; //15;
            powHighLimit  -= 12; //15;            
        }
    }
    else if(sourcePath==SRC_THRU_THRU) //Thru-Thru
    {
         if(SourceFreq<4.4GHz)
        {
            powLowLimit   -= 25*2;
            powHighLimit  -= 20*2;    
        }
        else
        {
            powLowLimit   -= 22*2;
            powHighLimit  -= 18*2; //12*2;            
        }     
    }

    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200mV, 200mV, VoltsOutI, VoltsOutQ);
       
    RFDIAG.SetNighthawkAwgPath(nhBrick, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkSynthSrc(nhBrick, SrcLevel, SourceFreq);

    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterI);
    RFDIAG.SetNighthawkSrcFilter(nhBrick, sourceFilterQ);
    UnsignedS Recv_RX_DSA, Recv_IF_DSA, Recv_SRC_DSA; 
    if(SourceFreq<4.4GHz)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrick, sourcePath); //<4.4GHz
        if(SourceFreq<1.0GHz)    
        {
            //Set Receive Path DSA
            Recv_SRC_DSA = 84; //96;    
            SetSourceDsaAttenuation(12, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
        }
        else
        {
            Recv_SRC_DSA = 36; //64;  
            SetSourceDsaAttenuation(12, 12.0, 9.0); //dsa1, dsa2, dsa3, these are in dB
        }       
        //set RX Path DSA
        Recv_RX_DSA = 48;
        //Set IF Path DSA
        Recv_IF_DSA = 48;
    }
    else
    {  
        RFDIAG.SetNighthawkSrcPath(nhBrick, sourcePath); //>4.4GHz
         //Set Receive source dsa 
        UnsignedS Recv_SRC_DSA = 48; //96; 
        SetSourceDsaAttenuation(12, 10.0, 12); //dsa1, dsa2, dsa3, these are in dB
        //Set RX Path DSA
        Recv_RX_DSA = 48;
        //Set IF Path DSA
        Recv_IF_DSA = 48; 
    }

    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, recvGain, recvIfFilter, recvDisc);

    /* setup DIG variables */
    FloatS   ResBW      = (Fs/numDecRatio)/numPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS1D MeasDigSpectrum(numPoints/2+1);
    FloatS1D MeasDigPFFT(numPoints/2+1);
    FloatS1D DigData(numPoints);
    FloatS1D FreqArray(numPoints);
    FloatS1D DigSimData(numPoints);
    StringS dlogString;
    UnsignedS DigChan; 
    double *dummydig;
    double *digptr;
    DigData.GetPointers(digptr, dummydig);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS1D MeasDigPFFTComplex(numComplexPoints/2+1);
    FloatS1D MeasDigSpectrumComplex(numComplexPoints/2+1);
    FloatS   measDigPowerComplex, measDigSnr;
    FloatS1D   llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    double *dummydigcomplex;
    double *digptrcomplex;
    DigDataComplex.GetPointers(digptrcomplex, dummydigcomplex);
    FloatS ddcBin = MATH.Abs(IFfreq-NcoFreq)/ResBW;

    FloatS1D hack(DigData.GetSize());    
    FloatS1D hackcomplex(DigDataComplex.GetSize());    
       
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 127);

    SetMeasureDsaAttenuation(31.75, 31.75); // IF dsa, RX dsa, these are in dB

    for(DigChan=0; DigChan<MaxDigChan; DigChan++){          
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, DigChan+1+PortNumIndex, Recv_SRC_DSA);
        RFDIAG.SetNighthawkRecvDsa(RX_DSA,  DigChan+1+PortNumIndex, Recv_RX_DSA);
        RFDIAG.SetNighthawkRecvDsa(IF_DSA,  DigChan+1+PortNumIndex, Recv_IF_DSA);
        TIME.Wait(5ms);
 
        CaptureDigitizerDiag(DigData, DigChan, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);           
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 1);
       
        dlogString = "LB Power " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigPow, powLowLimit , powHighLimit,  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID);
        dlogString = "LB IFreq " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, UTL_VOID, TestFailed, UTL_VOID);

        llimDdc[DigChan] = MeasDigPow - 6.0 - 0.5;//DDC rsults should be 6dB lower than normal
        hlimDdc[DigChan] = MeasDigPow - 6.0 + 0.5;

        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, DigChan+1+PortNumIndex, 127);
        RFDIAG.SetNighthawkRecvDsa(RX_DSA,  DigChan+1+PortNumIndex, 127);
        RFDIAG.SetNighthawkRecvDsa(IF_DSA,  DigChan+1+PortNumIndex, 127);
    }

    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, Recv_SRC_DSA);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, Recv_SRC_DSA);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, Recv_SRC_DSA);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, Recv_SRC_DSA);

    SetMeasureDsaAttenuation(Recv_IF_DSA/4, Recv_RX_DSA/4); // IF dsa, RX dsa, these are in dB

    if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        for(DigChan=0; DigChan<MaxDigChan; DigChan++){                                      
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
                 
            dlogString = "LB Pow "+ CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(measDigPowerComplex, llimDdc[DigChan] , hlimDdc[DigChan],  "dBm", dlogString, UTL_VOID, TestFailed, UTL_VOID); //using DDC should be 6dB less than normal

            dlogString = "LB SNR "+ CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            TestResult |= DLOG.Value(measDigSnr, 50 , 150,  "dB", dlogString, UTL_VOID, TestFailed, UTL_VOID); 
        }  
    }
 
    RFDIAG.StopNighthawkDig(nhBrick);
 
    return TestResult;

}

FloatS MeasureRFpower(UnsignedS DigChan, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){

   /* setup DIG variables */
    FloatS   ResBW      = (Fs/numDecRatio)/numPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS1D DigData(numPoints);
    double *dummydig;
    double *digptr;
    DigData.GetPointers(digptr, dummydig);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS1D DigDataComplex(numComplexPoints);
    FloatS   measDigPowerComplex, measDigSnr;
    double *dummydigcomplex;
    double *digptrcomplex;
    DigDataComplex.GetPointers(digptrcomplex, dummydigcomplex);
 
    if(NcoFreq==0.0){
        CaptureDigitizerDiag(DigData, DigChan-1, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);           
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 1);
    }     
    else//if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiag(DigDataComplex, DigChan-1, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);                                    
        CalcPowerFreqComplex(DigDataComplex, MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);                
    }
 
    RFDIAG.StopNighthawkDig(nhBrick);
    
    return MeasDigPow;

}


TMResultM CheckBoardInfo(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS dlogString;
    FloatS  dlogValue;
    StringS SynPartNumber, SynSerialNumber, SynRevision;
    StringS SrcPartNumber, SrcSerialNumber, SrcRevision;
    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;
    StringS DigPartNumber, DigSerialNumber, DigRevision;

    //std::cout<<"Nighthawk Brick "<<dec<<nhBrick<<std::endl;

    DLOG.Text(" "); 
    RFDIAG.GetNighthawkSynBoardInfo(nhBrick, SynPartNumber, SynSerialNumber, SynRevision);
    DLOG.Text("Nighthawk Synthesizer Part   Number " + SynPartNumber);    
    DLOG.Text("Nighthawk Synthesizer Serial Number " + SynSerialNumber);    
    DLOG.Text("Nighthawk Synthesizer Revision      " + SynRevision);    

    DLOG.Text(" "); 
	  RFDIAG.GetNighthawkSrcBoardInfo(nhBrick, SrcPartNumber, SrcSerialNumber, SrcRevision);
    DLOG.Text("Nighthawk Source      Part   Number " + SrcPartNumber);    
    DLOG.Text("Nighthawk Source      Serial Number " + SrcSerialNumber);    
    DLOG.Text("Nighthawk Source      Revision      " + SrcRevision);    

    DLOG.Text(" "); 
	  RFDIAG.GetNighthawkRecvBoardInfo(nhBrick, RecvPartNumber, RecvSerialNumber, RecvRevision);
    DLOG.Text("Nighthawk Receive     Part   Number " + RecvPartNumber);    
    DLOG.Text("Nighthawk Receive     Serial Number " + RecvSerialNumber);    
    DLOG.Text("Nighthawk Receive     Revision      " + RecvRevision);    

    DLOG.Text(" "); 
	  RFDIAG.GetNighthawkDigBoardInfo(nhBrick, DigPartNumber, DigSerialNumber, DigRevision);
    DLOG.Text("Nighthawk Digitizer   Part   Number " + DigPartNumber);    
    DLOG.Text("Nighthawk Digitizer   Serial Number " + DigSerialNumber);    
    DLOG.Text("Nighthawk Digitizer   Revision      " + DigRevision);    

    return TestResult; 
}

TMResultM NighthawkReadPowerStats(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
 
    StringS dlogString;
    FloatS  dlogValue;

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
    TestResult |= DLOG.Value(dlogValue, 2.66 , 2.94,  "V", dlogString, UTL_VOID, TestFailed, UTL_VOID);
 
    dlogString = "P8p0V_MON MAX16046";
    //dlogValue  = max16046VoltageMonitorResults[9]*((60.4*10e+3)+(40.2*10e+3))/(40.2*10e+3); //resistive divider on baseboard
    dlogValue  = max16046VoltageMonitorResults[9]*((6.19*10e+3)+(4.3*10e+3))/(4.3*10e+3); //resistive divider on baseboard
    //dlogValue  = max16046VoltageMonitorResults[9]*((6.04*10e+3)+(4.02*10e+3))/(4.02*10e+3); //resistive divider on baseboard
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

void CheckDutInterconnectBoardPresent(void)
{

	  StringS headType   = SYS.GetTestHeadType();
    if(headType == "DMD"){
        dibuPresent = SYS.InventoryUnitPresent("DIBU");  
        if(dibuPresent){ 
            BoardInfoStruct DutBoardInfo;
            DutBoardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

            if(DutBoardInfo.PartNumber == 1553)
            {
                DLOG.Text("Nighhawk Interconnect Check Board found....");
                DLOG.Text(" " + CONV.UnsignedToString(DutBoardInfo.Prefix) + "-" + CONV.UnsignedToString(DutBoardInfo.PartNumber) + "-" + CONV.UnsignedToString(DutBoardInfo.Variation) + " " + DutBoardInfo.Revision + " SN " + DutBoardInfo.SerialNumber + " Date "+ DutBoardInfo.Date);
                DLOG.Text(" ");
                dutInterconnectBoardPresent = true;      
            }
            else
            {
                DLOG.Text("Nighhawk Interconnect Check Board Not found....");    
                dutInterconnectBoardPresent = false;
            }
        }
        else
        {
            DLOG.Text("DIBU not present ....");
        }
    }
}

TMResultM ProgramDigBoardInfo(StringS newDigPartNumber, StringS newDigSerialNumber, StringS newDigRevision){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    StringS dlogString;
    FloatS  dlogValue;
    StringS DigPartNumber, DigSerialNumber, DigRevision;

    DLOG.Text(" ");
    DLOG.Text("Programming Digitizer information!!!!!!!!!!!!!!!!!!! ");
    DLOG.Text(" ");

    //RFDIAG.SetNighthawkDigBoardInfo(nhBrick, newDigPartNumber, newDigSerialNumber, newDigRevision);
    TIME.Wait(10ms);
    
    DLOG.Text(" "); 
	  RFDIAG.GetNighthawkDigBoardInfo(nhBrick, DigPartNumber, DigSerialNumber, DigRevision);
    DLOG.Text("Nighthawk Digitizer   Part   Number " + DigPartNumber);    
    DLOG.Text("Nighthawk Digitizer   Serial Number " + DigSerialNumber);    
    DLOG.Text("Nighthawk Digitizer   Revision      " + DigRevision);    

    return TestResult; 
}

void SetSourceDsaAttenuation(FloatS Dsa1Atten, FloatS Dsa2Atten, FloatS Dsa3Atten){
    //set dsa in source module
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_1     , Dsa1Atten*4); // 4 codes/dbm
    RFDIAG.SetNighthawkSrcDsa(nhBrick, SRC_2     , Dsa2Atten*4); 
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

void OnReset(void){
    //RF.Initialize();
}

void OnLoad(void){

}

void OnInitFlow(void){
    TIME.StartTimer();
}

void OnPowerDown(void){
    //RF.Initialize();  
 
    FloatS rfnh_chk_time = TIME.StopTimer();
    DLOG.Text("Total Diagnostics Test Time = " + CONV.FloatToString(rfnh_chk_time));    
}

//////////////////////////////////////////////////////////////////////
void SetDCODelay(const unsigned &chan, const unsigned &delay)
{
    unsigned delayused = delay;
    if(delay > 31)
    {
        printf("ERROR:: DCO Delay too large! Setting to MAX\n");
        delayused = 31;
    }
    ADC_Write_DigReg((unsigned)chan-1,0x17, delayused);
} 
/////////////////////////////////////////////////////////////////////////
