#include <Unison.h>

#include <iostream>
#include <iomanip>
#include <string>

#include "PlotWrapper.h"
#include "ModDemod.h"

#include "SearchMod.h"
#include "profileTT.h"

#include "other.h"
#include "RF_math.h"

#include "GNUPlotMod.h"
#include "GNUPlotFile.h"
//#include "GNUPlotW.h"


#define FW               10   // field width for cout
#define HW               30   // header field width for cout


 
 
using namespace std;
 
 
// create enum to control spectrum plot 
enum            nsdSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <nsdSpectrumPlotEnum> nsdSpectrumPlot; 
 
// create enum to control sweep 
enum            nsdSearchTypeEnum  {MEASURE_ONCE,  REPEAT_MSR , SWEEP_FREQ, SWEEP_OFFSET_FREQ, SWEEP_TX_PWR, SWEEP_RF_MSR_RANGE};
typedef EnumS  <nsdSearchTypeEnum> nsdSearchType; 

///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
 
TMResultM   srcNsdSweep (  nsdSearchType searchType , BoolS persistanceOn , BoolS staggerData , BoolS enableBreak){
        // set up search
        //-----------------------------------------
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
    StringS     xLbl        = "";

    TMResultM   testResult  = TM_PASS;


        StringS     rfSetup         = "nsd"; 

        FloatS      rfLevel         =    -8dBm;   
        FloatS      rfFreq          =   2.4GHz; 
        FloatS      rfMsrRng        = rfLevel -8.0 ; //-36  // can be lowered since the frFreq is mixed to DC

        double      msrTime; 
        FloatM      minTimeMS;
        FloatM      maxTimeMS;

        SiteIter    si = LoadedSites.Begin();  // first loaded site

//---------------------------------------------------------------
        FloatM      rbRfCalF_A;
        FloatM      rbRfCalF_B;
        FloatS      SPLITTER_LOSS   = 6.0dB;        

        BoolS       window_on       = true;
        BoolS       single_sideband = false;
        FloatS      integrationBW   = 2MHz;
        
        UnsignedS   N1              = 1;
        UnsignedS   N               = 512   * N1;
        UnsignedS   Ncorrel         = 512   / N1;  //1024*4 / N1;
        UnsignedS   TOTAL_N         = N*Ncorrel;
 
        FloatS      digFS           = 1.024MHz*100./16.;    //6.4mhz  12.8
        FloatS      digFF           = digFS/(double)N;         //12500
        
        FloatS      nsdOffsetFreq   =  10.0MHz; //   10.0MHz;   // measure NSD at xMhz offset from rfFreq
        FloatS      loOffsetFreq    =  0.0MHz; //    0.0MHz;   // set measure LO to 0 to attenuate the rfFreq level
        
        FloatS      digCarrier      =  MATH.Abs  (loOffsetFreq + nsdOffsetFreq);  // 10.00Mhz
        FloatS      digIfFreq       =  0.0MHz; //    0.0MHz;   // Mix the NSD band of interest around 0MHZ DIG IF_FREQ

        FloatS      awgFilFreq      =   50MHz;  // 10 50 
        FloatS      digFilFreq      =  200MHz;  // 200
        FloatS      ifFilFreq       =   25MHz;  // 1 25 50 100 200
        FloatS      diplexerFreq    =   50MHz;  // 7 50 200

        FloatM      sumPower;
        FloatM      pwrDBM;
        FloatM      pwrDBmHz;
static  IntS        sumBin          = RF_MATH.ComputeBinNumber (integrationBW/2.0, digFS, N);
        FloatS      msr_bw          = (double)sumBin*2.* digFF;

        FloatM1D    ptra          (N);
        FloatM1D    pwrMSa        (N);
        FloatM1D    pwrDbmMSa     (N);
        FloatM1D    pwrDbmHzMSa   (N);
        FloatM1D    rms_a         (N);
        FloatM1D    pwr_dBmHz_a   (N);
        FloatM1D    nanMSa(550-512 , __builtin_nan(""));


        FloatM1D    timeMSaC_A     (2*TOTAL_N); // complex
        FloatM1D    timeMSaC_B     (2*TOTAL_N); // complex
        FloatM1D    pwrDbmMSaC_A   (2*TOTAL_N); // complex
        FloatM1D    pwrDbmMSaC_B   (2*TOTAL_N); // complex

        FloatM1D    dBmHz_a     () ; //(nLvlSteps);

//----------------------------------------------------------------------------------------
    PinM        SRC         = "RF01" ; 
    PinM        MSRA        = "RF03" ; 
    PinM        MSRB        = "RF04" ; 
    PinML       MSR_AB      = MSRA + MSRB;
   
    RF.DefineSetup  (rfSetup, SRC   , RF_SOURCE_CW);
    RF.DefineSetup  (rfSetup, MSR_AB, RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.5);

//--------------------------------------------------------------------------------------
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify
strBuff 
    <<left<<"# "<< endl
    <<left<<setw(FW*3) << "# rfFreq, level, rfMsrRng"          <<right<<setw(FW) << rfFreq      /1MHz   <<setw(FW)<< rfLevel        <<setw(FW)<<rfMsrRng   << endl
    <<left<<setw(FW*3) << "# nsdOffsetFreq"                    <<right<<setw(FW) << nsdOffsetFreq/1MHz                       << endl
    <<left<<setw(FW*3) << "# loOffsetFreq, ifFilFreq"          <<right<<setw(FW) << loOffsetFreq/1MHz   <<setw(FW)<< ifFilFreq/1MHz                                 << endl
    <<left<<setw(FW*3) << "# digFS, N, Ncorrel, totalN"        <<right<<setw(FW) << digFS       /1MHz   <<setw(FW)<< N              <<setw(FW)<<Ncorrel   <<setw(FW)<<TOTAL_N     << endl
    <<left<<setw(FW*3) << "# digCarrier, digIfFreq"            <<right<<setw(FW) << digCarrier       /1MHz   <<setw(FW)<< digIfFreq/1MHz     << endl
    <<left<<setw(FW*3) << "# integrationBW,msr_bw,sumBin"      <<right<<setw(FW) << integrationBW/1MHz  <<setw(FW)<< msr_bw /1MHz   <<setw(FW)<< sumBin     << endl
    <<left<<setw(FW*3) << "# sumPower "                        <<right<<setw(FW) << 3   <<setw(FW)<< (int)sumBin+2    <<setw(FW)<< (int)N-1 -(int)sumBin+1   <<setw(FW)<< (int)N-1    << endl
 

//    RF.SetDigitizer (MSR_AB, digFS , TOTAL_N , digFilFreq , RF_HIGH_PRECISION, 1 , RF_AVERAGE_UTP , 1    , DIG_CARRIER , RF_IF_FREQUENCY , DIG_IF );  
//    RF.SetDigitizer (Pins, SampleRate, Samples, Averages = 1, AverageMode = RF_AVERAGE_UTP);
//    RF.SetDigitizer (Pins, SampleRate, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, TPSync);
//    RF.SetDigitizer (Pins, SampleRate, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync);
//    RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
//    RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync);
;
//--------------------------------------------------------------------------------------

 
//---------------------------------------------------------------------------------------------------
//  measure 
//---------------------------------------------------------------------------------------------------
    switch (searchType){
        case (MEASURE_ONCE):        startX    =     1.0; stopX    =       1; stepSizeX    =    1.0 ; xColumn = 1; break ; // just measure 
        case (REPEAT_MSR):          startX    =     1.0; stopX    =      10; stepSizeX    =    1.0 ; xColumn = 1; break ; // just measure 
        case (SWEEP_FREQ):          startX    =     100; stopX    =    6000; stepSizeX    =    100 ; xColumn = 2; xLbl = "rfFreq"           ; break ; // sweep freq MHZ
        case (SWEEP_OFFSET_FREQ):   startX    =     0.5; stopX    =     40; stepSizeX    =     0.5 ; xColumn = 5; xLbl = "nsdOffsetFreq"    ; break ; // sweep nsd offset freq MHZ
        case (SWEEP_TX_PWR):        startX    =    10.0; stopX    =  -100.0; stepSizeX    =   -1.0 ; xColumn = 3; xLbl = "rfLevel"          ; break ; // sweep TX pwr   
        case (SWEEP_RF_MSR_RANGE):  startX    =     0.0; stopX    =   -75.0; stepSizeX    =   -1.0 ; xColumn = 4; break ; // sweep rf msr range
    }
    //-----------------------------------------------------------
    // start sweep File 
    StringS     sweepFile     = StringS(__func__) + searchTypeU ;   //srcNsdSweep3

//sweepFile     = StringS(__func__) + searchType ;                    // srcNsdSweepnsdSearchTypeEnum::3
////sweepFile     = searchType.EnumS() ;                    // srcNsdSweepnsdSearchTypeEnum::3
//sweepFile     = StringS(__func__) + searchType.GetEnumName() ;      // srcNsdSweepnsdSearchTypeEnum
////sweepFile     = StringS(__func__) + nsdSearchType.GetEnumName();      
//
//cout << sweepFile << endl;
//return (testResult);







    GPFILE.SaveStreamHeader   (sweepFile , strBuff , persistanceOn); // write header
    GPFILE.StartDataBlock     (sweepFile , staggerData);

    stepI = 0;
SEARCHM.LinearSearchBegin   ( startX , stopX , stepSizeX , targetY , toleranceY , 1000);

    // resize data arrays
    searchMaxIndex  = (UnsignedS ) SEARCHM.dbgYMSa.GetSize() ;
//    s11_M_dba.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    
while (SEARCHM.searchNotDone){
                 
    switch (searchType){
        case (REPEAT_MSR||MEASURE_ONCE):       // just measure
            break ;    
        case (SWEEP_FREQ):       // sweep freq
            rfFreq      = SEARCHM.xForceValueMS [*si] *1MHz;
            break ;       
        case (SWEEP_OFFSET_FREQ):       // sweep freq
            nsdOffsetFreq = SEARCHM.xForceValueMS [*si] *1MHz;
            digCarrier    =  MATH.Abs  (loOffsetFreq + nsdOffsetFreq);
            break ;       
        case (SWEEP_TX_PWR):       // TX pwr
            rfLevel     = SEARCHM.xForceValueMS [*si];
            rfMsrRng    = rfLevel -8;  //-36; 
            break ;       
        case (SWEEP_RF_MSR_RANGE):  // sweep rfMsrRng
            rfMsrRng    = SEARCHM.xForceValueMS [*si];
            break ;       
        }

            RF.SetSource        (SRC,               rfLevel , rfFreq );
            RF.SetMeasureUser   (MSR_AB, RF_SCALAR, rfMsrRng, rfFreq   , loOffsetFreq , RF_FILTER_LOW_PASS , ifFilFreq        );
            RF.SetDigitizer     (MSR_AB, digFS , TOTAL_N , digFilFreq , RF_HIGH_PRECISION, 1 , RF_AVERAGE_UTP , 1    , digCarrier  , RF_IF_FREQUENCY , digIfFreq );  
    //      RF.SetDigitizer 	  (Pins,   digFS , 	N     , FilFreq    , 	Precision       ,Avg, AverageMode    , Loops,Carrier , 	FrequencyType , Frequency );

            RF.Prepare();            
            RF.ReadCalFactorsRF ( MSRA , rbRfCalF_A);  // read back rf cal factor
            RF.ReadCalFactorsRF ( MSRB , rbRfCalF_B);  // read back rf cal factor

            Wait_ms(20);          
ProfileTT::GetElapsedTime ();
            RF.StartMeasure (MSR_AB);        

            RF.ReadTimeDomain (MSRA, RF_DATA_RAW, timeMSaC_A, UTL_VOID);
            RF.ReadTimeDomain (MSRB, RF_DATA_RAW, timeMSaC_B, UTL_VOID);
            
            timeMSaC_A *= MATH.Pow( 10.0 , (rbRfCalF_A + SPLITTER_LOSS)/20. );  // apply calfactors
            timeMSaC_B *= MATH.Pow( 10.0 , (rbRfCalF_B + SPLITTER_LOSS)/20. );

            // calc NSD
//            NSD.NsdCplx (timeMSaC_A, timeMSaC_B, Ncorrel    , digFS, digFF, window_on, single_sideband, NSD_POWER_FFT             , pwrMSa    ); 
//              NsdCplx (time1_a   ,  time2_a  , correlations, sample_rate, vbw, window_on, single_sideband, return_what, return_array);
 
            sumPower = MATH.Sum ( pwrMSa.Slice(                       3 , (int)sumBin+2 ));
            sumPower+= MATH.Sum ( pwrMSa.Slice( (int)N-1 -(int)sumBin+1 , (int)N-1      ));

            pwrDBM    = CONV.VoltsTodBm(MATH.Sqrt(sumPower/2.),50.) ;
            pwrDBmHz  = pwrDBM - MATH.Log(msr_bw) * 10.0;
msrTime  = ProfileTT::GetElapsedTime ();

//            dBmHz_a.SetValue ( lvlI , pwrDBmHz ) ; // save NSD vs lvl


    // create results table
    //------------------------------------------
    GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(stepI)     , 6);

    GPFILE.AddCol (sweepFile, "rfFreq"    , rfFreq/1.0MHz );
    GPFILE.AddCol (sweepFile, "rfLevel"   , rfLevel       );
    GPFILE.AddCol (sweepFile, "rfMsrRng"  , rfMsrRng      );
    GPFILE.AddCol (sweepFile, "nsdOFreq"  , nsdOffsetFreq/1.0MHz );
        
    GPFILE.AddCol (sweepFile, "pwrDBmHz"  , pwrDBmHz      );

    GPFILE.AddCol (sweepFile, "rbRfCalA"  , rbRfCalF_A    );
    GPFILE.AddCol (sweepFile, "rbRfCalB"  , rbRfCalF_B    );

    GPFILE.AddCol (sweepFile, "msrTime"   , msrTime       );
    
    GPFILE.EndRow (sweepFile);

GPFILE.SaveDataBlock    (sweepFile, 1);

    // plot 
    //-----------------------------------------------
    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
    GPM.PlotLabel   ( 1, "NSD" , xLbl , "db" , "below");
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 6 , "" , "w lp" );


BrakeHere   (enableBreak);   
          
    ++stepI; //++;
    SEARCHM.SearchNext        ( pwrDBmHz );
}



    TimeToDbmComplex ( timeMSaC_A , pwrDbmMSaC_A ); 
    TimeToDbmComplex ( timeMSaC_B , pwrDbmMSaC_B ); 
// plot spectrum
PLOT.Basic      ( __func__   , "timeMSaC"      , "timeMSaC_A"    , timeMSaC_A  ); 
PLOT.Basic      ( __func__   , "timeMSaC"      , "timeMSaC_B"    , timeMSaC_B  ); 
PLOT.Basic      ( __func__   , "pwrDbmMSaC"    , "pwrDbmMSaC_A"  , pwrDbmMSaC_A  ); 
PLOT.Basic      ( __func__   , "pwrDbmMSaC"    , "pwrDbmMSaC_B"  , pwrDbmMSaC_B  ); 

// debug
//NSD.NsdCplx (timeMSaC_A, timeMSaC_B, Ncorrel    , digFS, digFF, window_on, single_sideband, NSD_POWER_SPECTRUM_DBM    , pwrDbmMSa ); 
//NSD.NsdCplx (timeMSaC_A, timeMSaC_B, Ncorrel    , digFS, digFF, window_on, single_sideband, NSD_POWER_SPECTRUM_DBM_HZ , pwrDbmHzMSa ); 

PLOT.Basic      ( __func__   , "NSD_POWER_FFT"               , "pwrMSa"       , pwrMSa     ); 
PLOT.Basic      ( __func__   , "NSD_POWER_SPECTRUM_DBM"      , "pwrDbmMSa"    , pwrDbmMSa  ); 
PLOT.Basic      ( __func__   , "NSD_POWER_SPECTRUM_DBM"      , "pwrDbmHzMSa"  , pwrDbmHzMSa); 





// calc stats
//---------------------------------------------  
FloatM1D    stat_a(5);    
//PrintStats      ("S11_Mag"      , 1 , s11_M_dba  , stat_a) ;


//    // plot 
//    //-----------------------------------------------
//    GPW.PlotLabel   ( 2, "S11_Phase" , " " , "radians" , "below");
//    GPW.PlotMS      ( 2, sweepFile  , xColumn , 6 , "" , "w lp" );



// disconnect 
    RF.Terminate   ( SRC );
    RF.Terminate   ( MSR_AB );

ProfileTT::SnapProfileTTime(__func__);

return (testResult);

}







