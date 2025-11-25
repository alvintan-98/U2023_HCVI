#include <Unison.h>

#include <iostream>
#include <iomanip>
#include <string>

#include "PlotWrapper.h"
//#include "ModDemod.h"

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

 
 
using namespace std;
 
 
// create enum to control spectrum plot 
enum            cwSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <cwSpectrumPlotEnum> cwSpectrumPlot; 
 
// create enum to control sweep 
enum            cwSearchTypeEnum  {MEASURE_ONCE,  REPEAT_MSR , SWEEP_FREQ, SWEEP_TX_PWR, SWEEP_RF_MSR_RANGE};
typedef EnumS  <cwSearchTypeEnum> cwSearchType; 

///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
 
TMResultM   LoopbackCWSweep ( BoolS  enableDDC, cwSearchType searchType , BoolS persistanceOn , BoolS staggerData, cwSpectrumPlot spectrumPlotType , BoolS enableBreak){
        // set up search
        //-----------------------------------------
        UnsignedS       SearchModDebugMode   ("SearchModDebugMode"); // SearchModDebugMode mode from optool
        SEARCHM.SetSearchModDebugMode   ( SearchModDebugMode ); //0 off, control search debug from opTool
        SEARCHM.SetPlotPath             (SYS.GetProgramPath() + "tmp_gnuplot/"); // set custom path
        SEARCHM.WriteToSMPipe           ("set key bottom center outside horizontal \n");
        SEARCHM.SetPersistenceOn        (persistanceOn); //0 off 1 on
//        SEARCHM.SetPersistenceOn        (0); //0 off 1 on

        // set search parameters
        FloatM startX       ;
        FloatM stopX        ;
        FloatM stepSizeX    ;

        FloatM toleranceX   =    1.0;
        FloatM targetY      = -500.0;
        FloatM toleranceY   =   10.0;
        FloatM measured_MS  =    0.0;  // DUT output is placed here
        FloatM measuredEVM  =    0.0;

        UnsignedS   searchMaxIndex;
        UnsignedS   searchTypeU = UnsignedS(searchType) ;

    UnsignedS   stepI;
    IntS        xColumn     = 1; 

    TMResultM   testResult  = TM_PASS;


        StringS     rfSetup         = "cw"; 

        FloatS      rfLevel         = 10dBm  ;   
        FloatS      rfFreq          = 3GHz; 
        FloatS      rfMsrRng        = rfLevel +0.0; 
        FloatS      rfSrcRng        = 0.0; 
        FloatS      rfSrcLock       = 0.0; 
        FloatS      driverRange     = 0.0;
 
        double      msrTime; 
        FloatM      minTimeMS;
        FloatM      maxTimeMS;

        SiteIter    si = LoadedSites.Begin();  // first loaded site

static  FloatS      digFS           =   102.4MHz/4;
static  UnsignedS   digN            =   1024*16;       

        UnsignedS   N               = digN; 
        FloatS      FS              = digFS  ; 
        FloatS      FF              = FS/N;  
        FloatS      UTP             = 1./FF;
        FloatS      toneFreq        = 6391*FF; //10MHz;
        UnsignedS   M               = toneFreq*N/FS;
        FloatS      lo_offset       = -FF*M  ; //-digFS/4;   //pos offset inverts the spectrum

        UnsignedS   noiseStart      = 3552; 
        UnsignedS   noiseSZ         = 20; 


        UnsignedS   digAvg        = 1;
        UnsignedS   digLoops      = 1;

        FloatS      awgFilFreq      =   50MHz;  // 10 50 
        FloatS      digFilFreq      =  200MHz;  // 200
        FloatS      ifFilFreq       =   25MHz;  // 1 25 50 100 200
        FloatS      diplexerFreq    =   50MHz;  // 7 50 200

//cout<<endl
//    <<left<<setw(FW*3) << "# rfFreq, level"       <<right<<setw(FW) << rfFreq   /1MHz   <<right<<setw(FW) << rfLevel                        << endl
//    <<left<<setw(FW*3) << "# FS_mhz, N , FF"      <<right<<setw(FW) << digFS    /1MHz   <<right<<setw(FW) << digN   <<right<<setw(FW) << FF << endl
//    <<left<<setw(FW*3) << "# toneFreq, M"         <<right<<setw(FW) << toneFreq /1MHz   <<right<<setw(FW) << M                              << endl
//;
//return ;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

        FloatM      measuredTone;
        FloatM      measuredSN;
        FloatM      measuredMS;
        
        FloatM      refMS;
        FloatM      msrRawMS        ;
        FloatM      rbRfMsrRfGain   ;
        FloatM      rbRfMsrIfGain   ;
        FloatM      rbRfCalF        ;
        FloatM      chanPwr         ;


    PinM        SRC         = "RF_LB_1" ; 
    PinM        MSR         = "RF_LB_2" ; 
    

    RF.DefineSetup  (rfSetup, SRC   , RF_SOURCE_CW);
    RF.DefineSetup  (rfSetup, MSR   , RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (UTP*(digAvg+1));   

        FloatM1D    pwrDbmMSa;
        FloatM1D    timeMSa         (N);       
        FloatM1D    pwr_a;
        FloatM1D    temp_a (noiseSZ);
        FloatM1D    pwrDbmRawMSa;
        FloatM1D    measuredTone_a;
        FloatM1D    measuredNoise_a;
        FloatM1D    nanMSa(500 , __builtin_nan(""));




//--------------------------------------------------------------------------------------
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify
strBuff 
    <<left<<setw(FW*3) << "# rfFreq, level"       <<right<<setw(FW) << rfFreq   /1MHz   <<right<<setw(FW) << rfLevel                        << endl
    <<left<<setw(FW*3) << "# FS_mhz, N , FF"      <<right<<setw(FW) << digFS    /1MHz   <<right<<setw(FW) << digN   <<right<<setw(FW) << FF << endl
    <<left<<setw(FW*3) << "# toneFreq, M"         <<right<<setw(FW) << toneFreq /1MHz   <<right<<setw(FW) << M                              << endl
;
//--------------------------------------------------------------------------------------

 
//---------------------------------------------------------------------------------------------------
//  measure 
//---------------------------------------------------------------------------------------------------
    switch (searchType){
        case (MEASURE_ONCE):        startX    =     1.0; stopX    =       1; stepSizeX    =    1.0 ; xColumn = 1; break ; // just measure 
        case (REPEAT_MSR):          startX    =     1.0; stopX    =      10; stepSizeX    =    1.0 ; xColumn = 1; break ; // just measure 
        case (SWEEP_FREQ):          startX    =     100; stopX    =    5900; stepSizeX    =    100 ; xColumn = 2; break ; // sweep freq MHZ
        case (SWEEP_TX_PWR):        startX    =    10.0; stopX    =  -100.0; stepSizeX    =   -1.0 ; xColumn = 3; break ; // sweep TX pwr
        case (SWEEP_RF_MSR_RANGE):  startX    =     0.0; stopX    =   -35.0; stepSizeX    =   -1.0 ; xColumn = 4; break ; // sweep rf msr range
    }
    //-----------------------------------------------------------
    // start sweep File 
    StringS     sweepFile     = StringS(__func__) + searchTypeU ;
    GPFILE.SaveStreamHeader   (sweepFile , strBuff , persistanceOn); // write header
    GPFILE.StartDataBlock     (sweepFile , staggerData);

    // start spectrum File 
    StringS     pwrFile  = "tx_spectrum";
    strBuff.str("");                                // clear buffer
    GPFILE.SaveStreamHeader   (pwrFile   , strBuff , persistanceOn); // write header
    //-----------------------------------------------------------


    stepI = 0;
SEARCHM.LinearSearchBegin   ( startX , stopX , stepSizeX , targetY , toleranceY , 1000);

    // resize data arrays
    searchMaxIndex  = (UnsignedS ) SEARCHM.dbgYMSa.GetSize() ;
    measuredTone_a.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    measuredNoise_a.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    
while (SEARCHM.searchNotDone){
                 
    switch (searchType){
        case (REPEAT_MSR||MEASURE_ONCE):       // just measure
            break ;    
        case (SWEEP_FREQ):       // sweep freq
            rfFreq      = SEARCHM.xForceValueMS [*si] *1MHz;
            break ;       
        case (SWEEP_TX_PWR):       // TX pwr
            rfLevel     = SEARCHM.xForceValueMS [*si];
            rfMsrRng    = rfLevel; 
            break ;       
        case (SWEEP_RF_MSR_RANGE):  // sweep rfMsrRng
            rfMsrRng    = SEARCHM.xForceValueMS [*si];
            break ;       
        }

        

    RF.SetSource        (SRC, rfLevel , rfFreq , RF_PERFORMANCE_HIGH_SNR      );

    RF.SetMeasureUser   (MSR, RF_SCALAR, rfMsrRng, rfFreq , lo_offset, RF_FILTER_LOW_PASS, ifFilFreq, diplexerFreq, RF_PERFORMANCE_HIGH_SNR      );
    RF.SetDigitizer     (MSR, digFS, digN, digFilFreq, RF_LOW_PRECISION, digAvg, RF_AVERAGE_UTP, digLoops, false);
 
    RF.Prepare();
    RF.ReadCalFactorsRF ( MSR , rbRfCalF );  // read back rf cal factor

    Wait_ms(20);
    RF.StartMeasure     (MSR);
    RF.ReadTimeDomain   (MSR, RF_DATA_RAW  , timeMSa    , UTL_VOID);        

    TimeToDbm ( timeMSa , pwrDbmMSa ); 
    pwrDbmMSa   += rbRfCalF; 

    measuredTone = pwrDbmMSa [M];
measuredTone_a.SetValue (stepI , measuredTone );

    pwr_a       = MATH.PowerFFT(timeMSa);
    measuredSN  = MATH.Sum(pwr_a.Slice  (noiseStart,noiseStart+noiseSZ-1))/noiseSZ;
    measuredSN  = MATH.Log( measuredSN *10.0 + 1fV) *10.0 +rbRfCalF; // convert to dbm
    measuredSN  = measuredTone-measuredSN;
measuredNoise_a.SetValue (stepI , measuredSN );


// plot spectrum
PLOT.Basic      ( __func__   , "timeMSa"      , "timeMSa"    , timeMSa  ); 
PLOT.Basic      ( __func__   , "pwrDbmMSa"    , "pwrDbmMSa"  , pwrDbmMSa  ); 



    // create results table
    //------------------------------------------
    GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(stepI)     , 6);

    GPFILE.AddCol (sweepFile, "rfFreq"    , rfFreq/1.0MHz );
    GPFILE.AddCol (sweepFile, "rfLevel"   , rfLevel );
    GPFILE.AddCol (sweepFile, "rfMsrRng"  , rfMsrRng      );

    GPFILE.AddCol (sweepFile, "toneCW"       , measuredTone   );
    GPFILE.AddCol (sweepFile, "SN"           , measuredSN   );
    GPFILE.AddCol (sweepFile, "rbRfCalF"       , rbRfCalF   );
    
    GPFILE.EndRow (sweepFile);

GPFILE.SaveDataBlock    (sweepFile, 1);



    // plot 
    //-----------------------------------------------
    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
    GPM.PlotLabel   ( 1, "CW tone" , " " , "dbm" , "below");
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 5 , "" , "w lp" );

    // plot spectrum
    //--------------------------------------------
    if ( ( stepI < 20 ) && ( spectrumPlotType >0 )) {
        bool        appendToFile=1;
        if ( stepI==0 ) {appendToFile=0;}
        
        UnsignedS   nLineSeparators = UnsignedS(spectrumPlotType);
           
//        TimeToDbmComplex( cplx      , pwr_a,  int (100KHz/FF));   
//        TimeToDbm       ( timeMSa   , pwr_a,  int (100KHz/FF));   
        TimeToDbm       ( timeMSa   , pwr_a,  int (FF/FF));   
        pwr_a +=  rbRfCalF; 
        
        GPFILE.SaveData ( pwrFile   , pwr_a   , nLineSeparators , appendToFile); // spectrumPlotType 1=save stagger , 2=save overlay
        GPFILE.SaveData ( pwrFile   , nanMSa  , 0               , 1); 

        GPM.PlotLabel   ( 4, "tx power spectrum" , "freq" , "pwr dbm");
        GPM.PlotMS      ( 4, pwrFile  , 0 , 1 , "powerSpectrum " , "w l" );
    }

// to look on vsa:
//-----------------------------------------------------
BrakeHere   (enableBreak);   
          
    ++stepI;
    SEARCHM.SearchNext        ( measuredTone );
}


PLOT.Basic      ( __func__   , "measuredTone_a"    , "measuredTone_a"   , measuredTone_a  ); 
PLOT.Basic      ( __func__   , "SN_a"              , "measuredNoise_a"  , measuredNoise_a  ); 


// calc stats
//---------------------------------------------  
FloatM1D    stat_a(5);    
PrintStats      ("measuredTone"  , 1 , measuredTone_a , stat_a) ;



    // plot 
    //-----------------------------------------------
    GPM.PlotLabel   ( 2, "CW tone" , "in level " , "SN db" , "below");
    GPM.PlotMS      ( 2, sweepFile  , 3 , 7 , "" , "w lp" );





//    cout<< endl;
//    cout<<" IF_mhz                 "<<RF.GetMeasureIFFrequency       ( MSR )/1MHz  <<endl;
//    cout<<" LO_mhz                 "<<RF.GetMeasureLOFrequency       ( MSR )/1MHz  <<endl;
//    cout<<" ConverterRate_mhz      "<<RF.GetDigitizerConverterRate   ( MSR )/1MHz  <<endl;
//    cout<<" DecimationRatio        "<<RF.GetDigitizerDecimationRatio ( MSR )       <<endl;
//    cout<<" CarrierFreq_mhz        "<<RF.GetDigitizerCarrier         ( MSR )/1MHz  <<endl;
//    cout<<" DigIF_mhz              "<<RF.GetDigitizerIFFrequency     ( MSR )/1MHz  <<endl;
//    cout<<" NCO_mhz                "<<RF.GetDigitizerLOFrequency     ( MSR )/1MHz  <<endl;
//    cout<<" DigPts                 "<<RF.GetMeasureSamples           ( MSR )       <<endl;
//    cout<<" N                      "<<N                                            <<endl;
//    cout<<" FF                     "<<FF                                           <<endl;
//    cout<<" ModulationState        "<<RF.GetModulationState          ( SRC )       <<endl;


// disconnect 
    RF.Terminate   ( SRC );
    RF.Terminate   ( MSR );

ProfileTT::SnapProfileTTime(__func__);

return (testResult);

}







