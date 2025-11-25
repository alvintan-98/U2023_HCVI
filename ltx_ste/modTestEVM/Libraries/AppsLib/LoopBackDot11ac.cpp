//#include <Unison.h>
#include <UnisonDiag.h>
//#include <DiagCommonSupport.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <map>
#include <cmath>


#include "PlotWrapper.h"
#include "ModDemod.h"
#include "deskewWaveform.h"

#include "SearchMod.h"
#include "profileTT.h"

#include "other.h"
#include "RF_math.h"

#include "GNUPlotMod.h"
#include "GNUPlotFile.h"
//#include "GNUPlotW.h"


#define FW               10   // field width for cout
#define HW               30   // header field width for cout

#define N_WORDS          16   // 26 words sent from the frame buffer (min 16 , max 125 = 127-2)
#define N_UTPs            1   // number of utps to capture

//#include "addFunction.h"
 
 
using namespace std;
 
 
// create enum to control spectrum plot 
enum            acSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <acSpectrumPlotEnum> acSpectrumPlot; 
 
// create enum to control sweep 
enum            acSearchTypeEnum  { MSR_ONCE, REPEAT_MSR, SWEEP_FREQ, SWEEP_TX_PWR, SWEEP_RF_MSR_RANGE, SWEEP_IQ_DELAY, SWEEP_IQ_PHASE, SWEEP_IQ_MAG };
typedef EnumS  <acSearchTypeEnum> acSearchType;
 
static bool AutoCalLoadboardOpened = false;


//Stuff for Mod test
UnsignedS   Brick=4 ,Module =1;
//RFDIAG.SetPortRcvInput(Brick,Module,1,0,false);

///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
void        Try (){

    UnsignedS   N = 4;
    FloatS1D    tdata(N,0);
    map<FloatS,UnsignedS>  SkewMap;
    
    FloatS      Freq  ;
    UnsignedS   FreqI ;

    Freq    = 5.80GHz ;FreqI = 1;  SkewMap[Freq] = FreqI;
    Freq    += 100MHz ;++FreqI;    SkewMap[Freq] = FreqI;
    Freq    += 100MHz ;++FreqI;    SkewMap[Freq] = FreqI;
    Freq    += 100MHz ;++FreqI;    SkewMap[Freq] = FreqI;


    cout<<SkewMap.size()    <<endl;
    cout<<SkewMap[2]        <<endl;
    cout<<SkewMap[6.00GHz]  <<endl;
    cout<<endl;
     
    for (map<FloatS,UnsignedS>::iterator ii=SkewMap.begin();ii!=SkewMap.end();++ii){       
        cout<<(*ii).first<< ": "<< (*ii).second   <<endl;
    }

}

void        TryRead (){

//    StringS     calFile = SYS.GetProgramPath()+"../CalFiles/deskew_mx4.cal";
//    StringS     calFile = SYS.GetProgramPath()+"../CalFiles/deskewCalFile_mx4_Feb_23_2013.cal";
//    StringS     calFile = SYS.GetProgramPath()+"../CalFiles/deskewCalFile_mx4_Feb_23_2013_long.cal";

//    DESKEW_WAVE.ReadCalFile(calFile);

//    StringS     csvFile = SYS.GetProgramPath()+"../CalFiles/deskewCalFile_mx4_Feb_23_2013_long.cal";
    StringS     csvFile = SYS.GetProgramPath()+"../CalFiles/deskewCalFile_rxrack3.cal";
    DESKEW_WAVE.ReadCsvFile(csvFile);

//    DESKEW_WAVE.PrintCalData    ();
//
//    PinM        SRC             = "RF_LB_1" ; 
//    FloatS      rfFreq          = 5.8GHz; 
//    FloatS      awgFilterFreq   = 10MHz;
//    FloatS      FS              = 160MHz;
//    BoolS       useSplitMode    = false;
//
//
//    FloatM      targetY         = -500.0;
//    FloatM      toleranceY      =   10.0;
//    FloatM      measuredMS      = 0.;
//    UnsignedS   irfFreq;
//
//
//cout<<endl;
//
//    SEARCHM.LinearSearchBegin   ( 100. , 8000. , 1000.0 , 500. ,toleranceY , 1000);
//   
//    while (SEARCHM.searchNotDone){
//
//        rfFreq      = SEARCHM.xForceValueMS [SITE_1] *1MHz;
//
//        DESKEW_WAVE.SelectDeskewCalfactor   (SRC, useSplitMode, rfFreq, FS, awgFilterFreq);
//
//        SEARCHM.SearchNext        ( measuredMS );
//    }

}
TMResultS LoopbackDot11acSweep  ( IntS BrickCount, PinM SRC, PinM MSR, BoolS useSplitMode, acSearchType searchType, BoolS persistanceOn, 
                                BoolS staggerData,  BoolS DlogOn, acSpectrumPlot spectrumPlotType, BoolS useDeskewCal, 
                                FloatS timeSkewPs_S1, FloatS phaseSkewDeg_S1, FloatS ampDb_S1, 
                                BoolS LockMsr, FloatS rfMsrRngLock, BoolS enableBreak, BoolS IsHB)
{
//-----------------------------------------------------------------------------------------------------------
 
FloatM timeSkewPs; 
FloatM phaseSkewDeg; 
FloatM ampDb; 
FloatS timeSkewPs_S2 = 0;
FloatS phaseSkewDeg_S2 = 0; 
FloatS ampDb_S2 = 0; 

IntS i =0;
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si, ++i)
{
    if(i ==0)
    {
        timeSkewPs   [*si] = timeSkewPs_S1;
        phaseSkewDeg [*si] = phaseSkewDeg_S1;
        ampDb        [*si] = ampDb_S1;
    }
    else
    {
        timeSkewPs   [*si] = timeSkewPs_S2;
        phaseSkewDeg [*si] = phaseSkewDeg_S2;
        ampDb        [*si] = ampDb_S2;
    }
}


//    StringS     calFile = SYS.GetProgramPath()+"../CalFiles/deskewCalFile_proto4_130213.cal";
//    StringS     calFile = SYS.GetProgramPath()+"../CalFiles/deskewCalFile_proto4_130416.cal";
//
//    DESKEW_WAVE.ReadCalFile     (calFile);
//    DESKEW_WAVE.PrintCalData    ();
//  return;    //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

//-------------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		TestName        = "";
    UnsignedS TNum            = 0;
    FloatS    c1result        = -200;
//--------------------------------------------------------------------------------------------------------------------------
IntS    opVar1 ("DebugMode");  
cout<<"DebugMode  is "<< opVar1 <<endl;
    
    BoolS  enableVsaPlot = true;

    UnsignedS   stepI;
        // set up search
        //-----------------------------------------
        UnsignedS       SearchModDebugMode   ("SearchModDebugMode"); // SearchModDebugMode mode from optool
        SEARCHM.SetSearchModDebugMode   ( SearchModDebugMode ); //0 off, control search debug from opTool
        SEARCHM.SetPlotPath             (SYS.GetProgramPath() + "tmp_gnuplot/"); // set custom path
        SEARCHM.WriteToSMPipe           ("set key bottom center outside horizontal \n");
        SEARCHM.SetPersistenceOn        (persistanceOn); //0 off 1 on
 
        // set search parameters
        FloatM startX       =   -0dBm;
        FloatM stopX        =  -15dBm;
        FloatM stepSizeX    =    0.1dBm;

        FloatM toleranceX   =    1.0;
        FloatM targetY      = -500.0;
        FloatM toleranceY   =   10.0;
        FloatM measured_MS  =    0.0;  // DUT output is placed here
        FloatM measuredEVM  =    0.0;

        UnsignedS   searchMaxIndex;
        UnsignedS   searchTypeU = UnsignedS(searchType) ;



        StringS     rfSetup         = "ac80M"; 
        StringS     WaveformName    = "dot11ac_wave";    

        FloatS      rfLevel         = -10dBm; //10dBm  ;    // 5   6 5  -4dBm   Average Power
        FloatS      rfFreq          = 5.8GHz; 
        FloatS      rfMsrRng        = rfLevel ; //-12.0; 
        FloatS      rfSrcRng        = 0.0; 
        FloatS      rfSrcLock       = 0.0; 
        FloatS      driverRange     = 0.0;
 
        double      msrTime; 
        FloatM      minTimeMS;
        FloatM      maxTimeMS;

        SiteIter    si              = LoadedSites.Begin();  // first loaded site
        SiteIter    asi             = ActiveSites.Begin();  // first active site
        int         nLoadedSites    = LoadedSites.GetNumSites();
        int         nActiveSites    = ActiveSites.GetNumSites();
        //int         notestsite      = SuspendedSites.Sites(si);
        IntS        firstMSCol      = 5;            // first multisite column
        IntS        evmColumn       = firstMSCol + nLoadedSites*3; 
        IntS        xColumn         = 1; 

        IntS Multiplier = 3;  // Use 3 for DigHsb
    
        if(IsHB)
        {
            Multiplier = 4;   // Use 4 for HummingBird
        }   
        
    FloatS      FS          = 160MHz*1.5; //160MHz
    UnsignedS   N           = 1024*16    ;  // 16384
    FloatS      FF          = 160MHz/N;//FS/N ;        //             160Mhz/16384  = 9765.625
    FloatS      FS_UP       = 160MHz; //240MHz;  //240MHz;
    
    UnsignedS   N_ACTIVE    = 16018;
    
   UnsignedS   DIG_N       = Multiplier*N;//3*N       ;       //               3*16384 = 49152
   //UnsignedS   DIG_N       = 4*N       ;       //               3*16384 = 49152
    FloatS      DIG_FF      = FF/5.0;           // = FS/(N*5) = 1Mhz/512 = 1953.125hz
    FloatS      DIG_FS      = DIG_FF*DIG_N ;    // = FS*3/5   = 160*3/5  = 96MHz
    FloatS      DIG_IF      = 120MHz;//80MHz;//120MHz;           //  52.1875MHz+ 78.125kHz *200 ;
    FloatS      IfFreq      = 80MHz;

    UnsignedS   RAT         = UnsignedS((int)( FloatS(FF)/ FloatS(DIG_FF) ));  //5
    FloatS      FN          = DIG_FS/2.0;
    FloatS      FF2         = FF/3.0;
 
    FloatS      FS_RESAMP   = 160MHz;
    UnsignedS   N_RESAMP    = UnsignedS(     (int)(FS_RESAMP/FF + 0.5));    // 16384
    UnsignedS   IF_BIN      = UnsignedS((unsigned)(DIG_IF   /FF + 0.5))  ;  // 12288
    
    FloatS      RfLoOffset      = -DIG_IF;
    FloatS      DigLoFreq       =       0.0 ;


    FloatS      awgFilFreq      =   40MHz;  // 10 50 
    FloatS      digFilFreq      =  200MHz;  // 200
    FloatS      ifFilFreq       =  200MHz;//200MHz;  // 1 25 50 100 200
    FloatS      diplexerFreq    =  200MHz;  // 7 50 200

    
    UnsignedS   AVERAGES        = 1;
    UnsignedS   nLoops          = 1;

    FloatM1D    evm_a ;
//        FloatS1D    min_a ;
//        FloatS1D    max_a ;
//
    FloatM      rbRfCalF        ;
    FloatM      chanPwr         ;


    FloatM1D    nanMSa          (5000 , __builtin_nan(""));
    FloatS1D    CplxAry         (N*2);
    FloatS1D    FdAry           (N);
    FloatS1D    FdShiftAry      (N);

    FloatM1D    CapAry          (DIG_N);
    FloatM1D    FdCapture       (DIG_N/2+1);
    FloatM1D    FdCapture1      (DIG_N/2+1);
    FloatM1D    cplx            (N_RESAMP*2);
    FloatM1D    cplxspec;
    FloatM1D    pwr_a;
    FloatM1D    Constellation   ;  
    FloatM1D    EvmResults      (2);
    FloatS      PeakToAvg;

    static      IntS      startM;
    static      IntS      stopM ;
 
static  FloatS1D    IaryRef         (N, 0.0);
static  FloatS1D    QaryRef         (N, 0.0);
static  FloatM1D    CplxRefM1D      (N*2, 0.0)  ;
        FloatM1D    IaryMS          (N, 0.0);
        FloatM1D    QaryMS          (N, 0.0);

static  BoolS       firstRun           = true;

if (firstRun) {
//    SitesContext cxt (LOADED_SITES_TYPE);

    FloatS1D    Iary        (N, 0.0);
    FloatS1D    Qary        (N, 0.0);
    FloatS1D    CplxRef     (N*2, 0.0);

    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_i.bin"      , Iary   ); 
    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_q.bin"      , Qary   );
    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_cplx_ref.bin"        , CplxRef);
CplxRefM1D = CplxRef;

    // save in reference arrays
    MD_MATH.PeakToAverage   (Iary, Qary, PeakToAvg);    
    MD_MATH.ScaleXSinX      (Iary, Qary);   
    
    //printf("PEAK TO AVERAGE = %f\n", PeakToAvg.GetScalarValue());
    IaryRef =  Iary   ; // save
    QaryRef =  Qary   ; // save


    // rfSetup
    if (useSplitMode)   {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_SPLIT   );}
    else               
    {RFDIAG.DefineSetup(rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT,2);}
    //{RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT);}
    RF.DefineSetup  (rfSetup, MSR   , RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.5);
    

    firstRun = true;//false;
}



//--------------------------------------------------------------------------------------
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify

strBuff <<left<<setw(FW*3) << "# SRC"                 <<right<<setw(FW) << SRC.GetName();             
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {strBuff<<right<<setw(FW) << SRC.GetChannelName(*si);}strBuff << endl;
    
strBuff
    <<left<<setw(FW*3) << "# rfFreq"              <<right<<setw(FW) << rfFreq            /1MHz   << endl
    <<left<<setw(FW*3) << "# FS"                  <<right<<setw(FW) << FS/1MHz                   << endl
    <<left<<setw(FW*3) << "# FF"                  <<right<<setw(FW) << FF                        << endl
    <<left<<setw(FW*3) << "# N"                   <<right<<setw(FW) << N                         << endl
;
//--------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------
//  measure evm 
//---------------------------------------------------------------------------------------------------
    switch (searchType){
        case (MSR_ONCE):            startX    =     1.0; stopX    =       1; stepSizeX    =    1.0 ; xColumn =  1; enableVsaPlot = true;    break ; // measure once
        case (REPEAT_MSR):          startX    =     1.0; stopX    =      10; stepSizeX    =    1.0 ; xColumn =  1;                          break ; // measure X times
        case (SWEEP_FREQ):          startX    =    5800; stopX    =    5900; stepSizeX    =      5 ; xColumn =  2;                          break ; // sweep freq MHZ
//        case (SWEEP_FREQ):          startX    =    500; stopX    =    6000; stepSizeX    =    10 ; xColumn =  2;                          break ; // sweep freq MHZ
        case (SWEEP_TX_PWR):        startX    =    10.0; stopX    =   -20.0; stepSizeX    =     -1 ; xColumn =  3;                          break ; // sweep TX pwr
        case (SWEEP_RF_MSR_RANGE):  startX    =    10.0; stopX    =   -10.0; stepSizeX    =   -1.0 ; xColumn =  4;                          break ; // sweep rf msr range
        case (SWEEP_IQ_DELAY):      startX    =  -500.0; stopX    =   500.0; stepSizeX    =   10.0 ; xColumn =  firstMSCol+nLoadedSites*0;  break ; // sweep iq skew correction (ps)
        case (SWEEP_IQ_PHASE):      startX    =    -5.0; stopX    =     5.0; stepSizeX    =    0.1 ; xColumn =  firstMSCol+nLoadedSites*1;  break ; // sweep iq phase correction
        case (SWEEP_IQ_MAG):        startX    =    -0.8; stopX    =     0.8; stepSizeX    =    0.01; xColumn =  firstMSCol+nLoadedSites*2;  break ; // sweep iq mag correction
    }
    //-----------------------------------------------------------
    // start sweep File 
    StringS     sweepFile     = StringS(__func__) + searchTypeU ;
    GPFILE.SaveStreamHeader   (sweepFile , strBuff , persistanceOn); // write header
    GPFILE.StartDataBlock     (sweepFile , staggerData);

    // start spectrum File 
    StringS     capFile  = "tx_time";
    strBuff.str("");                                // clear buffer
    GPFILE.SaveStreamHeader   (capFile   , strBuff , persistanceOn); // write header

     // start spectrum File 
    StringS     pwrFile  = "tx_spectrum";
    strBuff.str("");                                // clear buffer
    GPFILE.SaveStreamHeader   (pwrFile   , strBuff , persistanceOn); // write header
   
    //-----------------------------------------------------------

    stepI = 0;
SEARCHM.LinearSearchBegin   ( startX , stopX , stepSizeX , targetY , toleranceY , 1000);

if ( (searchType==SWEEP_IQ_DELAY) || (searchType==SWEEP_IQ_PHASE) ||(searchType==SWEEP_IQ_MAG) ){
    SEARCHM.NotchSearchBegin    ( startX , stopX ,  0.01 ,  0.4  , 100);
}

    // resize data arrays
    searchMaxIndex  = (UnsignedS ) SEARCHM.dbgYMSa.GetSize() ;
    evm_a.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    
while (SEARCHM.searchNotDone){
                 
    switch (searchType){
        case (MSR_ONCE || REPEAT_MSR):  // just measure
            break ;    
        case (SWEEP_FREQ):          // sweep freq
            rfFreq      = SEARCHM.xForceValueMS [*asi] *1MHz;
            break ;       
        case (SWEEP_TX_PWR):        // TX pwru
            rfLevel     = SEARCHM.xForceValueMS [*asi];
            rfMsrRng    = rfLevel+0.0; // -2 max
            break ;       
        case (SWEEP_RF_MSR_RANGE):  // sweep rfMsrRng
            LockMsr     = false;
            rfMsrRng    = SEARCHM.xForceValueMS [*asi];
            break ;       
        case (SWEEP_IQ_DELAY):      // sweep skew
            timeSkewPs  = SEARCHM.xForceValueMS ;
            break ;       
        case (SWEEP_IQ_PHASE):      // sweep freq
            phaseSkewDeg= SEARCHM.xForceValueMS ;
            break ;       
        case (SWEEP_IQ_MAG):        // sweep mag
            ampDb       = SEARCHM.xForceValueMS ;
            break ;       
        }

    if ( (searchType==SWEEP_IQ_DELAY) || (searchType==SWEEP_IQ_PHASE) ||(searchType==SWEEP_IQ_MAG) ){
        AVERAGES        = 100; // to see it better
        useDeskewCal    = false;
    }
//====add 20131016
    // added for the Source to UpSample by 1.5, UpSample doesn't like 1.5 so you need to upsample by 3 and Decimate by 2!!
    FloatS1D I_upSamplebig (16384*3), Q_upSamplebig (49152);
    FloatS1D I_upSample (24576), Q_upSample (24576);
  
    I_upSamplebig  =  MATH.UpSample  (IaryRef, 3, UP_SAMPLE_IDEAL);
    Q_upSamplebig  =  MATH.UpSample  (QaryRef, 3, UP_SAMPLE_IDEAL);
    I_upSample = MATH.Decimate (I_upSamplebig, 2);
    Q_upSample = MATH.Decimate (Q_upSamplebig, 2);
//===============
   
      #if 1 //use BillCal to deskew IQ of baseband
        IaryMS = I_upSample;
        QaryMS = Q_upSample;
        IaryMS.Resize (24576);
        QaryMS.Resize (24576);
        IqCalibration dot11calibration;
        dot11calibration.SetIqCalibrationRunMode(IQ_CAL_RUN_IMMEDIATE_AS_REQUIRED);
        VSA.DOT11.AC.SetIqCorrectionObject(dot11calibration);
        VSA.DOT11.AC.SetSourcePowerMode(RF_POWER_PEAK);
        VSA.DOT11.AC.SourceWaveform(SRC, "DOT11AC80",  rfFreq, rfLevel,IaryMS, QaryMS, FS,50MHz, true);
    #endif

    #if 0 //old deskew method
    // adjust waveforms
    if (useDeskewCal){
        DESKEW_WAVE.ApplyDeskew             (SRC, useSplitMode, rfFreq, FS, awgFilFreq, IaryRef, QaryRef, IaryMS, QaryMS ); //, true);
    }else{                 
        DESKEW_WAVE.SetDeskewCalfactor      (FS, timeSkewPs , phaseSkewDeg, ampDb );
        //DESKEW_WAVE.ApplyDeskew             (SRC, IaryRef, QaryRef, IaryMS, QaryMS );  //, true);
        IaryMS.Resize (24576);
        QaryMS.Resize (24576);
        DESKEW_WAVE.ApplyDeskew             (SRC, I_upSample, Q_upSample, IaryMS, QaryMS );  //, true);
    }
    DESKEW_WAVE.GetDeskewCalfactor          (FS, timeSkewPs , phaseSkewDeg, ampDb );
    #endif
    
    
    RF.DefineWaveform   (WaveformName, SRC , FS , awgFilFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q, RF_TONE_1);
    RF.LoadWaveform     (WaveformName, IaryMS, QaryMS, false                                       , RF_TONE_1);
    RF.SelectWaveform   (WaveformName, SRC                                      , RF_MODULATION_I_Q, RF_TONE_1);

    RF.EnableModulation (SRC );
//  RF.DisableModulation (SRC ); 

    RF.ConnectAWG       (SRC, RF_MODULATION_I_Q, RF_TONE_1 );
    RF.SetPathMode      (SRC, RF_PATH_NORMAL);  
    RF.SetSource        (SRC, rfLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR    );
    RF.SetPathMode  (MSR, RF_PATH_NORMAL);
    if (LockMsr)
    {
       RF.SetMeasureUser    (MSR, RF_SCALAR, rfMsrRngLock, rfFreq , RfLoOffset, RF_FILTER_LOW_PASS, ifFilFreq, diplexerFreq , RF_PERFORMANCE_HIGH_SNR  ); //SNR, LINEARITY
       RF.SetPathMode       (MSR, RF_PATH_LOCKED); 
    }
    //if(rfMsrRng == 5){rfMsrRng = rfMsrRng-1;}
    RF.SetMeasureUser                (MSR, RF_SCALAR, rfMsrRng, rfFreq , RfLoOffset, RF_FILTER_LOW_PASS, ifFilFreq, diplexerFreq , RF_PERFORMANCE_HIGH_SNR      );

    RF.Prepare();

    if (DigLoFreq == 0.0){  
        if(AVERAGES ==1) RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION , AVERAGES, RF_AVERAGE_UTP, 1, false);  //real
        else             RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION, AVERAGES, RF_AVERAGE_UTP, 1, false);  //real
    }else{
        if(AVERAGES ==1) RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION , AVERAGES, RF_AVERAGE_UTP, 1, MATH.Abs(RfLoOffset), RF_LO_FREQUENCY, DigLoFreq );  
        else             RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION, AVERAGES, RF_AVERAGE_UTP, 1, MATH.Abs(RfLoOffset), RF_LO_FREQUENCY, DigLoFreq );  
    }
    RF.Prepare ();
    RF.ReadCalFactorsRF (MSR, rbRfCalF );   // get rf cal factor

    RF.StartAWG         (SRC, RF_MODULATION_I_Q, RF_TONE_1);

    if(stepI<1) TIME.Wait(20ms);// first measure
                TIME.Wait(2ms);
    TIME.Wait(100ms);            
    RF.StartMeasure     (MSR);
    RF.ReadTimeDomain   (MSR, RF_DATA_RAW, CapAry, UTL_VOID);
    RF.ConnectIFOutput (MSR, RF_IF_TO_ANALOG_MONITOR);
        
    VSA.DOT11.AC.ResequenceTimeDomainToComplex (CapAry , cplx, IF_BIN, RAT);    // ( measuredTime , complexTime ,  12288 , 5)       

    OfdmEvmData     acResults;
    VSA.DOT11.AC.Evm (cplx, CplxRefM1D, DOT11AC_CHAN_HT_80MHZ, AMP_OFF_PHASE_ON, 0.0,  FS_RESAMP, LONG_TRAINING_ONLY, DOT11_FREE_RUN,   acResults ,enableVsaPlot );
                             
    measured_MS     = acResults.evm;
    measuredEVM     = acResults.evm;
if(DlogOn)
{
  // StringS 		bin             = "Pass";
  FloatS loLimit = 0;
  FloatS hiLimit = 1.05;    
  StringS TestName = "Evm(%) Loop back " + SRC.GetText() + " to " + MSR.GetText() + " at " + rfLevel.GetText() + "dBm" ; 
  DLOG.Value(measuredEVM, (loLimit) , (hiLimit),  "", TestName,bin, Test_Failed, ++TNum);;     
}
PLOT.Basic      ( __func__   , "CapAry"      , "CapAry"     , CapAry    );  
PLOT.Basic      ( __func__   , "cplx"        , "cplx"       , cplx      );  

// plot spectrum
//---------------------------------------    
    TimeToDbmComplex( cplx , cplxspec,  int (100KHz/FF));   
PLOT.Basic      ( __func__   , "cplxspec"    , "cplxspec"   , cplxspec  );  

// calc channel PWR 
//---------------------------------------------         
    TimeToPwrComplex (cplx , pwr_a );
PLOT.Basic      ( __func__   , "pwr_a"       , "pwr_a"      , pwr_a  );  
    
    startM  = N/4;
    stopM   = startM+N/2;

    chanPwr   = MATH.Sum (pwr_a.Slice( (int) startM , (int) stopM ));
    chanPwr   = MATH.Log (chanPwr * 10.0) * 10.0 + rbRfCalF ;  //- rfPad;  // dbm 
    chanPwr   +=15.;// fudge??????????????????

if(!DlogOn)
{
    // create results table
    //------------------------------------------
    GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(stepI)     , 6);

    GPFILE.AddCol (sweepFile, "rfFreq"    , rfFreq/1.0MHz );
    GPFILE.AddCol (sweepFile, "rfLevel"   , rfLevel );
    GPFILE.AddCol (sweepFile, "rfMsrRng"  , rfMsrRng      );

    GPFILE.AddCol (sweepFile, "skewPs"    , timeSkewPs    );
    GPFILE.AddCol (sweepFile, "phaseDeg"  , phaseSkewDeg  );
    GPFILE.AddCol (sweepFile, "ampDb"     , ampDb         );

    GPFILE.AddCol (sweepFile, "evm"       , measuredEVM   );
    GPFILE.AddCol (sweepFile, "chPwr"     , chanPwr       );
//
    GPFILE.AddCol (sweepFile, "rbRfCalF"  , rbRfCalF      );
    
        GPFILE.EndRow (sweepFile);
     
    GPFILE.SaveDataBlock    (sweepFile, 1);
}

//    // plot evm
//    //-----------------------------------------------
//    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
//    GPM.PlotLabel   ( 1, "measured evm" , " " , "evm %" , "below");
//    GPM.PlotMS      ( 1, sweepFile  , xColumn , 5 + nLoadedSites*3 , "" , "w lp" );
    // plot spectrum
    //--------------------------------------------
    if ( ( stepI < 30 ) && ( spectrumPlotType >0 )) {
        bool   appendToFile=1;
        if ( stepI==0 ) {appendToFile=0;}
        else            {appendToFile=1;}
        
        UnsignedS nLineSeparators = UnsignedS(spectrumPlotType);

        GPFILE.SaveData ( capFile   , CapAry  , nLineSeparators , appendToFile); 
        GPFILE.SaveData ( capFile   , nanMSa  , nLineSeparators , 1           ); 
        GPM.PlotLabel   ( 3, "tx capture" , "time" , "v");
        GPM.PlotMS      ( 3, capFile  , 0 , 1 , "CapAry " , "w l" );


           
        TimeToDbmComplex( cplx      , cplxspec  ,  int (1000KHz/FF));   
        GPFILE.SaveData ( pwrFile   , cplxspec  , nLineSeparators , appendToFile); // spectrumPlotType 1=save stagger , 2=save overlay

        GPM.PlotLabel   ( 4, "tx power spectrum" , "freq" , "pwr dbm");
        GPM.PlotMS      ( 4, pwrFile  , 0 , 1 , "powerSpectrum " , "w l" );
    }

// to look on vsa:

//-----------------------------------------------------
BrakeHere   (enableBreak);   
          
    evm_a.SetValue ( stepI , measuredEVM );
    ++stepI;

    SEARCHM.SearchNext        ( measuredEVM );
}
   // plot evm
    //-----------------------------------------------
    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
    GPM.PlotLabel   ( 1, "measured evm" , " " , "evm %" , "below");
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 5 + nLoadedSites*3 , "" , "w lp" );

// calc stats
//---------------------------------------------  
FloatM1D    stat_a(5); 
cout<<endl;   
PrintStats      ("evm802.11ac80Mhz"  , 1 , evm_a , stat_a) ;

cout<<endl;
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
    cout<<"timeSkewPs   [SITE_"<<*si<<"] ="<<right<<setw(FW) << timeSkewPs      [*si]<<";"<< endl;
}
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
    cout<<"phaseSkewDeg [SITE_"<<*si<<"] ="<<right<<setw(FW) << phaseSkewDeg    [*si]<<";"<< endl;
}
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
    cout<<"ampDb        [SITE_"<<*si<<"] ="<<right<<setw(FW) << ampDb           [*si]<<";"<< endl;
}

 // disconnect        
    RF.DisableModulation ( SRC );
    RF.StopAWG           ( SRC, RF_MODULATION_I_Q, RF_TONE_1 );

    RF.SetSource         ( SRC , -119.0dBm , 1.3GHz , RF_PERFORMANCE_HIGH_LINEARITY );  //avoid interfere
    RF.Prepare(); 

    RF.Terminate( SRC );
    RF.Terminate( MSR );

//    RF.DeleteWaveform    ( iqWave );


ProfileTT::SnapProfileTTime(__func__);
//return (testResult);
return TestResult;
}  

//==========================================================================================
 TMResultS  LoopbackDot11ac  ( IntS BrickCount, IntS StartPortNum, IntS StopPortNum, acSearchType searchType, BoolS persistanceOn, 
                           BoolS staggerData, BoolS DlogOn, acSpectrumPlot spectrumPlotType, 
                           FloatS timeSkewPs_S, FloatS phaseSkewDeg_S, FloatS ampDb_S)
                           
                                
{
//-------------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		TestName        = "";
    UnsignedS TNum            = 0;
    FloatS    c1result        = -200;
//--------------------------------------------------------------------------------------------------------------------------
  
    BoolS useDeskewCal = false; 
    BoolS useSplitMode = false;
    BoolS LockMsr = false;
    FloatS rfMsrRngLock = 0;
    BoolS enableBreak =false;
    PinM SRC; 
    PinM MSR; 
    IntS srcPortNum = 1;
    IntS msrPortNum = 3;
    IntS numPorts = 16;
    IntS StepPortNum = 2;
    const StringS portNames[32]          =	 {"RF32_1","RF32_2","RF32_3","RF32_4","RF32_5","RF32_6","RF32_7","RF32_8","RF32_9","RF32_10","RF32_11","RF32_12","RF32_13","RF32_14","RF32_15","RF32_16","RF32_17","RF32_18","RF32_19","RF32_20","RF32_21","RF32_22","RF32_23","RF32_24","RF32_25","RF32_26","RF32_27","RF32_28","RF32_29","RF32_30","RF32_31","RF32_32"};
    const StringS partner2brickPortNames[32] =  {"RF32_2","RF32_1","RF32_4","RF32_3","RF32_6","RF32_5","RF32_8","RF32_7","RF32_10","RF32_9","RF32_12","RF32_11","RF32_14","RF32_13","RF32_16","RF32_15","RF32_18","RF32_17","RF32_20","RF32_19","RF32_22","RF32_21","RF32_24","RF32_23","RF32_26","RF32_25","RF32_28","RF32_27","RF32_30","RF32_29","RF32_32","RF32_31"};
    const StringS OneBrickPortNames[32]        =  {"RF32_1","RF32_3","RF32_5","RF32_7","RF32_9","RF32_11","RF32_13","RF32_15","RF32_17","RF32_19","RF32_21","RF32_23","RF32_25","RF32_27","RF32_29","RF32_31"};
    const StringS OneBrickPortNamesPartner[32] =  {"RF32_3","RF32_1","RF32_7","RF32_5","RF32_11","RF32_9","RF32_15","RF32_13","RF32_19","RF32_17","RF32_23","RF32_21","RF32_27","RF32_25","RF32_31","RF32_29"};
    
    bool AutoCalLoadboardOpened = false;

    //Turn on RF32 LoadBoard Power
    PinM DutPowerPin;
    DutPowerPin = "SDUP48V1";
    if (DutPowerPin.Valid())
    {
        SYS.EnableDUTPower(DutPowerPin);
    }
    DutPowerPin = "SDUP15V1";
    if (DutPowerPin.Valid())
    {
        SYS.EnableDUTPower(DutPowerPin);
    }
    DutPowerPin = "SDUP5V1";
    if (DutPowerPin.Valid())
    {
        SYS.EnableDUTPower(DutPowerPin);
        cout << "waiting 20 seconds for LoadBoard to power up ...." << endl;
        TIME.Wait(20.0);
    }

    // open autocal LB
    RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
    if (lbType == RF_AUTOCAL_NONE)
    {
        printf("-------------------------------------------------------\n");
        printf("-----                                             -----\n");
        printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN          -----\n");
        printf("-----                                             -----\n");
        printf("-------------------------------------------------------\n");
    } 
    else
    {
        // open loadboard
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);

        AutoCalLoadboardOpened = true;
        std::cout << endl;
    }

    if((BrickCount ==1) && (StopPortNum >15))
    {
        StopPortNum = 15;     
        StepPortNum = 1;
    }
    for (msrPortNum = StartPortNum; msrPortNum <= StopPortNum; msrPortNum = msrPortNum + StepPortNum)
    { 
            
        PinM pinSrc = portNames[msrPortNum-1];
        PinM pinMsr = partner2brickPortNames[msrPortNum-1];  // pins for talking to autocalibration board
         if(BrickCount == 1)
         {
          pinSrc = OneBrickPortNames[msrPortNum-1];
          pinMsr = OneBrickPortNamesPartner[msrPortNum-1];  // pins for talking to autocalibration board
         }
         SRC = pinSrc;
         MSR = pinMsr;
//         std::cout << "SRC " << SRC << ",   MSR " << MSR << endl;

       // connect loadboard
       if (AutoCalLoadboardOpened)
       {
           RF.ConnectAutoCalLoadBoard(PinML(SRC), PinML(MSR), RF_AUTOCAL_THRU);
       }

        TestResult = LoopbackDot11acSweep  ( BrickCount,SRC, MSR, useSplitMode, searchType, persistanceOn, 
                            staggerData,  DlogOn, spectrumPlotType,  useDeskewCal, 
                                timeSkewPs_S, phaseSkewDeg_S, ampDb_S, 
                                LockMsr, rfMsrRngLock, enableBreak, false); 
    }
     
    if (AutoCalLoadboardOpened)
    {
        RF.CloseAutoCalLoadBoard(false);
        AutoCalLoadboardOpened = false;
    }

    return TestResult;
}                                

//========Bench EVM test section================================================================
TMResultS EVMModTest  ( PinM SRC, PinM SRCLO,PinM MSR,  BoolS useSplitMode, acSearchType searchType, BoolS persistanceOn, 
                                BoolS staggerData,  BoolS DlogOn, acSpectrumPlot spectrumPlotType, BoolS useDeskewCal, 
                                FloatS timeSkewPs_S1, FloatS phaseSkewDeg_S1, FloatS ampDb_S1, 
                                BoolS LockMsr, FloatS rfMsrRngLock, BoolS enableBreak, FloatS rfLevel, BoolS Debug, UnsignedS testPort )
{
//-----------------------------------------------------------------------------------------------------------
  
FloatM timeSkewPs; 
FloatM phaseSkewDeg; 
FloatM ampDb; 
FloatS timeSkewPs_S2 = 0;
FloatS phaseSkewDeg_S2 = 0; 
FloatS ampDb_S2 = 0; 

IntS i =0;
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si, ++i)
{
    if(i ==0)
    {
        timeSkewPs   [*si] = timeSkewPs_S1;
        phaseSkewDeg [*si] = phaseSkewDeg_S1;
        ampDb        [*si] = ampDb_S1;
    }
    else
    {
        timeSkewPs   [*si] = timeSkewPs_S2;
        phaseSkewDeg [*si] = phaseSkewDeg_S2;
        ampDb        [*si] = ampDb_S2;
    }
}




//-------------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_PASS;  //TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Fail";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		TestName        = "";
    UnsignedS TNum            = 0;
    FloatS    c1result        = -200;
//--------------------------------------------------------------------------------------------------------------------------
IntS    opVar1 ("DebugMode");  
cout<<"DebugMode  is "<< opVar1 <<endl;
    
    BoolS  enableVsaPlot = true;

    UnsignedS   stepI;
        // set up search
        //-----------------------------------------
        UnsignedS       SearchModDebugMode   ("SearchModDebugMode"); // SearchModDebugMode mode from optool
        SEARCHM.SetSearchModDebugMode   ( SearchModDebugMode ); //0 off, control search debug from opTool
        SEARCHM.SetPlotPath             (SYS.GetProgramPath() + "tmp_gnuplot/"); // set custom path
        SEARCHM.WriteToSMPipe           ("set key bottom center outside horizontal \n");
        SEARCHM.SetPersistenceOn        (persistanceOn); //0 off 1 on
 
        // set search parameters
        FloatM startX       =   -0dBm;
        FloatM stopX        =  -15dBm;
        FloatM stepSizeX    =    0.1dBm;

        FloatM toleranceX   =    1.0;
        FloatM targetY      = -500.0;
        FloatM toleranceY   =   10.0;
        FloatM measured_MS  =    0.0;  // DUT output is placed here
        FloatM measuredEVM  =    0.0;

        UnsignedS   searchMaxIndex;
        UnsignedS   searchTypeU = UnsignedS(searchType) ;



        StringS     rfSetup         = "ac80M"; 
        StringS     WaveformName    = "dot11ac_wave";    

       // FloatS      rfLevel         = -9dBm; //10dBm;    // 5   6 5  -4dBm   Average Power
        FloatS      NominalLevel    = 0.90;
        FloatS      rfFreq          = 5.8GHz; 
        FloatS      rfMsrRng        = rfLevel ; //-12.0; 
        FloatS      rfSrcRng        = 0.0; 
        FloatS      rfSrcLock       = 0.0; 
        FloatS      driverRange     = 0.0;
 
        double      msrTime; 
        FloatM      minTimeMS;
        FloatM      maxTimeMS;

        SiteIter    si              = LoadedSites.Begin();  // first loaded site
        SiteIter    asi             = ActiveSites.Begin();  // first active site
        int         nLoadedSites    = LoadedSites.GetNumSites();
        int         nActiveSites    = ActiveSites.GetNumSites();
        //int         notestsite      = SuspendedSites.Sites(si);
        IntS        firstMSCol      = 5;            // first multisite column
        IntS        evmColumn       = firstMSCol + nLoadedSites*3; 
        IntS        xColumn         = 1; 

  
    FloatS      FS          = 160MHz*1.5; //160MHz
    UnsignedS   N           = 1024*16    ;  // 16384
    FloatS      FF          = 160MHz/N;//FS/N ;        //             160Mhz/16384  = 9765.625
    FloatS      FS_UP       = 160MHz; //240MHz;  //240MHz;
    
    UnsignedS   N_ACTIVE    = 16018;
    
    UnsignedS   DIG_N       = 3*N       ;       //               3*16384 = 49152
   // UnsignedS   DIG_N       = 4*N       ; 
    FloatS      DIG_FF      = FF/5.0;           // = FS/(N*5) = 1Mhz/512 = 1953.125hz
    FloatS      DIG_FS      = DIG_FF*DIG_N ;    // = FS*3/5   = 160*3/5  = 96MHz
    FloatS      DIG_IF      = 120MHz;//110MHz;//120MHz;//80MHz;//120MHz;           //  52.1875MHz+ 78.125kHz *200 ;
    FloatS      IfFreq      = 80MHz;

    UnsignedS   RAT         = UnsignedS((int)( FloatS(FF)/ FloatS(DIG_FF) ));  //5
    FloatS      FN          = DIG_FS/2.0;
    FloatS      FF2         = FF/3.0;
 
    FloatS      FS_RESAMP   = 160MHz;
    UnsignedS   N_RESAMP    = UnsignedS(     (int)(FS_RESAMP/FF + 0.5));    // 16384
    UnsignedS   IF_BIN      = UnsignedS((unsigned)(DIG_IF   /FF + 0.5))  ;  // 12288
    
    FloatS      RfLoOffset      = -DIG_IF;
    FloatS      DigLoFreq       =       0.0 ;


    FloatS      awgFilFreq      =   40MHz;  // 10 50 
    FloatS      digFilFreq      =  200MHz;  // 200
    FloatS      ifFilFreq       =  200MHz;//200MHz;  // 1 25 50 100 200
    FloatS      diplexerFreq    =  200MHz;  // 7 50 200

    
    UnsignedS   AVERAGES        = 1;
    UnsignedS   nLoops          = 1;

    FloatM1D    evm_a ;
//        FloatS1D    min_a ;
//        FloatS1D    max_a ;
//
    FloatM      rbRfCalF        ;
    FloatM      chanPwr         ;


    FloatM1D    nanMSa          (5000 , __builtin_nan(""));
    FloatS1D    CplxAry         (N*2);
    FloatS1D    FdAry           (N);
    FloatS1D    FdShiftAry      (N);

    FloatM1D    CapAry          (DIG_N);
    FloatM1D    FdCapture       (DIG_N/2+1);
    FloatM1D    FdCapture1      (DIG_N/2+1);
    FloatM1D    cplx            (N_RESAMP*2);
    FloatM1D    cplxspec;
    FloatM1D    pwr_a;
    FloatM1D    Constellation   ;  
    FloatM1D    EvmResults      (2);
    FloatS      PeakToAvg;

    static      IntS      startM;
    static      IntS      stopM ;
 
static  FloatS1D    IaryRef         (N, 0.0);
static  FloatS1D    QaryRef         (N, 0.0);
static  FloatM1D    CplxRefM1D      (N*2, 0.0)  ;
        FloatM1D    IaryMS          (N, 0.0);
        FloatM1D    QaryMS          (N, 0.0);

static  BoolS       firstRun           = true;

if (firstRun) {
//    SitesContext cxt (LOADED_SITES_TYPE);

    FloatS1D    Iary        (N, 0.0);
    FloatS1D    Qary        (N, 0.0);
    FloatS1D    CplxRef     (N*2, 0.0);

    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_i.bin"      , Iary   ); 
    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_q.bin"      , Qary   );
    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_cplx_ref.bin"        , CplxRef);
CplxRefM1D = CplxRef;

    // save in reference arrays
    MD_MATH.PeakToAverage   (Iary, Qary, PeakToAvg);    
    MD_MATH.ScaleXSinX      (Iary, Qary);   
    
    //printf("PEAK TO AVERAGE = %f\n", PeakToAvg.GetScalarValue());
    IaryRef =  Iary   ; // save
    QaryRef =  Qary   ; // save
    
  

    // rfSetup
    if (useSplitMode)   {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_SPLIT   );}
    else               // {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT);}
    {RFDIAG.DefineSetup(rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT,2);}
    RF.DefineSetup(rfSetup,SRCLO,RF_SOURCE_CW );
    RF.DefineSetup  (rfSetup, MSR   , RF_MEASURE  );
    
   
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.5);
    

    firstRun = true;//false;
}



//--------------------------------------------------------------------------------------
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify

strBuff <<left<<setw(FW*3) << "# SRC"                 <<right<<setw(FW) << SRC.GetName();             
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {strBuff<<right<<setw(FW) << SRC.GetChannelName(*si);}strBuff << endl;
    
strBuff
    <<left<<setw(FW*3) << "# rfFreq"              <<right<<setw(FW) << rfFreq            /1MHz   << endl
    <<left<<setw(FW*3) << "# FS"                  <<right<<setw(FW) << FS/1MHz                   << endl
    <<left<<setw(FW*3) << "# FF"                  <<right<<setw(FW) << FF                        << endl
    <<left<<setw(FW*3) << "# N"                   <<right<<setw(FW) << N                         << endl
;
//--------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------
//  measure evm 
//---------------------------------------------------------------------------------------------------
    switch (searchType){
        case (MSR_ONCE):            startX    =     1.0; stopX    =       1; stepSizeX    =    1.0 ; xColumn =  1; enableVsaPlot = true;    break ; // measure once
        case (REPEAT_MSR):          startX    =     1.0; stopX    =      10; stepSizeX    =    1.0 ; xColumn =  1;                          break ; // measure X times
        case (SWEEP_FREQ):          startX    =    5800; stopX    =    5900; stepSizeX    =      5 ; xColumn =  2;                          break ; // sweep freq MHZ
//        case (SWEEP_FREQ):          startX    =    500; stopX    =    6000; stepSizeX    =    10 ; xColumn =  2;                          break ; // sweep freq MHZ
        case (SWEEP_TX_PWR):        startX    =    10.0; stopX    =   -20.0; stepSizeX    =     -1 ; xColumn =  3;                          break ; // sweep TX pwr
       // case (SWEEP_TX_PWR):        startX    =    5.0; stopX    =   -10.0; stepSizeX    =     -1; xColumn =  3;                          break ; // sweep TX pwr
        case (SWEEP_RF_MSR_RANGE):  startX    =    10.0; stopX    =   -10.0; stepSizeX    =   -1.0 ; xColumn =  4;                          break ; // sweep rf msr range
        case (SWEEP_IQ_DELAY):      startX    =  -500.0; stopX    =   500.0; stepSizeX    =   10.0 ; xColumn =  firstMSCol+nLoadedSites*0;  break ; // sweep iq skew correction (ps)
        case (SWEEP_IQ_PHASE):      startX    =    -5.0; stopX    =     5.0; stepSizeX    =    0.1 ; xColumn =  firstMSCol+nLoadedSites*1;  break ; // sweep iq phase correction
        case (SWEEP_IQ_MAG):        startX    =    -0.8; stopX    =     0.8; stepSizeX    =    0.01; xColumn =  firstMSCol+nLoadedSites*2;  break ; // sweep iq mag correction
    }
    //-----------------------------------------------------------
    // start sweep File 
    StringS     sweepFile     = StringS(__func__) + searchTypeU ;
    GPFILE.SaveStreamHeader   (sweepFile , strBuff , persistanceOn); // write header
    GPFILE.StartDataBlock     (sweepFile , staggerData);

    // start spectrum File 
    StringS     capFile  = "tx_time";
    strBuff.str("");                                // clear buffer
    GPFILE.SaveStreamHeader   (capFile   , strBuff , persistanceOn); // write header

     // start spectrum File 
    StringS     pwrFile  = "tx_spectrum";
    strBuff.str("");                                // clear buffer
    GPFILE.SaveStreamHeader   (pwrFile   , strBuff , persistanceOn); // write header
   
    //-----------------------------------------------------------

    stepI = 0;
SEARCHM.LinearSearchBegin   ( startX , stopX , stepSizeX , targetY , toleranceY , 1000);

if ( (searchType==SWEEP_IQ_DELAY) || (searchType==SWEEP_IQ_PHASE) ||(searchType==SWEEP_IQ_MAG) ){
    SEARCHM.NotchSearchBegin    ( startX , stopX ,  0.01 ,  0.4  , 100);
}

    // resize data arrays
    searchMaxIndex  = (UnsignedS ) SEARCHM.dbgYMSa.GetSize() ;
    evm_a.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    
while (SEARCHM.searchNotDone){
                 
    switch (searchType){
        case (MSR_ONCE || REPEAT_MSR):  // just measure
            break ;    
        case (SWEEP_FREQ):          // sweep freq
            rfFreq      = SEARCHM.xForceValueMS [*asi] *1MHz;
            break ;       
        case (SWEEP_TX_PWR):        // TX pwru
            rfLevel     = SEARCHM.xForceValueMS [*asi];
            rfMsrRng    = rfLevel+0.0; // -2 max
            break ;       
        case (SWEEP_RF_MSR_RANGE):  // sweep rfMsrRng
            LockMsr     = false;
            rfMsrRng    = SEARCHM.xForceValueMS [*asi];
            break ;       
        case (SWEEP_IQ_DELAY):      // sweep skew
            timeSkewPs  = SEARCHM.xForceValueMS ;
            break ;       
        case (SWEEP_IQ_PHASE):      // sweep freq
            phaseSkewDeg= SEARCHM.xForceValueMS ;
            break ;       
        case (SWEEP_IQ_MAG):        // sweep mag
            ampDb       = SEARCHM.xForceValueMS ;
            break ;       
        }

    if ( (searchType==SWEEP_IQ_DELAY) || (searchType==SWEEP_IQ_PHASE) ||(searchType==SWEEP_IQ_MAG) ){
        AVERAGES        = 100; // to see it better
        useDeskewCal    = false;
    }
//====add 20131016
    // added for the Source to UpSample by 1.5, UpSample doesn't like 1.5 so you need to upsample by 3 and Decimate by 2!!
    FloatS1D I_upSamplebig (16384*3), Q_upSamplebig (49152);
    FloatS1D I_upSample (24576), Q_upSample (24576);
  
    I_upSamplebig  =  MATH.UpSample  (IaryRef, 3, UP_SAMPLE_IDEAL);
    Q_upSamplebig  =  MATH.UpSample  (QaryRef, 3, UP_SAMPLE_IDEAL);
    I_upSample = MATH.Decimate (I_upSamplebig, 2);
    Q_upSample = MATH.Decimate (Q_upSamplebig, 2);
//===============

    // adjust waveforms
    if (useDeskewCal){
        DESKEW_WAVE.ApplyDeskew             (SRC, useSplitMode, rfFreq, FS, awgFilFreq, IaryRef, QaryRef, IaryMS, QaryMS ); //, true);
    }else{                 
        DESKEW_WAVE.SetDeskewCalfactor      (FS, timeSkewPs , phaseSkewDeg, ampDb );
        //DESKEW_WAVE.ApplyDeskew             (SRC, IaryRef, QaryRef, IaryMS, QaryMS );  //, true);
        IaryMS.Resize (24576);
        QaryMS.Resize (24576);
        DESKEW_WAVE.ApplyDeskew             (SRC, I_upSample, Q_upSample, IaryMS, QaryMS );  //, true);
    }
    DESKEW_WAVE.GetDeskewCalfactor          (FS, timeSkewPs , phaseSkewDeg, ampDb );
    
    RF.DefineWaveform   (WaveformName, SRC , FS , awgFilFreq , RF_SAMPLING_AUTO , RF_MODULATION_I_Q, RF_TONE_1);
    RF.LoadWaveform     (WaveformName, IaryMS, QaryMS, false                                       , RF_TONE_1);
    RF.SelectWaveform   (WaveformName, SRC                                      , RF_MODULATION_I_Q, RF_TONE_1);

    RF.EnableModulation (SRC );
//  RF.DisableModulation (SRC ); 

    RF.ConnectAWG       (SRC, RF_MODULATION_I_Q, RF_TONE_1 );
    RF.SetPathMode      (SRC, RF_PATH_NORMAL);  
    RF.SetSource        (SRC, rfLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR    );
    RF.SetPathMode  (MSR, RF_PATH_NORMAL);
    if (LockMsr)
    {
       RF.SetMeasureUser    (MSR, RF_SCALAR, rfMsrRngLock, rfFreq , RfLoOffset, RF_FILTER_LOW_PASS, ifFilFreq, diplexerFreq , RF_PERFORMANCE_HIGH_SNR  ); //SNR, LINEARITY
       RF.SetPathMode       (MSR, RF_PATH_LOCKED); 
    }
    //=====Maunal Setup brick4 mod 1 and other source as LO for bench Measure Modue============================================
    UnsignedS mOutput = 1;
    BoolS     mGain   = 0;
    UnsignedS mBrick = 4; 
    UnsignedS mModule = 1;
    //UnsignedS mPort =1;
    FloatS mDSA = 28; //16;//31.75;  // set to 22 orig.
    FloatS InDSA;
    FloatS targetEVMDSA ; 
  
  
  //mModule = Globals::GetModule(); 
    FloatS1D setIFDSA(0.0);
    FloatS LO_Freq, LO_Level = -10.0;
    RF.SetSource(SRCLO, LO_Level, rfFreq -120.0MHz); //LO_Freq);  //LO_freq = SourceFreq - if 5.8Ghz - 120Mhz
    
    RFDIAG.SetIFMatrix	(mBrick,4,4,0,2); //set up MSB J13 to get IF to Dighsb @ J8
    
   
    FloatS1D EVMarray(0.0);
    
  
    EVMarray.Resize(28);
    setIFDSA.Resize(28);
     
   // for(rfMsrRng = -10; rfMsrRng <= 5; rfMsrRng += 15){
    
  
    RF.SetMeasureUser                (MSR, RF_SCALAR, rfMsrRng, rfFreq , RfLoOffset, RF_FILTER_LOW_PASS, ifFilFreq, diplexerFreq , RF_PERFORMANCE_HIGH_SNR      );

    RF.Prepare();
  

    if (DigLoFreq == 0.0){  
        if(AVERAGES ==1) RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION , AVERAGES, RF_AVERAGE_UTP, 1, false);  //real
        else             RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION, AVERAGES, RF_AVERAGE_UTP, 1, false);  //real
    }else{
        if(AVERAGES ==1) RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION , AVERAGES, RF_AVERAGE_UTP, 1, MATH.Abs(RfLoOffset), RF_LO_FREQUENCY, DigLoFreq );  
        else             RF.SetDigitizer     (MSR, DIG_FS, DIG_N, digFilFreq, RF_HIGH_PRECISION, AVERAGES, RF_AVERAGE_UTP, 1, MATH.Abs(RfLoOffset), RF_LO_FREQUENCY, DigLoFreq );  
    }
    RF.Prepare ();
    RF.ReadCalFactorsRF (MSR, rbRfCalF );   // get rf cal factor

    RF.StartAWG         (SRC, RF_MODULATION_I_Q, RF_TONE_1);

    if(stepI<1) TIME.Wait(20ms);// first measure
                TIME.Wait(2ms);
   
//
//    if (rfMsrRng == 5.0 ){
//        InDSA = 12;}
//     else if (rfMsrRng == -10.0 ){
//        InDSA = 0;}
//   
        
     TIME.Wait(25msec);
   BoolS LNA1,LNA2,LNA3;
   
   //if (rfMsrRng >= 3.0 ){
  if ((rfMsrRng <= 10.0 ) && (rfMsrRng >=7)){  // PATH 4  was3
        LNA1 = false;
        LNA2 = false;
        LNA3 = true;
        mDSA = 28;
        InDSA = 12;}
   else if((rfMsrRng <= 6.0)&& (rfMsrRng >= -4.0)){  //was2  was-10
        LNA1 = true;
        LNA2 = false;
        LNA3 = false;
        mDSA = 28;
        InDSA = 0;}  
    else if (rfMsrRng >= -20.0){
        LNA1 = true;
        LNA2 = true;
        LNA3 = false;
        InDSA = 0;
        mDSA = 28; }//setIFDSA[minPosition];}//set IFDSA correspond to lowest EVM found0;}
   
       // LNA1 = false;
       // LNA2 = false;
       // LNA3 = true;
   TIME.Wait(25msec);    
   
   //DiagSetHiPathFilter(PinM MSR, IntS filter);
     
    for (int DSALoop = 0; DSALoop <= 70; DSALoop++)
    {
  
    RFDIAG.SetPortRcv (
                    mBrick,
                    mModule,
                    testPort ,                        // RF DUT Port
                    RF_PORT_RCV_MODE_SCALAR ,       // Scalar or Vector
                    InDSA,                                // Input DSA
                    LNA1,                                  // LNA1                    
                    LNA2,                                  // LNA2
                    RF_PORT_DISCRIMINATOR_3_2GHZ, //RF_PORT_DISCRIMINATOR_BYPASS,  RF_PORT_DISCRIMINATOR_3_2GHZ         // Discriminator    
                    LNA3,                                  // LNA3
                    false,                                  // LOTerminated
                    false,                              // LOLowFrequency
                    RF_PORT_DIPLEXER_200MHZ,         //////////        // IFDiplexer    
                    mDSA,                                // IFDSA
                    RF_PORT_FILTER_LP_200MHZ);         /////vobs/ltx_ste/EVM/Deskew_centos_6p2_20131120.tar.gz////       // IFFilter
  
    //TIME.Wait(100ms);  
    TIME.Wait(10ms); 
    RF.StartMeasure     (MSR);
    RF.ReadTimeDomain   (MSR, RF_DATA_RAW, CapAry, UTL_VOID);
    RF.ConnectIFOutput (MSR, RF_IF_TO_ANALOG_MONITOR);
  
    
    VSA.DOT11.AC.ResequenceTimeDomainToComplex (CapAry , cplx, IF_BIN, RAT);    // ( measuredTime , complexTime ,  12288 , 5)       
    OfdmEvmData     acResults;
    VSA.DOT11.AC.Evm (cplx, CplxRefM1D, DOT11AC_CHAN_HT_80MHZ, AMP_OFF_PHASE_ON, 0.0,  FS_RESAMP, LONG_TRAINING_ONLY, DOT11_FREE_RUN,   acResults ,enableVsaPlot );
                             
    measured_MS     = acResults.evm;
    measuredEVM     = acResults.evm;
    
    FloatS referenceEVM = acResults.evm[SITE_1];
    EVMarray.Resize(DSALoop+1) ; //= referenceEVM;
    EVMarray[DSALoop] = referenceEVM;
    
   // if(Debug) {
   // cout << "EVM = " << EVMarray[DSALoop]<< "  DSA set to "<<mDSA<< endl;
   // }
    setIFDSA.Resize(DSALoop+1) ;
    setIFDSA[DSALoop] = mDSA;
    mDSA -= 0.5;
    TIME.Wait(5msec);
   // TIME.Wait(25msec);
    FloatS1D Amp = MATH.Xtrm(CapAry[SITE_1]);
    FloatS MaxAmp = Amp[0];
    
    if(MaxAmp >= NominalLevel) {
        break;}
        
    if(Debug) {
    cout << "EVM = " << EVMarray[DSALoop]<< "  DSA set to "<<mDSA<< endl;
    }
        
    //default:break;
    }  //end looping for IFDSA
    
   //if(Debug) {
  //  cout <<  "  DSA set to " <<mDSA<<  endl;
   // }
   
   //**********************End Loop for best IF DSA seting
   
   //TIME.Wait(25msec);    
   TIME.Wait(1msec);    // just to allow a breakpoint
   RFDIAG.SetPortRcv (
                    mBrick,
                    mModule,
                    testPort ,                        // RF DUT Port
                    RF_PORT_RCV_MODE_SCALAR ,       // Scalar or Vector
                    InDSA,                                // Input DSA
                    LNA1,                                  // LNA1                    
                    LNA2,                                  // LNA2
                    RF_PORT_DISCRIMINATOR_3_2GHZ, //RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
                    LNA3,                                  // LNA3
                    false,                                  // LOTerminated
                    false,                              // LOLowFrequency
                    RF_PORT_DIPLEXER_200MHZ,         //////////        // IFDiplexer    
                    mDSA,                                // IFDSA
                    RF_PORT_FILTER_LP_200MHZ);         /////vobs/ltx_ste/EVM/Deskew_centos_6p2_20131120.tar.gz////       // IFFilter
    
    //TIME.Wait(100ms);  
    TIME.Wait(10ms); 
    RF.StartMeasure     (MSR);
    RF.ReadTimeDomain   (MSR, RF_DATA_RAW, CapAry, UTL_VOID);
    RF.ConnectIFOutput (MSR, RF_IF_TO_ANALOG_MONITOR);
  
    
    VSA.DOT11.AC.ResequenceTimeDomainToComplex (CapAry , cplx, IF_BIN, RAT);    // ( measuredTime , complexTime ,  12288 , 5)       
    OfdmEvmData     acResults;
    VSA.DOT11.AC.Evm (cplx, CplxRefM1D, DOT11AC_CHAN_HT_80MHZ, AMP_OFF_PHASE_ON, 0.0,  FS_RESAMP, LONG_TRAINING_ONLY, DOT11_FREE_RUN,   acResults ,enableVsaPlot );
                             
    measured_MS     = acResults.evm;
    measuredEVM     = acResults.evm;
   
if(DlogOn)
{
  // StringS 		bin             = "Pass";
  FloatS loLimit = 0;
  FloatS hiLimit = 1.05;    
  //StringS TestName = "Evm(%) Loop back " + SRC.GetText() + " to " + MSR.GetText() + " at " + rfLevel.GetText() + "dBm" ; 
  StringS TestName = "Evm(%) Source @ " + SRC.GetText() + " Measured @  DUT IF (J5)  at " + rfLevel.GetText() + "dBm" ; 
  DLOG.Value(measuredEVM, (loLimit) , (hiLimit),  "", TestName,bin, Test_Failed, ++TNum);; 
 
}
TIME.Wait(100ms);   
//} // added for rfLevel loop
PLOT.Basic      ( __func__   , "CapAry"      , "CapAry"     , CapAry    );  
PLOT.Basic      ( __func__   , "cplx"        , "cplx"       , cplx      );  

// plot spectrum
//---------------------------------------    
    TimeToDbmComplex( cplx , cplxspec,  int (100KHz/FF));   
PLOT.Basic      ( __func__   , "cplxspec"    , "cplxspec"   , cplxspec  );  

// calc channel PWR 
//---------------------------------------------         
    TimeToPwrComplex (cplx , pwr_a );
PLOT.Basic      ( __func__   , "pwr_a"       , "pwr_a"      , pwr_a  );  
    
    startM  = N/4;
    stopM   = startM+N/2;

    chanPwr   = MATH.Sum (pwr_a.Slice( (int) startM , (int) stopM ));
    chanPwr   = MATH.Log (chanPwr * 10.0) * 10.0 + rbRfCalF ;  //- rfPad;  // dbm 
    chanPwr   +=15.;// fudge??????????????????

if(!DlogOn)
{
    // create results table
    //------------------------------------------
    GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(stepI)     , 6);

    GPFILE.AddCol (sweepFile, "rfFreq"    , rfFreq/1.0MHz );
    GPFILE.AddCol (sweepFile, "rfLevel"   , rfLevel );
    GPFILE.AddCol (sweepFile, "rfMsrRng"  , rfMsrRng      );

    GPFILE.AddCol (sweepFile, "skewPs"    , timeSkewPs    );
    GPFILE.AddCol (sweepFile, "phaseDeg"  , phaseSkewDeg  );
    GPFILE.AddCol (sweepFile, "ampDb"     , ampDb         );

    GPFILE.AddCol (sweepFile, "evm"       , measuredEVM   );
    GPFILE.AddCol (sweepFile, "chPwr"     , chanPwr       );
//
    GPFILE.AddCol (sweepFile, "rbRfCalF"  , rbRfCalF      );
    
        GPFILE.EndRow (sweepFile);
     
    GPFILE.SaveDataBlock    (sweepFile, 1);
}

//    // plot evm
//    //-----------------------------------------------
//    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
//    GPM.PlotLabel   ( 1, "measured evm" , " " , "evm %" , "below");
//    GPM.PlotMS      ( 1, sweepFile  , xColumn , 5 + nLoadedSites*3 , "" , "w lp" );
    // plot spectrum
    //--------------------------------------------
    if ( ( stepI < 30 ) && ( spectrumPlotType >0 )) {
        bool   appendToFile=1;
        if ( stepI==0 ) {appendToFile=0;}
        else            {appendToFile=1;}
        
        UnsignedS nLineSeparators = UnsignedS(spectrumPlotType);

        GPFILE.SaveData ( capFile   , CapAry  , nLineSeparators , appendToFile); 
        GPFILE.SaveData ( capFile   , nanMSa  , nLineSeparators , 1           ); 
        GPM.PlotLabel   ( 3, "tx capture" , "time" , "v");
        GPM.PlotMS      ( 3, capFile  , 0 , 1 , "CapAry " , "w l" );


           
        TimeToDbmComplex( cplx      , cplxspec  ,  int (1000KHz/FF));   
        GPFILE.SaveData ( pwrFile   , cplxspec  , nLineSeparators , appendToFile); // spectrumPlotType 1=save stagger , 2=save overlay

        GPM.PlotLabel   ( 4, "tx power spectrum" , "freq" , "pwr dbm");
        GPM.PlotMS      ( 4, pwrFile  , 0 , 1 , "powerSpectrum " , "w l" );
    }

// to look on vsa:

//-----------------------------------------------------
BrakeHere   (enableBreak);   
          
    evm_a.SetValue ( stepI , measuredEVM );
    ++stepI;

    SEARCHM.SearchNext        ( measuredEVM );
}
   // plot evm
    //-----------------------------------------------
    /* COmmentede out so It wont print errors to the data viewer bring 20140618
    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
    GPM.PlotLabel   ( 1, "measured evm" , " " , "evm %" , "below");
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 5 + nLoadedSites*3 , "" , "w lp" );
*/
// calc stats
//---------------------------------------------  
FloatM1D    stat_a(5); 
cout<<endl;   
PrintStats      ("evm802.11ac80Mhz"  , 1 , evm_a , stat_a) ;

cout<<endl;
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
    cout<<"timeSkewPs   [SITE_"<<*si<<"] ="<<right<<setw(FW) << timeSkewPs      [*si]<<";"<< endl;
}
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
    cout<<"phaseSkewDeg [SITE_"<<*si<<"] ="<<right<<setw(FW) << phaseSkewDeg    [*si]<<";"<< endl;
}
for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
    cout<<"ampDb        [SITE_"<<*si<<"] ="<<right<<setw(FW) << ampDb           [*si]<<";"<< endl;
}

 // disconnect        
    RF.DisableModulation ( SRC );
    RF.StopAWG           ( SRC, RF_MODULATION_I_Q, RF_TONE_1 );

    RF.SetSource         ( SRC , -119.0dBm , 1.3GHz , RF_PERFORMANCE_HIGH_LINEARITY );  //avoid interfere
    RF.Prepare(); 

    RF.Terminate( SRC );
    RF.Terminate( MSR );

//    RF.DeleteWaveform    ( iqWave );


ProfileTT::SnapProfileTTime(__func__);
if(Test_Failed == true)
    TestResult = TM_FAIL;
else
    TestResult = TM_PASS;


//return (testResult);
return TestResult;
}

void DiagSetHiPathFilter(PinM MSR, IntS filter)
{
    if(filter ==1)
    {   RFDIAG.SetPortRcvRFDiscriminator(MSR, RF_PORT_DISCRIMINATOR_1_6GHZ);}
    else if (filter == 2)
    {RFDIAG.SetPortRcvRFDiscriminator(MSR, RF_PORT_DISCRIMINATOR_3_2GHZ);}
    else
    {RFDIAG.SetPortRcvRFDiscriminator(MSR, RF_PORT_DISCRIMINATOR_BYPASS);}
} 
//TMResultS QPMonitor(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum, BoolS Eeprom)
//{
//	UnsignedS TNum = TESTNUM_QP_DIAGNOSTICS;
//    TMResultS               TestResult        = TM_PASS;
//    BoolM                   Test_Failed     = false;
//    StringS                 bin = "Fail";
//    StringS                 TestName = ""; 
//    
//	BoolS		DiagBIN = true;
//	StringS		TestString = "";
//	FloatS		LowLim = -1000.0;
//	FloatS		HighLim = 1000.0;
//   
//    UnsignedS BRICK, PORT;
//    BRICK = Globals::GetBrick();
//    PORT = Globals::GetModule();
//
//	RF_ModTest_Reset_RF32Tester();
//	TIME.Wait(100msec);
//
//        ModulePartNum = Globals::GetPartNum();
//        ModuleVariantNum = Globals::GetBoardVer();
//        ModuleBoardRev = Globals::GetBoardRev();
//        ModuleSerialNum = Globals::GetSerialNum();
//
//	cout << endl;
//	cout << "   Module Part Number: [" << ModulePartNum << "]" << endl;
//	cout << "       Module Version: [" << ModuleVariantNum << "]" << endl;
//	cout << "      Module Revision: [" << ModuleBoardRev << "]" << endl;
//	cout << " Module Serial Number: [" << ModuleSerialNum << "]" << endl;
//	cout << endl;
//if(Eeprom)
//    return UTL_VOID;
//}
    
