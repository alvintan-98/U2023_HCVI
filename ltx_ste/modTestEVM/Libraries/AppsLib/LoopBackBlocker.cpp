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
enum            blkrSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <blkrSpectrumPlotEnum> blkrSpectrumPlot; 


void        LoopBackBlocker      (PinM SRC, PinM MSR, FloatS  rfBlockLvl, FloatS  rfFreq  , BoolS persistanceOn , BoolS staggerData, blkrSpectrumPlot spectrumPlotType , BoolS enableBreak){ 
//---------------------------------------------------------------------------------
// dual site max

        StringS     plotName        = StringS(__func__);

const   BoolS       detailDlog      = false;    // to datalog all steps
const   BoolS       printRaw        = true;     // to print raw data table
        BoolS       printHdr        = true;

const   FloatS      rfLevelStart    = rfBlockLvl - 0dBm;
const   FloatS      rfLevelStop     = rfBlockLvl -100dBm;
const   FloatS      rfLevelStep     =   -5dB;  
const   FloatS      rfPad           =    0dB;  // 10.0
        UnsignedS   nLvlSteps       = 1 + (rfLevelStop - rfLevelStart )/ rfLevelStep;

        FloatS      rfMsrRng        = rfBlockLvl + 3.0;

static  StringS     rfSetup         = "blocker"; 
        FloatS      rfLevel         = rfLevelStart;
        FloatS      rfLevel1        = rfBlockLvl;
        FloatS      rfLevel2        = rfLevelStart;
        
        FloatS      rfFreq1         ;
        FloatS      rfFreq2         ;
        FloatS      deltaFreq       = 1.0MHz;

        UnsignedS   avgN            = 512;
        
        double      msrTime; 
        FloatM      msrTone1;
        FloatM      msrTone2;
        FloatM      rfLevel1ref;
        FloatM      rfLevel2ref;

        BoolS       debug           = true;
        
        FloatM1D    tone1MSa     (nLvlSteps);
        FloatM1D    tone2MSa     (nLvlSteps);
        FloatM1D    tone1ErrMSa     (nLvlSteps);
        FloatM1D    tone2ErrMSa     (nLvlSteps);
        FloatM1D    blockerDbcMSa   (nLvlSteps);
        FloatM1D    xLvlMSa         (nLvlSteps);
        FloatM1D    xyMSa           (nLvlSteps*2);
        FloatM1D    nanMSa(500 , __builtin_nan(""));
      
        FloatM1D    timeT1MSa;
        FloatM1D    timeMSa;
        FloatM1D    pwrMSa;
        FloatM1D    pwrDbmMSa1;
        FloatM1D    pwrDbmMSa2;
        FloatM1D    pwrDbmRawMSa;  

        FloatM      rbRfCalF  ;

        StringS     failBin     = "FAIL";
        StringS     portStr     = "";
        StringS     dlogStr     = "";
     
//        FloatS 			Fs          =	1.024MHz*8  ;//81.92MHz
        UnsignedS   N               = 4096; 
        UnsignedS   M               = 1101; 
        FloatS      rbw             = 1.0kHz;

    //-----------------------------------------------------------
    static  stringstream    strBuff;                // create string stream buffer
    strBuff << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify
    // start sweep File 
    StringS     sweepFile     = StringS(__func__)  ;
    GPFILE.SaveStreamHeader   (sweepFile , strBuff , persistanceOn); // write header
    GPFILE.StartDataBlock     (sweepFile , staggerData);

    // start spectrum File 
    StringS     pwrFile  = "BlockerSpectrum";
    strBuff.str("");                                // clear buffer
    GPFILE.SaveStreamHeader   (pwrFile   , strBuff , persistanceOn); // write header
    //-----------------------------------------------------------

//TIME.EnableSystemDelays () ; 
TIME.DisableSystemDelays() ;

    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_2TONE);
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE     );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.5);

    rfFreq1     = rfFreq - deltaFreq;
    rfFreq2     = rfFreq ;
    
    // level loop
    //---------------------------------
    for (UnsignedS lvlI = 0; lvlI<nLvlSteps; ++lvlI){   
        if (lvlI == 0)  rfLevel = rfLevelStart;
        else            rfLevel = rfLevel + rfLevelStep;

        UnsignedS nLineSeparators=1;
        if (lvlI == nLvlSteps) nLineSeparators = 2;

        rfLevel1    = rfBlockLvl;
        rfLevel2    = rfLevel;
        rfMsrRng    = rfBlockLvl+3.0;
        avgN        = GetRfAvgN  (rfLevel-35) ; // set avgN depending on rfLevel
        //avgN = 512;

        //setup rf source two tone
        RF.SetSource    (SRC, rfLevel1  , rfFreq1,    rfLevel2, rfFreq2);
        
        // measure tone1            
        RF.SetMeasure   (MSR, RF_SCALAR , rfMsrRng , rfFreq1, rbw, avgN);      
        //SetMeasure (Pins,Mode, MaxLevel,Frequency, ResBand,  Averages = 1, AverageMode = RF_AVERAGE_UTP, SyncMode = RF_SYNC_MODE_SYNCHRONOUS);

        RF.Prepare();
        Wait_ms(20);

    ProfileTT::GetElapsedTime ();
        RF.StartMeasure (MSR);        
        RF.ReadPower    (MSR, msrTone1, rfLevel1);
 
        // plot spectrum
        //--------------------------------------------
        if ( ( lvlI < 30 ) && ( spectrumPlotType >0 )) {
            bool        appendToFile=1;
            if ( lvlI==0 ) {appendToFile=0;}
            
            UnsignedS   nLineSeparators = UnsignedS(spectrumPlotType);
            FloatM1D    pwr_a;
              
            RF.ReadTimeDomain       ( MSR , RF_DATA_RAW                         , timeMSa       , UTL_VOID );        
            TimeToDbm       ( timeMSa   , pwr_a );//,  int (FF/FF));   
     
            RF.ReadCalFactorsRF (MSR, rbRfCalF );   // get rf cal factor
            pwr_a +=  rbRfCalF; 
            pwr_a.SetValue(0,-80);
            
            GPFILE.SaveData ( pwrFile+"_T1"   , pwr_a   , nLineSeparators , appendToFile); // spectrumPlotType 1=save stagger , 2=save overlay
            GPFILE.SaveData ( pwrFile+"_T1"   , nanMSa  , 0               , 1); 
        } 
        // measure tone2           
        RF.SetMeasure   (MSR, RF_SCALAR , rfMsrRng , rfFreq2, rbw, avgN);      

        Wait_ms(20);
        RF.StartMeasure (MSR);        
        RF.ReadPower    (MSR, msrTone2, rfLevel2);                    

    msrTime  = ProfileTT::GetElapsedTime ();

        if (rfLevel == 0dBm) {
            rfLevel1ref = msrTone1-rfLevel1;
            rfLevel2ref = msrTone2-rfLevel2;
        }
        
        
        tone1MSa.SetValue    ( lvlI , msrTone1);
        tone2MSa.SetValue    ( lvlI , msrTone2);

        tone1ErrMSa.SetValue    ( lvlI , msrTone1-rfLevel1);
        tone2ErrMSa.SetValue    ( lvlI , msrTone2-rfLevel2);
        
        // plot spectrum
        //--------------------------------------------
        if ( ( lvlI < 30 ) && ( spectrumPlotType >0 )) {
            bool        appendToFile=1;
            if ( lvlI==0 ) {appendToFile=0;}
            
            UnsignedS   nLineSeparators = UnsignedS(spectrumPlotType);
            FloatM1D    pwr_a;
            
    //        // measure both tones         
    //        RF.SetMeasure   (MSR, RF_SCALAR , rfMsrRng , rfFreq2-11KHz, rbw, avgN);      
    //        Wait_ms(2);
    //        RF.StartMeasure (MSR);        

            RF.ReadTimeDomain       ( MSR , RF_DATA_RAW                         , timeMSa       , UTL_VOID );        
            TimeToDbm       ( timeMSa   , pwr_a );//,  int (FF/FF));   
     
            RF.ReadCalFactorsRF (MSR, rbRfCalF );   // get rf cal factor
            pwr_a +=  rbRfCalF; 
            pwr_a.SetValue(0,-80);
            
            GPFILE.SaveData ( pwrFile   , pwr_a   , nLineSeparators , appendToFile); // spectrumPlotType 1=save stagger , 2=save overlay
            GPFILE.SaveData ( pwrFile   , nanMSa  , 0               , 1); 

            GPM.PlotLabel   ( 4, "blocker power spectrum" , "freq" , "pwr dbm");
            GPM.PlotMS      ( 4, pwrFile+"_T1"  , 0 , 1 , "powerSpectrum " , "w l" ,0);
            GPM.PlotMS      ( 4, pwrFile        , 0 , 1 , "powerSpectrum " , "w lp" );
        }

        // create results table
        //------------------------------------------
        GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(lvlI)     , 6);

        GPFILE.AddCol (sweepFile, "rfFreq1"    , rfFreq1/1.0MHz );
        GPFILE.AddCol (sweepFile, "rfFreq2"    , rfFreq2/1.0MHz );
        GPFILE.AddCol (sweepFile, "rfLevel1"   , rfLevel1 );
        GPFILE.AddCol (sweepFile, "rfLevel2"   , rfLevel2 );
        GPFILE.AddCol (sweepFile, "rfMsrRng"   , rfMsrRng      );

        GPFILE.AddCol (sweepFile, "msrTone1"   , msrTone1      );
        GPFILE.AddCol (sweepFile, "msrTone2"   , msrTone2      );

        GPFILE.AddCol (sweepFile, "T1absErr"   , msrTone1-rfLevel1     );
        GPFILE.AddCol (sweepFile, "T2absErr"   , msrTone2-rfLevel2     );

        GPFILE.EndRow (sweepFile);

        GPFILE.SaveDataBlock    (sweepFile, 1);

        // plot tones
        //-----------------------------------------------
        IntS        xColumn     = 5; 
        if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
        GPM.PlotLabel   ( 1, "measured tones" , "tone 2 " , "dbm " , "below");
        GPM.PlotMS      ( 1, sweepFile  , xColumn , 7 , "" , "w lp" , 0);
        GPM.PlotMS      ( 1, sweepFile  , xColumn , 9 , "" , "w lp"    );


// to look on vsa:
//-----------------------------------------------------
BrakeHere   (enableBreak);   


    }   // lvl    
    strBuff<< endl;         // add line separator
    GPFILE.SaveStream   (__func__ ,strBuff ,1);



    PLOT.Basic   (__func__, "blocker"   , "tone1"              , tone1MSa);    
    PLOT.Basic   (__func__, "tone2"     , "tone2"              , tone2MSa);

    PLOT.Basic   (__func__, "blocker_AbsErr"   , "tone1ErrMSa"              , tone1ErrMSa);    
    PLOT.Basic   (__func__, "tone2_AbsErr"   , "tone2ErrMSa"              , tone2ErrMSa);

    PLOT.Basic   (__func__, "blocker_RelErr"   , "tone1ErrMSa-rfLevel1ref"  , tone1ErrMSa-rfLevel1ref);
    PLOT.Basic   (__func__, "tone2_RelErr"   , "tone2ErrMSa-rfLevel2ref"  , tone2ErrMSa-rfLevel2ref);

}


void        LoopBack2Tone        (PinM SRC, PinM MSR, FloatS  tone1Lvl, FloatS  tone2Lvl, FloatS  rfFreq  ){ 
//---------------------------------------------------------------------------------
// dual site max

        StringS     plotName        = StringS(__func__);

const   BoolS       detailDlog      = false;    // to datalog all steps
const   BoolS       printRaw        = true;     // to print raw data table
        BoolS       printHdr        = true;

const   FloatS      rfPad           =    0dB;  // 10.0


static  StringS     rfSetup         = "twoTone"; 
        FloatS      rfLevel         = tone1Lvl;
        FloatS      rfLevel1        = tone1Lvl;
        FloatS      rfLevel2        = tone2Lvl;
        FloatS      rfMsrRng        = rfLevel1 + 1.;
        
        FloatS      rfFreq1         ;
        FloatS      rfFreq2         ;

        UnsignedS   avgN            = 512;
        
        double      msrTime; 
        FloatM      msrTone1;
        FloatM      msrTone2;
        FloatM      rfLevel1ref;
        FloatM      rfLevel2ref;
        

        FloatM      rbRfCalF  ;

        FloatS      digFS           =   102.4MHz/8;
        UnsignedS   digN            =   1024*16;       

        UnsignedS   N               = digN; 
        FloatS      FS              = digFS  ; 
        FloatS      FF              = FS/N;  
        FloatS      UTP             = 1./FF;
        FloatS      toneFreq        = 1.101MHz ;//3276*FF ; //10MHz;
        UnsignedS   toneM           = toneFreq*N/FS;
        FloatS      deltaFreq       = 1517*FF ; //1.0MHz;

        FloatS      lo_offset       = -digFS/4 ; //-digFS/4; //-FF*M  ; //-digFS/4;   //pos offset inverts the spectrum
        UnsignedS   M               = MATH.Abs(lo_offset)*N/FS;

        UnsignedS   digAvg        = 512;
        UnsignedS   digLoops      = 1;

        FloatS      awgFilFreq      =   50MHz;  // 10 50 
        FloatS      diplexerFreq    =    7MHz;  // 7 50 200
        FloatS      ifFilFreq       =   25MHz;  // 1 25 50 100 200
        FloatS      digFilFreq      =  200MHz;  // 200

        FloatM1D    pwrDbmMSa;
        FloatM1D    timeMSa         (N);       
        FloatM1D    pwr_a           (N/2);
        FloatM1D    pwrDbmRawMSa;
        FloatM1D    measuredTone_a;
        FloatM1D    nanMSa(500 , __builtin_nan(""));

    rfFreq1     = rfFreq;
    rfFreq2     = rfFreq - deltaFreq ;


cout<<endl
    <<left<<setw(FW*3) << "# rfFreq 1,2,delta"     <<right<<setw(FW) << rfFreq1/1MHz     <<right<<setw(FW) << rfFreq2/1MHz   <<right<<setw(FW) << deltaFreq/1MHz         << endl
    <<left<<setw(FW*3) << "# rfLevel1,2,rfMsrRng" <<right<<setw(FW) << rfLevel1        <<right<<setw(FW) << rfLevel2 <<right<<setw(FW) << rfMsrRng<< endl
    <<left<<setw(FW*3) << "# lo_offset_mhz"       <<right<<setw(FW) << lo_offset/1MHz   << endl
    <<left<<setw(FW*3) << "# FS_mhz"              <<right<<setw(FW) << digFS/1MHz       << endl
    <<left<<setw(FW*3) << "# N"                   <<right<<setw(FW) << digN             << endl
    <<left<<setw(FW*3) << "# FF"                  <<right<<setw(FW) << FF               << endl
    <<left<<setw(FW*3) << "# UTP"                 <<right<<setw(FW) << UTP              << endl
    <<left<<setw(FW*3) << "# M"                   <<right<<setw(FW) << M                << endl
    <<left<<setw(FW*3) << "# filters"             <<right<<setw(FW) << awgFilFreq/1MHz   <<right<<setw(FW) << diplexerFreq/1MHz <<right<<setw(FW) << ifFilFreq/1MHz <<right<<setw(FW) << digFilFreq/1MHz              << endl
;
//return ;//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT



TIME.EnableSystemDelays () ; 
//TIME.DisableSystemDelays() ;

//    //setup rf source two tone
//    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_2TONE);
//    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE     );
//    RF.ResolveSetup (rfSetup);
//    RF.SelectSetup  (rfSetup);
//    RF.SetTimeout   (0.5);
//   
//    RF.SetSource    (SRC, rfLevel1  , rfFreq1,    rfLevel2, rfFreq2);
//-----------------------------------------------------------------------

    RF.DefineSetup  (rfSetup, SRC,RF_SOURCE_CW);
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE     );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (UTP*avgN*2);

    //setup rf source cw
    RF.SetSource    (SRC, rfLevel1  , rfFreq1);

    RF.SetMeasureUser   (MSR, RF_SCALAR, rfMsrRng, rfFreq , lo_offset, RF_FILTER_LOW_PASS, ifFilFreq, diplexerFreq, RF_PERFORMANCE_HIGH_SNR      );
//    RF.SetMeasureUser   (MSR, RF_SCALAR, rfMsrRng, rfFreq +lo_offset , 0, RF_FILTER_BAND_PASS, ifFilFreq, diplexerFreq, RF_PERFORMANCE_HIGH_SNR      );
//    RF.SetMeasureUser   (MSR, RF_SCALAR, rfMsrRng, rfFreq +lo_offset , 0, RF_FILTER_LOW_PASS, ifFilFreq, diplexerFreq, RF_PERFORMANCE_HIGH_SNR      );
    RF.SetDigitizer     (MSR, digFS, digN, digFilFreq, RF_HIGH_PRECISION, avgN, RF_AVERAGE_UTP, digLoops, false);
//-----------------------------------------------------------------------

 
    RF.Prepare();
    rbRfCalF = GetRfCalFactor  (MSR);   // get rf cal factor

    Wait_ms(20);
    RF.StartMeasure     (MSR);
    RF.ReadTimeDomain   (MSR, RF_DATA_RAW  , timeMSa    , UTL_VOID);        

    TimeToDbm ( timeMSa , pwrDbmMSa ); 
    pwrDbmMSa   += rbRfCalF; 

//    measuredTone = pwrDbmMSa [M];

// plot spectrum
PLOT.Basic      ( __func__   , "timeMSa"        , "timeMSa"    , timeMSa  ); 
PLOT.Basic      ( __func__   , "pwrDbmMSa"      , "pwrDbmMSa"  , pwrDbmMSa  ); 




// disconnect 
    RF.Terminate   ( SRC );
    RF.Terminate   ( MSR );
 
ProfileTT::SnapProfileTTime(__func__);

}
