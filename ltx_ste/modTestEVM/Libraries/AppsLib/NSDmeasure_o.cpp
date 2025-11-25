#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

#include "other.h"

#include "Unison.h"
#include "ModDemod.h"
#include "PlotWrapper.h"

#include "SearchMod.h"
#include "profileTT.h"
#include "RF_math.h"

#include "GNUPlotMod.h"
#include "GNUPlotFile.h"
//#include "GNUPlotW.h"


#define FW               10   // field width for cout
#define HW               30   // header field width for cout


void    SimMeasureNsd   () {
//----------------------------------------------------------------------------------
//ProfileTT::SnapProfileTTime(StringS(__func__) + "_begin");
//
//    FloatS DIG_MAX_RATE     = 105MHz;
//    FloatS CARRIER_OFFSET   = 10MHz;
//    FloatS INTEGRATION_BW   = 3MHz;
//    
//    UnsignedS   N           = 4096;
//    FloatS      FS          = 4.096MHz;
//    FloatS      FF          = FS/(double)N;
//    FloatS      DIG_FILTER  = 22MHz;
//    
//    FloatS      IF_FREQ     = 0.0;
//    FloatS      DIG_IF      = 0.0MHz;
//    FloatS      DIG_CARRIER = IF_FREQ + CARRIER_OFFSET;
//
//    UnsignedS   AVERAGES    = 500;
//    
//    FloatM      SRC_LVL     = 0.0;
//    FloatM      MSR_LVL     = SRC_LVL;
//    FloatS      SRC_FREQ    = 1GHz;
//    
//    FloatS      IF_FILTER   = 25MHz;
//    
//    
////////////////////////////////////
//    
//    PinM SRC_PIN  = "RF3";
//    PinM MSR_PIN1 = "RF1";
//    PinM MSR_PIN2 = "RF2";
//     
//    FloatM1D CplxCaptureArray1  (N*AVERAGES*2, 0.0);
//    FloatM1D CplxCaptureArray2  (N*AVERAGES*2, 0.0);
//    FloatM1D PowerSpecXcorr     (N);
//    
//    
//   // VSA.SourceCw("CW",SRC_PIN,SRC_LVL,SRC_FREQ);
//   // VSA.RfCaptureDual("DualMeasure", MSR_PIN1, MSR_PIN2, MSR_LVL, SRC_FREQ, FS,N, -IF_FREQ, DIG_CARRIER, IF_FILTER, DIG_FILTER, CplxCaptureArray1, CplxCaptureArray2);
//
//    FloatM1D iary   (N*AVERAGES);
//    FloatM1D qary   (N*AVERAGES);
//    
//    iary = MATH.SineBin (N*AVERAGES, FloatS(1.0), UnsignedS((int)AVERAGES*10), FloatS(0.0), BoolS(false));
//    qary = 0.0;
//ProfileTT::SnapProfileTTime(StringS(__func__) + "_make IQ array");
//
//    VP.Pick(iary, 0, 1, CplxCaptureArray1, 0, 2, N*AVERAGES);
//    VP.Pick(qary, 0, 1, CplxCaptureArray1, 1, 2, N*AVERAGES);
//    CplxCaptureArray2 = CplxCaptureArray1;
//    
//ProfileTT::SnapProfileTTime(StringS(__func__) + "_make capture array");
//     
//    FloatS1D    noise_array(N*AVERAGES*2);
//    VSA.GaussianNoise   (0.0, 10.0, noise_array);
//    CplxCaptureArray1+= noise_array;
//
//    VSA.GaussianNoise   (0.0, 10.0, noise_array);
//    CplxCaptureArray2+= noise_array;
//
//ProfileTT::SnapProfileTTime(StringS(__func__) + "_add_noise");
//
//
//printf("RUNNING THE CALC\n");
//    VSA.NsdCplx (CplxCaptureArray1, CplxCaptureArray2, AVERAGES, FS, FF, true, false,NSD_POWER_SPECTRUM_DBM, PowerSpecXcorr); 
//printf("DONE!\n");
//
//ProfileTT::SnapProfileTTime(StringS(__func__) + "_calcNSD");
//
//
//    PLOT.TimeArray(__func__, "capture1"     , "cplxtim"  , CplxCaptureArray1);
//    PLOT.TimeArray(__func__, "capture2"     , "cplxtim"  , CplxCaptureArray2);
//    PLOT.Basic    (__func__, "nsd spectrum" , "powerxpec", PowerSpecXcorr   );
//
//
//ProfileTT::SnapProfileTTime(__func__); 
//   
}


void    SourceNSD       () {
//----------------------------------------------------------------------------------
ProfileTT::SnapProfileTTime(StringS(__func__) + "_begin");

const   BoolS       detailDlog      = false;    // to datalog all steps
const   BoolS       printRaw        = true;     // to print raw data table
        BoolS       printHdr        = true;
       
static  StringS     rfSetup         = "nsd"; 
const   FloatS      rfLevelStart    =   10dBm;
const   FloatS      rfLevelStop     =  -100dBm;
const   FloatS      rfLevelStep     =  -10dB;  
const   FloatS      rfPad           =    0dB;  // 10.0
        UnsignedS   nLvlSteps       = 1 + (rfLevelStop - rfLevelStart ) / rfLevelStep;
 
        FloatS      rfFreqStart     = 1GHz;
        FloatS      rfFreqStop      = 1GHz;
        FloatS      rfFreqStep      = 1GHz;
        UnsignedS   nFreqSteps      = 1 + (rfFreqStop  - rfFreqStart  ) / rfFreqStep ;
        
        FloatS      rfLevel         = 0.0dBm;
        FloatS      rfFreq          = 0.1GHz;   //
        FloatS      rfMsrRng        = rfLevel;
        FloatS      tLvl            = 0.;

        FloatM      rbRfCalF_A;
        FloatM      rbRfCalF_B;

        FloatS      DIG_MAX_RATE    = 105MHz;
        FloatS      INTEGRATION_BW  = 2MHz;
   
        UnsignedS   N1              = 1;
        UnsignedS   N               = 512 * N1;
        UnsignedS   AVERAGES        = 1024*1 / N1;  //1024*4 / N1;
        UnsignedS   TOTAL_N         = N*AVERAGES;
 
        FloatS      FS              = 1.024MHz*100./16.;    //6.4mhz  12.8
        FloatS      FF              = FS/(double)N;         //12500
        FloatS      DIG_FILTER      = 22MHz;
        
        FloatS      IF_FREQ         = 20.0kHz; //  10.0MHz;    // RF  IF_FREQ  
        FloatS      DIG_IF          =  0.0MHz;  //   1.0MHz;   // DIG IF_FREQ
        FloatS      CARRIER_OFFSET  = 10MHz;
        FloatS      DIG_CARRIER     = IF_FREQ + CARRIER_OFFSET;  // 10.002000Mhz
        FloatS      SPLITTER_LOSS   = 4.0dB;        
        FloatS      IF_FILTER       = 25MHz;

        FloatM      sumPower;
        FloatM      pwrDBM;
        FloatM      pwrDBmHz;
static  IntS        sumBin          = RF_MATH.ComputeBinNumber (INTEGRATION_BW/2.0, FS, N);
        FloatS      msr_bw          = (double)sumBin*2.*FF;
        double      msrTime; 

        FloatM1D    ptra          (N);
        FloatM1D    pwrMSa        (N);
        FloatM1D    pwrDbmMSa     (N);
        FloatM1D    rms_a         (N);
        FloatM1D    pwr_dBmHz_a   (N);
        FloatM1D    nanMSa(550-512 , __builtin_nan(""));


        FloatM1D    timeMSaC_A     (2*TOTAL_N); // complex
        FloatM1D    timeMSaC_B     (2*TOTAL_N); // complex
        FloatM1D    pwrDbmMSaC_A   (2*TOTAL_N); // complex

        FloatM1D    dBmHz_a     (nLvlSteps);

    
//////////////////////////////////

        StringS     portStr     = "" ;
        StringS     dlogStr     = "";
        StringS     pwrDBmFile  = "NSDspectrum";


//--------------------------------------------------------------------------------------
        UnsignedS       nAppends = 0;           // 0 to clear file or 1  to append  
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;       // set fixed floating mode, precision and right justify
//strBuff << "# rfMsrRng    = rfLevel "<< endl;
//GPFILE.SaveStreamHeader   (__func__   , strBuff , nAppends); // write header
//GPFILE.SaveStreamHeader   (pwrDBmFile , strBuff , nAppends); // write header
//--------------------------------------------------------------------------------------
//static  GNUPlotMOD GP1 (1);   //  needs to be static to see the plot after stop
//        GP1.SetDebugLevel(1);  //  1 = debug on

   


//TIME.EnableSystemDelays () ; 
TIME.DisableSystemDelays() ;

    PinM        SRC         = "RF01" ; 
    PinM        MSRA        = "RF03" ; 
    PinM        MSRB        = "RF04" ; 
    PinML       MSR_AB      = MSRA + MSRB;
     
    RF.DefineSetup  (rfSetup, SRC   , RF_SOURCE_CW);
    RF.DefineSetup  (rfSetup, MSR_AB, RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (0.1);

    // frequency loop
    //---------------------------------
    for (UnsignedS freqI = 1; freqI<=nFreqSteps; ++freqI){
        if (freqI == 1)    rfFreq  = rfFreqStart;
        else               rfFreq  = rfFreq + rfFreqStep;

        // level loop
        //---------------------------------
        for (UnsignedS lvlI = 0; lvlI<nLvlSteps; ++lvlI){   
            if (lvlI == 0)  rfLevel = rfLevelStart;
            else            rfLevel = rfLevel + rfLevelStep;

            rfMsrRng    = rfLevel -15.0;
//            rfMsrRng    = rfLevel ;
//            rfMsrRng    = -30.0;

            RF.SetSource        (SRC,               rfLevel , rfFreq );
            RF.SetMeasureUser   (MSR_AB, RF_SCALAR, rfMsrRng, rfFreq   , IF_FREQ , RF_FILTER_LOW_PASS , IF_FILTER        );

    //      RF.SetDigitizer     (MSR_AB, FS , TOTAL_N , 200MHz , RF_LOW_PRECISION, 1 , RF_AVERAGE_UTP , 1    , IF_FREQ     , RF_IF_FREQUENCY , DIG_IF );  
            RF.SetDigitizer     (MSR_AB, FS , TOTAL_N , 200MHz , RF_LOW_PRECISION, 1 , RF_AVERAGE_UTP , 1    , DIG_CARRIER , RF_IF_FREQUENCY , DIG_IF );  
    //      RF.SetDigitizer 	  (Pins,   fs , 	N     , FilFreq, 	Precision      ,Avg, 	AverageMode  , Loops, 	Carrier    , 	FrequencyType  , Frequency );

            RF.Prepare();
            rbRfCalF_A   = GetRfCalFactor  (MSRA) ;
            rbRfCalF_B   = GetRfCalFactor  (MSRB) ;

            Wait_ms(5);          
ProfileTT::GetElapsedTime ();
            RF.StartMeasure (MSR_AB);        

            RF.ReadTimeDomain (MSRA, RF_DATA_RAW, timeMSaC_A, UTL_VOID);
            RF.ReadTimeDomain (MSRB, RF_DATA_RAW, timeMSaC_B, UTL_VOID);
            
            timeMSaC_A *= MATH.Pow( 10.0 , (rbRfCalF_A + SPLITTER_LOSS)/20. );  // apply calfactors
            timeMSaC_B *= MATH.Pow( 10.0 , (rbRfCalF_B + SPLITTER_LOSS)/20. );

//capture1[1:total_points_cplx] = capture1[1:total_points_cplx] * 10.0^( (rf_calf1 + SPLITTER_LOSS_P1 + PAD_LOSS ) / 20.0 )  

//TimeToDbm   ( timeMSaC_A , (int) (1) , pwrDbmMSaC_A);
//PLOT.Basic  (__func__, "dbm", portStr +"_A", pwrDbmMSaC_A);  

            // calc NSD
//          VSA.NsdCplx (timeMSaC_A, timeMSaC_B, AVERAGES, FS, FF, true, false, NSD_POWER_FFT , pwrMSa ); 
//            NSD.NsdCplx (timeMSaC_A, timeMSaC_B, AVERAGES, FS, FF, true, false, NSD_POWER_FFT , pwrMSa ); 
     
            sumPower = MATH.Sum ( pwrMSa.Slice(                       3 , (int)sumBin+2 ));
            sumPower+= MATH.Sum ( pwrMSa.Slice( (int)N-1 -(int)sumBin+1 , (int)N-1      ));

            pwrDBM    = CONV.VoltsTodBm(MATH.Sqrt(sumPower/2.),50.) ;
            pwrDBmHz  = pwrDBM - MATH.Log(msr_bw) * 10.0;
msrTime  = ProfileTT::GetElapsedTime ();

            dBmHz_a.SetValue ( lvlI , pwrDBmHz ) ; // save NSD vs lvl

if(0){
        // for debug
        //----------------------------------------
//      VSA.NsdCplx (timeMSaC_A, timeMSaC_B, AVERAGES, FS, FF, true, false, NSD_POWER_SPECTRUM_DBM    , pwrDbmMSa ); 
//      VSA.NsdCplx (timeMSaC_A, timeMSaC_B, AVERAGES, FS, FF, true, false, NSD_POWER_SPECTRUM_DBM_HZ , pwrDbmMSa ); 
//        VSA.NsdCplx (timeMSaC_A, timeMSaC_B, AVERAGES, FS, FF, true, false, NSD_POWER_SPECTRUM_DBM_HZ , pwrDbmMSa ); 
//        NSD.NsdCplx (timeMSaC_A, timeMSaC_B, AVERAGES, FS, FF, true, false, NSD_POWER_SPECTRUM_DBM_HZ , pwrDbmMSa ); 



        ptra = __builtin_nan("");  // set to NaN
        ptra.Slice(                       3 , (int)sumBin+2 ) = pwrDBM;
        ptra.Slice( (int)N-1 -(int)sumBin+1 , (int)N-1      ) = pwrDBmHz;

//        PLOT.TimeArray(__func__, "capture"   , "cplxtime A"  , timeMSaC_A);
//        PLOT.TimeArray(__func__, "capture"   , "cplxtime B"  , timeMSaC_B);

        PLOT.Basic    (__func__, "pwr"       , "powerxpec"   , pwrMSa   );

        PLOT.Basic    (__func__, "pwr_dbm_hz"   , "powerxpec"   , pwrDbmMSa   );
        PLOT.Basic    (__func__, "pwr_dbm_hz"   , "ptr"         , ptra        );


    // create spectrum plot  

    GPFILE.SaveData (pwrDBmFile , pwrDbmMSa );
    GPFILE.SaveData (pwrDBmFile , nanMSa    );


}


//                if(printHdr){
//                    cout //strBuff
//                        <<left <<setw(15)<< "# portStr" <<right
//                        <<setw(FW)<< "rfFreq"           <<setw(FW)<< "rfLevel"      <<setw(FW)<< "rfMsrRng"
//                        <<setw(FW)<< "pwrDBM"  
//                        <<setw(FW)<< "pwrDBmHz"  
//                        
//                        <<setw( 6)<< "sPort"            <<setw( 7)<< "mPortA"       <<setw( 7)<< "mPortB" 
//                        <<setw( 6)<< "freqI"            <<setw( 6)<< "lvlI"         <<setw( 6)<< "avgN"
//                        <<setw(FW)<< "RfCalF_A"         <<setw(FW)<< "RfCalF_B"
//                        <<setw(FW)<< "testTime"
//                    << endl;
//                    printHdr = false;   
//                }
//                    cout //strBuff
//                        <<left <<setw(15)<< portStr     <<right
//                        <<setw(FW)<< rfFreq/1.0MHz      <<setw(FW)<< rfLevel        <<setw(FW)<< rfMsrRng
//                        <<setw(FW)<< pwrDBM   
//                        <<setw(FW)<< pwrDBmHz   
//
//                        <<setw( 6)<< sPort              <<setw( 7)<< mPortA         <<setw( 7)<< mPortB
//                        <<setw( 6)<< freqI              <<setw( 6)<< lvlI           <<setw( 6)<< AVERAGES
//                        <<setw(FW)<< rbRfCalF_A         <<setw(FW)<< rbRfCalF_B
//                        <<setw(FW)<< msrTime
//                    << endl;
        } //lvlI

        strBuff<< endl;    // index data sets
        GPFILE.SaveStream   (__func__, strBuff ,1);

        PLOT.Basic    (__func__, "NSDdbmHz_vs_LVL" + CONV.FloatToString(rfFreq/1.0MHz)+"MHz"   , portStr   , dBmHz_a   );
        Wait_ms(0);


//    GP1.PlotLabel   ("NSD pwr dbm hz" , "bin" , "pwr dbm/hz");
//    GP1.PlotCommand ( pwrDBmFile , "u 1" , "nsd " , "w l",1);




    }       // freqI

    strBuff<< endl;  // index data sets
    GPFILE.SaveStream   (__func__, strBuff ,1);




ProfileTT::SnapProfileTTime(__func__); 
   
}

