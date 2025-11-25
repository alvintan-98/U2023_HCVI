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
enum            tpSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <tpSpectrumPlotEnum> opSpectrumPlot; 
 
// create enum to control sweep 
enum            tpSearchTypeEnum  {MEASURE_ONCE,  REPEAT_MSR , SWEEP_FREQ, SWEEP_TX_PWR, SWEEP_RF_MSR_RANGE};
typedef EnumS  <tpSearchTypeEnum> tpSearchType; 

///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
 
TMResultM   TwoPortSweep (  tpSearchType searchType , BoolS persistanceOn , BoolS staggerData , BoolS enableBreak){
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

        FloatS      rbw             = 0kHz;
        IntS        avgN            = 64; // has to be at least 64 for rbw=0
        
        FloatM1D    timeMSa;
        FloatM1D    pwrDbmMSa;
        FloatM1D    pwrDbmRawMSa;

        FloatM1D    s11Ma  ;
        FloatM1D    s12Ma  ;
        FloatM1D    s21Ma  ;
        FloatM1D    s22Ma  ;
        FloatM1D    s11Pa  ;
        FloatM1D    s12Pa ;
        FloatM1D    s21Pa  ;
        FloatM1D    s22Pa  ;



    PinML        MSR1        = "RF01" ; 
    PinML        MSR2        = "RF02" ; 
    
    RF.DefineSetup  (rfSetup, MSR1 , MSR2 , RF_MEASURE_VECTOR );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.5);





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
    s11Ma.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s12Ma.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s22Ma.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s21Ma.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s11Pa.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s12Pa.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s22Pa.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
    s21Pa.Resize  ( searchMaxIndex , SV_CONTENT_LOSE);
   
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
        RF.SetMeasure2PortVector    (MSR1, MSR2, rfMsrRng, rfFreq, rbw, avgN);
        RF.Prepare();


        if (stepI==0){Wait_ms(20);}
        Wait_ms(3);
        RF.StartMeasure     (MSR1); 

        // results into M2D [0][1..8*nFreqs] data is sXY[0][s11X,s11Y, s21X,s21Y, ...]
        FloatM2D sXY  ;
        RF.Read2PortVector      (MSR1, MSR2, RF_VECTOR_CARTESIAN, sXY, UTL_VOID);
                       
msrTime = ProfileTT::GetElapsedTime ();

        FloatM1D sMP    = CONV.CartesianToPolar(sXY[0]) ;        // calc polar      
        FloatM1D sMP_db(8,0);
        for (short j = 0 ; j < 8; j=j+2){
            FloatM  magV =  sMP [j] ;
            sMP_db.SetValue(j   , 20.0 * MATH.Log( magV[*si] )) ;//mag db
            sMP_db.SetValue(j+1 , sMP [j+1]);                   //phase deg
        }



        s11Ma.SetValue  ( stepI , sMP_db[0]);
        s12Ma.SetValue  ( stepI , sMP_db[2]);
        s22Ma.SetValue  ( stepI , sMP_db[4]);
        s21Ma.SetValue  ( stepI , sMP_db[6]);
        s11Pa.SetValue  ( stepI , sMP_db[1]);
        s12Pa.SetValue  ( stepI , sMP_db[3]);
        s22Pa.SetValue  ( stepI , sMP_db[5]);
        s21Pa.SetValue  ( stepI , sMP_db[7]);
      

    // create results table
    //------------------------------------------
    GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(stepI)     , 6);

    GPFILE.AddCol (sweepFile, "rfFreq"    , rfFreq/1.0MHz );
    GPFILE.AddCol (sweepFile, "rfLevel"   , rfLevel       );
    GPFILE.AddCol (sweepFile, "rfMsrRng"  , rfMsrRng      );

    GPFILE.AddCol (sweepFile, "S11X"         , sXY[0][0]  );
    GPFILE.AddCol (sweepFile, "S11Y"         , sXY[0][1]  );
    GPFILE.AddCol (sweepFile, "S12X"         , sXY[0][2]  );
    GPFILE.AddCol (sweepFile, "S12Y"         , sXY[0][3]  );
    GPFILE.AddCol (sweepFile, "S21X"         , sXY[0][4]  );
    GPFILE.AddCol (sweepFile, "S21Y"         , sXY[0][5]  );
    GPFILE.AddCol (sweepFile, "S22X"         , sXY[0][6]  );
    GPFILE.AddCol (sweepFile, "S22Y"         , sXY[0][7]  );

    GPFILE.AddCol (sweepFile, "S11M"         , sMP_db[0]  );
    GPFILE.AddCol (sweepFile, "S11P"         , sMP_db[1]  );
    GPFILE.AddCol (sweepFile, "S12M"         , sMP_db[2]  );
    GPFILE.AddCol (sweepFile, "S12P"         , sMP_db[3]  );
    GPFILE.AddCol (sweepFile, "S21M"         , sMP_db[4]  );
    GPFILE.AddCol (sweepFile, "S21P"         , sMP_db[5]  );
    GPFILE.AddCol (sweepFile, "S22M"         , sMP_db[6]  );
    GPFILE.AddCol (sweepFile, "S22P"         , sMP_db[7]  );
    
    GPFILE.EndRow (sweepFile);

GPFILE.SaveDataBlock    (sweepFile, 1);


    // plot 
    //-----------------------------------------------
    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
    GPM.PlotLabel   ( 1, "two port Mag" , " " , "db" , "below");
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 13 , "S11_" , "w lp", 0 );
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 15 , "S12_" , "w lp", 0 );
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 17 , "S21_" , "w lp", 0 );
    GPM.PlotMS      ( 1, sweepFile  , xColumn , 19 , "S22_" , "w lp"    );


// to look on vsa:
//-----------------------------------------------------
BrakeHere   (enableBreak);   
          
    ++stepI; //++;
    SEARCHM.SearchNext        ( sMP_db[2]);
}

PLOT.Basic      ( __func__   , "twoPortMag"    , "s11Ma"   , s11Ma  ); 
PLOT.Basic      ( __func__   , "twoPortMag"    , "s12Ma"   , s12Ma  ); 
PLOT.Basic      ( __func__   , "twoPortMag"    , "s21Ma"   , s22Ma  ); 
PLOT.Basic      ( __func__   , "twoPortMag"    , "s22Ma"   , s21Ma  ); 

PLOT.Basic      ( __func__   , "twoPortPhase"    , "s11Pa"   , s11Pa  ); 
PLOT.Basic      ( __func__   , "twoPortPhase"    , "s12Pa"   , s12Pa  ); 
PLOT.Basic      ( __func__   , "twoPortPhase"    , "s21Pa"   , s22Pa  ); 
PLOT.Basic      ( __func__   , "twoPortPhase"    , "s22Pa"   , s21Pa  ); 


// calc stats
//---------------------------------------------  
FloatM1D    stat_a(5);    
PrintStats      ("S11M"      , 1 , s11Ma  , stat_a) ;
PrintStats      ("S12M"      , 0 , s12Ma  , stat_a) ;
PrintStats      ("S22M"      , 0 , s21Ma  , stat_a) ;
PrintStats      ("S21M"      , 0 , s22Ma  , stat_a) ;


    // plot 
    //-----------------------------------------------
    GPM.PlotLabel   ( 2, "two port Phase" , " " , "degrees" , "below");
    GPM.PlotMS      ( 2, sweepFile  , xColumn , 14 , "S11_" , "w lp", 0 );
    GPM.PlotMS      ( 2, sweepFile  , xColumn , 16 , "S12_" , "w lp", 0 );
    GPM.PlotMS      ( 2, sweepFile  , xColumn , 18 , "S21_" , "w lp", 0 );
    GPM.PlotMS      ( 2, sweepFile  , xColumn , 20 , "S22_" , "w lp"    );



// disconnect 
    RF.Terminate   ( MSR1 );
    RF.Terminate   ( MSR2 );

ProfileTT::SnapProfileTTime(__func__);

return (testResult);

}







