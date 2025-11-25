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
enum            opSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <opSpectrumPlotEnum> opSpectrumPlot; 
 
// create enum to control sweep 
enum            opSearchTypeEnum  {MEASURE_ONCE,  REPEAT_MSR , SWEEP_FREQ, SWEEP_TX_PWR, SWEEP_RF_MSR_RANGE};
typedef EnumS  <opSearchTypeEnum> opSearchType; 

///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
 
TMResultM   OnePortSweep (  opSearchType searchType , BoolS persistanceOn , BoolS staggerData , BoolS enableBreak){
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

    TMResultM   testResult  = TM_PASS;


        StringS     rfSetup         = "1port"; 

        FloatS      rfLevel         = -10dBm  ;   
        FloatS      rfFreq          = 3GHz; 
        FloatS      rfMsrRng        = rfLevel +0.0; 
        FloatS      rfSrcRng        = 0.0; 
        FloatS      rfSrcLock       = 0.0; 
        FloatS      driverRange     = 0.0;
 
        double      msrTime; 
        FloatM      minTimeMS;
        FloatM      maxTimeMS;

        SiteIter    si = LoadedSites.Begin();  // first loaded site


        FloatS      rbw             = 0kHz;
        IntS        avgN            = 64; // has to be at least 64 for rbw=0
        
        FloatM1D    timeMSa;
        FloatM1D    pwrDbmMSa;
        FloatM1D    pwrDbmRawMSa;

        FloatM1D    s11_M_dba  ;
        FloatM1D    s11_P_dba  ;
        FloatM1D    s11_RL_a   ;
        FloatM1D    s11_VSWR_a ;

        FloatM1D    s11_XY    ;
        FloatM1D    s11_MP    ;
        FloatM1D    s11_MPdb  ;
        FloatM1D    s11_rl    ;
        FloatM1D    s11_vswr  ;
        FloatM      s11_RL    ;
        FloatM      s11_VSWR  ;

        FloatM1D    s11_XYR    ;
        FloatM1D    s11_MPR    ;
        FloatM1D    s11_MPdbR  ;
        FloatM1D    s11_rlR    ;
        FloatM1D    s11_vswrR  ;
        FloatM      s11_RLR    ;
        FloatM      s11_VSWRR  ;

    PinM        SRC         = "RF01" ; // NOT USED
    PinM        MSR         = "RF02" ; 
    
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE_VECTOR );
//  RF.DefineSetup  (rfSetup, MSR, RF_MEASURE_VECTOR , RF_GEN_SPLIT);
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.2);





//--------------------------------------------------------------------------------------
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify
strBuff 
    <<left<<setw(FW*3) << "# rfFreq, level"       <<right<<setw(FW) << rfFreq   /1MHz   <<right<<setw(FW) << rfLevel                        << endl
;
//--------------------------------------------------------------------------------------

 
//---------------------------------------------------------------------------------------------------
//  measure 
//---------------------------------------------------------------------------------------------------
    switch (searchType){
        case (MEASURE_ONCE):        startX    =     1.0; stopX    =       1; stepSizeX    =    1.0 ; xColumn = 1; break ; // just measure 
        case (REPEAT_MSR):          startX    =     1.0; stopX    =      10; stepSizeX    =    1.0 ; xColumn = 1; break ; // just measure 
        case (SWEEP_FREQ):          startX    =     100; stopX    =    6000; stepSizeX    =    10 ; xColumn = 2; break ; // sweep freq MHZ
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
    s11_M_dba.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s11_P_dba.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s11_RL_a.Resize   ( searchMaxIndex , SV_CONTENT_LOSE);
    s11_VSWR_a.Resize ( searchMaxIndex , SV_CONTENT_LOSE);
    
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

        //setup rf
        RF.SetMeasure1PortVector   (MSR, rfMsrRng, rfFreq, rbw, avgN);      
        RF.Prepare();


        if (stepI==0){Wait_ms(20);}
        Wait_ms(2);
        RF.StartMeasure     (MSR);
                
         // calibrated readback                        
        RF.Read1PortVector (MSR, RF_VECTOR_CARTESIAN    ,   s11_XY   , UTL_VOID);
     msrTime         = ProfileTT::GetElapsedTime ();
        RF.Read1PortVector (MSR, RF_VECTOR_POLAR        ,   s11_MP   , UTL_VOID);
        RF.Read1PortVector (MSR, RF_VECTOR_LOG_POLAR    ,   s11_MPdb , UTL_VOID);
        RF.Read1PortVector (MSR, RF_VECTOR_RETURN_LOSS  ,   s11_rl   , UTL_VOID);
        RF.Read1PortVector (MSR, RF_VECTOR_VSWR         ,   s11_vswr , UTL_VOID);
        s11_RL      = s11_rl    [0]; // readback hast to be array WTF?
        s11_VSWR    = s11_vswr  [0];

        s11_M_dba.SetValue  ( stepI , s11_MPdb [0]);
        s11_P_dba.SetValue  ( stepI , s11_MPdb [1]);
        s11_RL_a.SetValue   ( stepI , s11_RL      );
        s11_VSWR_a.SetValue ( stepI , s11_VSWR    );
       

    // create results table
    //------------------------------------------
    GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(stepI)     , 6);

    GPFILE.AddCol (sweepFile, "rfFreq"    , rfFreq/1.0MHz );
    GPFILE.AddCol (sweepFile, "rfLevel"   , rfLevel       );
    GPFILE.AddCol (sweepFile, "rfMsrRng"  , rfMsrRng      );

    GPFILE.AddCol (sweepFile, "S11_Mag"       , s11_MPdb [0]   );
    GPFILE.AddCol (sweepFile, "S11_Pha"       , s11_MPdb [1]   );
    GPFILE.AddCol (sweepFile, "s11_RL"        , s11_RL         );
    GPFILE.AddCol (sweepFile, "s11_VSWR"      , s11_VSWR       );
    
    GPFILE.EndRow (sweepFile);

GPFILE.SaveDataBlock    (sweepFile, 1);



    // plot 
    //-----------------------------------------------
    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
    GPM.PlotLabel   ( 1, "S11 Mag" , " " , "db" , "below");
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 5 , "" , "w lp" );

//    // plot spectrum
//    //--------------------------------------------
//    if ( ( stepI < 20 ) && ( spectrumPlotType >0 )) {
//        bool        appendToFile=1;
//        if ( stepI==0 ) {appendToFile=0;}
//        
//        UnsignedS   nLineSeparators = UnsignedS(spectrumPlotType);
//           
////        TimeToDbmComplex( cplx      , pwr_a,  int (100KHz/FF));   
////        TimeToDbm       ( timeMSa   , pwr_a,  int (100KHz/FF));   
//        TimeToDbm       ( timeMSa   , pwr_a,  int (FF/FF));   
//        pwr_a +=  rbRfCalF; 
//        
//        GPFILE.SaveData ( pwrFile   , pwr_a   , nLineSeparators , appendToFile); // spectrumPlotType 1=save stagger , 2=save overlay
//        GPFILE.SaveData ( pwrFile   , nanMSa  , 0               , 1); 
//
//        GPW.PlotLabel   ( 4, "tx power spectrum" , "freq" , "pwr dbm");
//        GPW.PlotMS      ( 4, pwrFile  , 0 , 1 , "powerSpectrum " , "w l" );
//    }

// to look on vsa:
//-----------------------------------------------------
BrakeHere   (enableBreak);   
          
    ++stepI;//++;
    SEARCHM.SearchNext        ( s11_RL );
}

PLOT.Basic      ( __func__   , "S11_Mag"    , "s11_M_dba"   , s11_M_dba  ); 
PLOT.Basic      ( __func__   , "S11_Phase"  , "s11_P_dba"   , s11_P_dba  ); 
PLOT.Basic      ( __func__   , "s11_RL"     , "s11_RL_a"    , s11_RL_a   ); 
PLOT.Basic      ( __func__   , "s11_VSWR"   , "s11_VSWR_a"  , s11_VSWR_a ); 


// calc stats
//---------------------------------------------  
FloatM1D    stat_a(5);    
PrintStats      ("S11_Mag"      , 1 , s11_M_dba  , stat_a) ;
PrintStats      ("S11_Phase"    , 0 , s11_P_dba  , stat_a) ;
PrintStats      ("s11_RL"       , 0 , s11_RL_a   , stat_a) ;
PrintStats      ("s11_VSWR"     , 0 , s11_VSWR_a , stat_a) ;



    // plot 
    //-----------------------------------------------
    GPM.PlotLabel   ( 2, "S11_Phase" , " " , "radians" , "below");
    GPM.PlotMS      ( 2, sweepFile  , xColumn , 6 , "" , "w lp" );



// disconnect 
    RF.Terminate   ( SRC );
    RF.Terminate   ( MSR );

ProfileTT::SnapProfileTTime(__func__);

return (testResult);

}







