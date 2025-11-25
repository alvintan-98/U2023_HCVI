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
enum            filSpectrumPlotEnum { NO_PLOT, STAGGERED, OVERLAY};
typedef EnumS  <filSpectrumPlotEnum> filSpectrumPlot; 

enum            ifFilEnum { IF_1MHzBP, IF_25MHzLP, IF_50MHzLP, IF_100MHzLP, IF_200MHzLP};
typedef EnumS  <ifFilEnum> ifFil; 

enum            diplexFilEnum { DIP_7MHzLP, DIP_50MHzLP, DIP_200MHzLP};
typedef EnumS  <diplexFilEnum> diplexFil; 

enum            digFilEnum { DIG_200MHzLP};
typedef EnumS  <digFilEnum> digFil; 


//////////////////////////////////////////////////////////////////////////////////////////



void    LoopBackFilter (PinM SRC, PinM MSR, ifFil ifFilterI, diplexFil diplexFilI ){  
//---------------------------------------------------------------------------------------------------                                       
                                        
UnsignedS   digOVS =  4;
UnsignedS   mOVS   = 1;//16
                                      
StringS     plotName =  __func__ ;   

FloatS      ifFilFreq;
FloatS      diplexerFreq;
FloatS      digFilFreq  = 200MHz;

FloatS  minLoOffsetFreq;
FloatS  maxLoOffsetFreq;

BoolS   persistanceOn   = false;
BoolS   staggerData     = true;



plotName ="";
    switch ( diplexFilI ){
        case (DIP_7MHzLP  ): diplexerFreq =   7MHz ; plotName ="dip__7"  ; break ; 
        case (DIP_50MHzLP ): diplexerFreq =  50MHz ; plotName ="dip_50"  ; break ; 
        case (DIP_200MHzLP): diplexerFreq = 200MHz ; plotName ="dip200"  ; break ; 
    }


// maxLoOffsetFreq = ifFilFreq*1.4
    switch ( ifFilterI ){
        case (IF_1MHzBP  ): ifFilFreq =   1MHz; minLoOffsetFreq =   0.85MHz; maxLoOffsetFreq =   1.25MHz; digOVS =   4 ; mOVS =  1   ; plotName +="_if__1Mhz"; break ; // supports diplexer 7 50 200
        case (IF_25MHzLP ): ifFilFreq =  25MHz; minLoOffsetFreq =   0.10MHz; maxLoOffsetFreq =  35.0MHz;  digOVS =  64 ; mOVS = 64*4 ; plotName +="_if_25Mhz"; break ; // supports diplexer 7 50 200
        case (IF_50MHzLP ): ifFilFreq =  50MHz; minLoOffsetFreq =   0.10MHz; maxLoOffsetFreq =  70.0MHz;  digOVS = 256 ; mOVS =256*4 ; plotName +="_if_50Mhz"; break ; // supports diplexer   50 200
        case (IF_100MHzLP): ifFilFreq = 100MHz; minLoOffsetFreq =   0.10MHz; maxLoOffsetFreq = 140.0MHz;  digOVS = 256 ; mOVS =256*4 ; plotName +="_if100Mhz"; break ; // supports diplexer      200
        case (IF_200MHzLP): ifFilFreq = 200MHz; minLoOffsetFreq =   0.10MHz; maxLoOffsetFreq = 240.0MHz;  digOVS = 512 ; mOVS =512*2 ; plotName +="_if200Mhz"; break ; // supports diplexer      200
    }



        SiteIter    si              = LoadedSites.Begin();  // first loaded site
        SiteIter    asi             = ActiveSites.Begin();  // first active site
        int         nLoadedSites    = LoadedSites.GetNumSites();
        int         nActiveSites    = ActiveSites.GetNumSites();

        IntS        firstMSCol      = 5;            // first multisite column
        IntS        evmColumn       = firstMSCol + nLoadedSites*3; 
        IntS        xColumn         = 1; 
 
 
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
        UnsignedS   searchTypeU = 1 ; //UnsignedS(searchType) ;

    UnsignedS   stepI;

    TMResultM   testResult  = TM_PASS;

                                
//---------------------------------------------------------------------------------
        BoolS       usePlotter      = "usePlotter";
        BoolS       saveGplotDdata  = "saveGplotDdata";

const   BoolS       detailDlog      = true;     // to datalog all results
const   BoolS       printRaw        = true;     // to print raw data table
        BoolS       printHdr        = true;
      
static  StringS     rfSetup         = "cw"; 
const   FloatS      rfPad           =    0dB;  // 10.0

        FloatS      rfLevel         = -10dBm;
        FloatS      rfFreq          =   1GHz; 
        FloatS      rfMsrRng        = rfLevel-rfPad; 
        FloatS      loOffsetFreq    =  1.101MHz; 
        FloatS      bbFreq          =  1.101MHz;    
        FloatS      rbw             =  1.0kHz;

        IntS        avgN            = 1;
        IntS        tnumI           = 0;
        BoolS       debug           = false;
        BoolS       firstWait       = true;
        
        FloatM      rbRfCalF;
        FloatM      rbRfCalF1;
        FloatM      ifCalFact;
     
        FloatM      measuredMS;
        FloatM      refMeasMS;
        FloatM      rawMeasMS;
        double      msrTime; 
        
        FloatS      digFs       =   1.024MHz*digOVS;
        UnsignedS   digN;
        if   (digOVS<=128){digN = 1024*digOVS;}
        else              {digN = 1024*128;}
        UnsignedS   digM        =   1101;
        FloatS      digRBW      =   digFs/digN;
//    FloatS      digFilFreq  =   digFs*0.4;


//--------------------------------------------------------------------------------------
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify
strBuff <<left <<setw(FW*2)<< "# diplexerFreq"  <<right<<setw(FW)<< diplexerFreq/1.0MHz     << endl
        <<left <<setw(FW*2)<< "# ifFilFreq"     <<right<<setw(FW)<< ifFilFreq   /1.0MHz     << endl
        <<left <<setw(FW*2)<< "# digFilFreq"    <<right<<setw(FW)<< digFilFreq  /1.0MHz     << endl
        <<left <<setw(FW*2)<< "# digOVS"        <<right<<setw(FW)<< digOVS                  << endl
        <<left <<setw(FW*2)<< "# digFs"         <<right<<setw(FW)<< digFs/1.0MHz            << endl
        <<left <<setw(FW*2)<< "# digN"          <<right<<setw(FW)<< digN                    << endl
        <<left <<setw(FW*2)<< "# digRBW"        <<right<<setw(FW)<< digRBW                  
        << endl;
//--------------------------------------------------------------------------------------
    //-----------------------------------------------------------
    // start sweep File 
    StringS     sweepFile     = StringS(__func__) + searchTypeU ;
    GPFILE.SaveStreamHeader   (sweepFile , strBuff , persistanceOn); // write header
    GPFILE.StartDataBlock     (sweepFile , staggerData);

    // start spectrum File 
    StringS     pwrFile  = "FilterSpectrum";
    strBuff.str("");                                // clear buffer
    GPFILE.SaveStreamHeader   (pwrFile   , strBuff , persistanceOn); // write header
    //-----------------------------------------------------------
 
//    return; //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

        FloatM1D    timeMSa     (digN);
        FloatM1D    pwrMSa      (digN/2+1, -13. );
        
        FloatM1D    wbifCalMSa  (digN+10, -13. );
        FloatM1D    wbifRawMSa  (digN+10, -13. );
        FloatM1D    mErrMSa     (digN+10,   0. );

 
        FloatM1D    pwrDbmMSa;
        FloatM1D    pwrDbmRawMSa;

        UnsignedS   sPort;
        UnsignedS   mPort;
        StringS     failBin     = "FAIL";
        StringS     portStr     = "";
        StringS     dlogStr     = "";

//TIME.EnableSystemDelays () ; 
TIME.DisableSystemDelays() ;

     
    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_CW);
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.2);



        // measure reference level
        //---------------------------------
        RF.SetSource    (SRC,             rfLevel   , rfFreq);
        RF.SetMeasure   (MSR, RF_SCALAR , rfLevel-0., rfFreq, rbw, avgN, RF_AVERAGE_UTP);      
        RF.Prepare();

        Wait_ms(30);  
        RF.StartMeasure (MSR);        
        RF.ReadPower    (MSR, refMeasMS, rfLevel); // save reference measured level, wbif measure should match this   



        // sweep filter wbif measurement   
        //----------------------------------------          

        UnsignedS      mI;
        UnsignedS      msrI=0;
        for (UnsignedS nI =  mOVS; nI <= digN-mOVS ; nI = nI + mOVS ){  //       lp filter

            UnsignedS stupidN = digN/2;                                
            if (nI <  stupidN) { mI = digN/2 - nI; loOffsetFreq = -1.0* mI*digRBW;  } // measure LO offset frequency below rf_freq
            else               { mI = nI - digN/2; loOffsetFreq = +1.0* mI*digRBW;  } // measure LO offset frequency above rf_freq


            if (MATH.Abs(loOffsetFreq)<          0.1MHz) continue; // min lo offset
            if (MATH.Abs(loOffsetFreq)>          240MHz) continue; // max lo offset                
            if (MATH.Abs(loOffsetFreq)< minLoOffsetFreq) continue; // min requested lo offset
            if (MATH.Abs(loOffsetFreq)> maxLoOffsetFreq) continue; // max requested lo offset

// cout<<right<<setw(FW)<< nI
//     <<right<<setw(FW)<< mI
//     <<right<<setw(FW)<< nI + digN/2
//     <<right<<setw(FW)<< digN
//     <<right<<setw(FW+2)<< loOffsetFreq/1kHz
//     <<endl;
                       

// !!! has problems with this syntax CRAPOLA 
//            if (ifFilFreq == 1MHz) RF.SetMeasureUser   (MSR, RF_SCALAR , rfLevel, rfFreq, loOffsetFreq , RF_FILTER_BAND_PASS  , ifFilFreq   , diplexerFreq) ;      
//            else                   RF.SetMeasureUser   (MSR, RF_SCALAR , rfLevel, rfFreq, loOffsetFreq , RF_FILTER_LOW_PASS   , ifFilFreq   , diplexerFreq) ; 

// !!! but not with this !! CRAPOLA 
            if (ifFilFreq == 1MHz) RF.SetMeasureUser   (MSR, RF_SCALAR , rfLevel, rfFreq+loOffsetFreq , 0 , RF_FILTER_BAND_PASS  , ifFilFreq   , diplexerFreq) ;      
            else                   RF.SetMeasureUser   (MSR, RF_SCALAR , rfLevel, rfFreq+loOffsetFreq , 0 , RF_FILTER_LOW_PASS   , ifFilFreq   , diplexerFreq) ; 


            RF.SetDigitizer     (MSR, digFs , digN , digFilFreq , RF_LOW_PRECISION , avgN , RF_AVERAGE_UTP, 1, false);
            RF.Prepare();
            if (firstWait) { Wait_ms(10);   firstWait = false;}

            RF.ReadCalFactorsRF (MSR , rbRfCalF );  // read back rf cal factor
            ++msrI;  //++;

            Wait_ms(3);  
ProfileTT::GetElapsedTime ();
            RF.StartMeasure     (MSR);
//?? CRAPOLA
//Error: Invalid scalar measure IF frequency response delta gain calfactor
//Brick: 2
//Module: 1
//Digitizer: 1
//Frequency: 2.7489e+07
//Flow: mainFlow, SubFlowInstance: onStartFlow__0, TestGroup: LoopbackTG, Block: Block4(2), Test Method: LoopBackFilter
//?? CRAPOLA

            // read back calibrated in dBm
            RF.ReadFrequencyDomain  ( MSR,  RF_LOG_DBM  , RF_DATA_CALIBRATED , pwrDbmMSa    , UTL_VOID );
            measuredMS      = pwrDbmMSa    [mI];     // in calibrated dbm 
msrTime  = ProfileTT::GetElapsedTime ();

PLOT.Basic      (plotName    , plotName         , "spetrum"  , pwrDbmMSa  );  

        if (1){
            // read back raw and apply rfCalF to get calibrated in dBm without IF factor
            RF.ReadFrequencyDomain  ( MSR,  RF_LOG_DBM  , RF_DATA_RAW        , pwrDbmRawMSa , UTL_VOID );
            pwrDbmRawMSa   += rbRfCalF;              // in calibrated dbm
            rawMeasMS       = pwrDbmRawMSa [mI];     // in calibrated dbm 
//            // CRAPOLA
//            rawMeasMS       = MATH.Max (pwrDbmRawMSa);     // READBACK deshuffle os broken!!!
PLOT.Basic      (__func__    , "pwrDbmRawMSa"    , "pwrDbmRawMSa"   , pwrDbmRawMSa  );  

        }else{
            // read back raw, and convert to dBm
            RF.ReadTimeDomain       ( MSR , RF_DATA_RAW , timeMSa   , UTL_VOID );        
            pwrMSa          = MATH.PowerFFT(timeMSa);
            rawMeasMS       = MATH.Log( pwrMSa [mI] *10.0) *10.0 + rbRfCalF;     // in calibrated dbm 
PLOT.Basic      (__func__    , "timeMSa"   , "timeMSa"  , timeMSa  );  
PLOT.Basic      (__func__    , "pwrMSa"    , "pwrMSa"   , pwrMSa  );  
        }


           
            ifCalFact     = measuredMS - rawMeasMS ; // get if calfc from calibrated -raw

            //set display arrays
            wbifCalMSa.SetValue ( nI, measuredMS ) ;
            wbifRawMSa.SetValue ( nI, rawMeasMS  );
            mErrMSa.SetValue    ( nI, measuredMS-refMeasMS ); // relative error       

            Wait_ms(0);  //BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB


    // create results table
    //------------------------------------------
//    GPFILE.AddCol (sweepFile, "stepI"     , UnsignedS(stepI)     , 6);

    GPFILE.AddCol (sweepFile, "rfFreq"    , rfFreq/1.0MHz );
    GPFILE.AddCol (sweepFile, "rfLevel"   , rfLevel );

    GPFILE.AddCol (sweepFile, "loOfFreq"  , loOffsetFreq /1.0kHz , 14);
    GPFILE.AddCol (sweepFile, "mI"        , mI             );
      
    GPFILE.AddCol (sweepFile, "refdBm"    , refMeasMS      );
    GPFILE.AddCol (sweepFile, "measDbm"   , measuredMS      );
    GPFILE.AddCol (sweepFile, "measErr"   , measuredMS - refMeasMS      );

    GPFILE.AddCol (sweepFile, "rawDbm"    , rawMeasMS);
    GPFILE.AddCol (sweepFile, "rawErr"    , rawMeasMS  - refMeasMS);

    GPFILE.AddCol (sweepFile, "ifCalFac"  , ifCalFact);
    GPFILE.AddCol (sweepFile, "rbRfCalF"  , rbRfCalF);


    GPFILE.EndRow (sweepFile);

GPFILE.SaveDataBlock    (sweepFile, 1);

}

            PLOT.Basic      (plotName    , plotName + CONV.FloatToString(rfFreq/1.0MHz)+"MHz"         , "calibrated"  , wbifCalMSa  );  

            PLOT.Basic      (plotName    , plotName + CONV.FloatToString(rfFreq/1.0MHz)+"MHz"         , "calibrated"  , wbifCalMSa  );  
            PLOT.Basic      (plotName    , plotName + CONV.FloatToString(rfFreq/1.0MHz)+"MHz"         , "raw"         , wbifRawMSa  );  
            PLOT.Basic      (plotName+"E", plotName + CONV.FloatToString(rfFreq/1.0MHz)+"MHz"+"_error", "error"       , mErrMSa     );  
            Wait_ms(0);  //BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB
  
  
 xColumn = 3; //LO offset freq

    // plot 
    //-----------------------------------------------
    if (!staggerData) {xColumn = 0;} // set x to 0 for non stagger
    GPM.PlotLabel   ( 1, plotName+" Filter measured response" , "LO offset freq " , "dbm" , "below");
    GPM.PlotMS      ( 1, sweepFile  , xColumn, firstMSCol + nLoadedSites*1 , "calibrated" , "w l",0 );
    GPM.PlotMS      ( 1, sweepFile  , xColumn, firstMSCol + nLoadedSites*3 , "raw"        , "w l"   );
 
    GPM.PlotLabel   ( 2, plotName+" Filter response error"    , "LO offset freq " , "db" , "below");
    GPM.PlotMS      ( 2, sweepFile  , xColumn, firstMSCol + nLoadedSites*2 , "calibrated" , "w l",0 );
    GPM.PlotMS      ( 2, sweepFile  , xColumn, firstMSCol + nLoadedSites*4 , "calibrated" , "w l"   );

    GPM.PlotLabel   ( 3, plotName+" Filter response error" , "bin " , "db" , "below");
    GPM.PlotMS      ( 3, sweepFile  , 4 , firstMSCol + nLoadedSites*2 , "measErr" , "w l",0 );
    GPM.PlotMS      ( 3, sweepFile  , 4 , firstMSCol + nLoadedSites*4 , "rawErr"  , "w l"   );

    GPM.PlotLabel   ( 4, plotName+" Filter if calFactors" , "LO offset freq " , "db" , "below");
    GPM.PlotMS      ( 4, sweepFile  , xColumn , firstMSCol + nLoadedSites*5 , "ifCalFactor"        , "w l");

// disconnect 
    RF.Terminate   ( SRC );
    RF.Terminate   ( MSR );

ProfileTT::SnapProfileTTime(__func__);
}




