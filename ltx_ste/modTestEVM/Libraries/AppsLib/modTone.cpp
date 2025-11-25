//


#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

#include "other.h"
#include "modTone.h"

#include "Unison.h"
#include "PlotWrapper.h"

#include "SearchMod.h"
#include "profileTT.h"
#include "TimerP.h"
#include "RF_math.h"


#include "GNUPlotMod.h"
#include "GNUPlotFile.h"
#include "GNUPlotW.h"


#define FW               10   // field width for cout
#define HW               30   // header field width for cout

using namespace std;



void    ModToneTry  (BoolM &testFailed){
//-----------------------------------------------------------------------------------------------------------------

static  BoolS       useAwgComplex   = false;

const   BoolS       detailDlog      = true;     // to datalog all results
const   BoolS       printRaw        = true;     // to print raw data table
        BoolS       printHdr        = true;

        StringS     rfSetup         = "modTone"; 

        FloatS      rfFreqStart     = 0.1GHz;
        FloatS      rfFreqStop      = 6GHz;
        FloatS      rfFreqStep      = 0.1GHz;
        UnsignedS   nFreqSteps      = 1 + (rfFreqStop - rfFreqStart )/rfFreqStep ;
       
        FloatS      rfLevel         = -10dBm;
        FloatS      rfFreq          = rfFreqStart; 
        FloatS      rfMsrRng        = rfLevel-0.; 
      
//static  FloatS      baseFS          =   26MHz/3;
static  FloatS      baseFS          =   1.2288MHz*4;
static  FloatS      awgOSR          =   1;        
//static  FloatS      awgOSR          =   4;        
static  FloatS      awgFS           =   baseFS *awgOSR;
static  UnsignedS   awgN            =   8192   *awgOSR;
static  FloatS      awgCarrier      =   0;         //digFs/4;   //upconvert awg onto if     

static  FloatS      digOSR          =   1;        
static  FloatS      digFS           =   baseFS *digOSR;
static  UnsignedS   digN            =   8192   *digOSR;       

        UnsignedS   N               = digN; 
        UnsignedS   M               = 111; //*3 ;//1101 111 611 1101 7711

static  FloatS      toneFreq        = (double)M*awgFS/(double) awgN;
        FloatS      FS              = digFS  ; 
        FloatS      FF              = FS/(double)N;  
static  FloatS      UTP             = 1./FF;
        UnsignedS   carrierM        = 1101 ;//1101 111 611 1101 7711
static  FloatS      lo_offset       = (double)carrierM*FF ; //-digFS/4;   //pos offset inverts the spectrum
        
        UnsignedS   avgN            = 512; 
        UnsignedS   tnumI           = 0;

//cout<<setw(FW)<<"FS"        <<setw(FW)<<FS       /1MHz
//    <<setw(FW)<<"FF"        <<setw(FW)<<FF
//    <<setw(FW)<<"toneFreq"  <<setw(FW)<<toneFreq /1MHz
//    <<setw(FW)<<"lo_offset" <<setw(FW)<<lo_offset/1MHz
//    <<endl;

        FloatS      rbw             =  FF;

        FloatS      awgFilFreq      =   10MHz;  //10 50 
        FloatS      digFilFreq      =  250MHz;
        FloatS      rfFilFreq       =   50MHz;  // 1 25 50 100 200
        FloatS      diplexerFreq    =   50MHz;

        FloatM      measuredM3MS;
        FloatM      measuredM2MS;
        FloatM      measuredLsbMS;
        FloatM      measuredCarMS;
        FloatM      measuredUsbMS;
        FloatM      measuredP2MS;
        FloatM      measuredP3MS;

        FloatM1D    resultsDbmMS   (7,0.0);
        FloatM1D    resultsDbcMS   (7,0.0);

        FloatM      measuredMS;
        
        FloatM      refMS;
        FloatM      msrRawMS        ;
        FloatM      rbRfMsrRfGain   ;
        FloatM      rbRfMsrIfGain   ;
        FloatM      rbRfCalF        ;
        double      msrTime; 
        
        SiteIter    si = LoadedSites.Begin();  // first loaded site

        UnsignedS   sPort;
        UnsignedS   mPort;

static  FloatS1D    bbIa      (awgN/awgOSR);
static  FloatS1D    bbQa      (awgN/awgOSR);
static  StringS     iq_wave             = "tone_iq"; 
static  BoolS       first_run           = true;

    if (first_run){
        if (useAwgComplex){
        
        }else{
//            // Usb
//            bbIa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(  0.0)), false); // sin
//            bbQa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS( 90.0)), false); // cos 
//            bbIa    = 0.0;  bbIa[M*2]   = 1.0;  bbIa    = MATH.InverseFFT(bbIa);  // cos
//            bbQa    = 0.0;  bbQa[M*2+1] = 1.0;  bbQa    = MATH.InverseFFT(bbQa);  //-sin !!!!
//            // Lsb
//            bbIa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(  0.0)), false); // sin
//            bbQa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(-90.0)), false); //-cos 
            bbIa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS( 90.0)), false); // cos
            bbQa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(  0.0)), false); // sin 
//            bbIa    = 0.0;  bbIa[M*2]   = 1.0;  bbIa    = MATH.InverseFFT(bbIa);  // cos
//            bbQa    = 0.0;  bbQa[M*2+1] =-1.0;  bbQa    = MATH.InverseFFT(bbQa);  // sin !!!!
       
            RF_MATH.NormalizeToRss  (bbIa, bbQa);
        }
        first_run = false;
    } 


        FloatM1D    pwrDbmMSa;
        FloatM1D    timeMSa         (N);       
        FloatM1D    pwrDbmRawMSa;
        FloatM1D    nanMSa(100 , __builtin_nan(""));

        PinM        SRC   ;
        PinM        MSR   ;
        
        StringS     failBin     = "FAIL";
        StringS     portStr     = "";
        StringS     dlogStr     = "";
        StringS     pwrDBmFile  = "modToneSpectrum";



//--------------------------------------------------------------------------------------
        UnsignedS       nAppends = 0;           // 0 to clear file or 1  to append  
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;       // set fixed floating mode, precision and right justify
strBuff <<left <<setw(FW*3)<<"# M"         << right<<setw(FW)<<M             <<endl;
strBuff <<left <<setw(FW*3)<<"# N"         << right<<setw(FW)<<N             <<endl;
strBuff <<left <<setw(FW*3)<<"# FS"        << right<<setw(FW)<<FS       /1MHz<<endl;
strBuff <<left <<setw(FW*3)<<"# FF"        << right<<setw(FW)<<FF            <<endl;
strBuff <<left <<setw(FW*3)<<"# toneFreq"  << right<<setw(FW)<<toneFreq /1MHz<<endl;
strBuff <<left <<setw(FW*3)<<"# lo_offset" << right<<setw(FW)<<lo_offset/1MHz<<endl;
GPFILE.SaveStreamHeader   (__func__   , strBuff , nAppends); // write header
GPFILE.SaveStreamHeader   (pwrDBmFile , strBuff , nAppends); // write header
//--------------------------------------------------------------------------------------
//static  GNUPlotMOD  GPW  (1);   //  needs to be static to see the plot after stop
//        GPW.SetDebugLevel(0);  //  1 = debug on


   

//TIME.EnableSystemDelays () ; 
TIME.DisableSystemDelays() ;

// port loop 1..32
//---------------------------------
for (sPort = 1; sPort<= 1; ++sPort){

    mPort   = GetLbPort (sPort);

    SRC     = PortToPortS (sPort);
    MSR     = PortToPortS (mPort);
    portStr = PortToPortS (sPort) + "_" + PortToPortS (mPort);
 
//    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_2TONE);
    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD);
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (UTP*(avgN+1));   
    
//    RF.DeleteWaveform(iq_wave);    
    if (useAwgComplex){
        RF.DefineComplexWaveform    (iq_wave, SRC, baseFS, awgFilFreq ,  RF_MODULATION_I_Q, RF_TONE_1);
    }else{
        RF.DefineWaveform           (iq_wave, SRC,  awgFS, awgFilFreq ,  RF_MODULATION_I_Q, RF_TONE_1);
    }

    RF.LoadWaveform                 (iq_wave, bbIa , bbQa  , RF_TONE_1);

    RF.EnableModulation (SRC);
    RF.SelectWaveform   (iq_wave, SRC, RF_MODULATION_I_Q );
    RF.ConnectAWG       (         SRC, RF_MODULATION_I_Q, RF_TONE_1 );

    // frequency loop
    //---------------------------------
    for (UnsignedS freqI = 0; freqI< nFreqSteps; ++freqI){
        if (freqI == 0)    rfFreq  = rfFreqStart;
        else               rfFreq  = rfFreq + rfFreqStep;
   
        RF.SetSource        (SRC, rfLevel , rfFreq ); 
        if (SRC==MSR)   RF.SetMeasureUser (MSR, RF_INCIDENT, rfMsrRng, rfFreq-awgCarrier, lo_offset, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);
        else            RF.SetMeasureUser (MSR, RF_SCALAR  , rfMsrRng, rfFreq-awgCarrier, lo_offset, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);

        RF.Prepare();
        RF.SetDigitizer     (MSR, digFS, digN, digFilFreq, RF_LOW_PRECISION, avgN, RF_AVERAGE_UTP, 1, false); //shouldn't be here

        RF.Prepare();
        RF.StartAWG         (SRC, RF_MODULATION_I_Q , RF_TONE_1);

        rbRfCalF = GetRfCalFactor  (MSR);   // get rf cal factor

        Wait_ms(20);
        RF.StartMeasure     (MSR);
        RF.ReadTimeDomain   (MSR, RF_DATA_RAW  , timeMSa    , UTL_VOID);        

        TimeToDbm ( timeMSa , pwrDbmMSa ); 
        pwrDbmMSa   = pwrDbmMSa + rbRfCalF; 

//PLOT.Basic  ( "time" , CONV.FloatToString(rfFreq/1.0MHz)+"MHz", portStr, timeMSa  );  
//PLOT.Basic  ( "pwr " , CONV.FloatToString(rfFreq/1.0MHz)+"MHz", portStr, pwrDbmMSa);  

PLOT.Basic  (__func__, "pwr " , portStr+CONV.FloatToString(rfFreq/1.0MHz)+"MHz", pwrDbmMSa);  

//PLOT.Basic  ( "time" , "V  ", portStr+CONV.FloatToString(rfFreq/1.0MHz)+"MHz", timeMSa  );  
//PLOT.Basic  ( "pwr " , "MHz", portStr+CONV.FloatToString(rfFreq/1.0MHz)+"MHz", pwrDbmMSa);  

// plot time or pwrdbm
//GPFILE.SaveData (pwrDBmFile , timeMSa );
GPFILE.SaveData (pwrDBmFile , pwrDbmMSa );
GPFILE.SaveData (pwrDBmFile , nanMSa    );
GPW.PlotCommand ( 1,pwrDBmFile , "u 1" , "modTone " , "w l",1);


//    carrierM = RF_MATH.ComputeBinNumber(lo_offset, FS, N); 
//        carrier_pwr             = freq_domain[Carrier_bin];
        measuredLsbMS = pwrDbmMSa[carrierM-  M];
        measuredCarMS = pwrDbmMSa[carrierM    ];
        measuredUsbMS = pwrDbmMSa[carrierM+  M];

        for (UnsignedS rI = 0; rI<7; ++rI){
    //        cout<< carrierM-(rI-3)*M<<endl;
            resultsDbmMS[*si] [rI] = pwrDbmMSa [*si] [carrierM + (rI-3)*M];        
            resultsDbcMS[*si] [rI] = measuredLsbMS [*si] - resultsDbmMS[*si] [rI];        
        }


             if(printHdr){            
                strBuff //strBuff
                    <<left <<setw(FW)<< "# portStr" <<right
                    <<setw(FW)<< "rfFreq"           <<setw(FW)<< "rfLevel"; 
                    
//                    <<setw(FW)<< "Lsb"              <<setw(FW)<< "Carrier"          <<setw(FW)<< "Usb"
//                    <<setw(FW)<< "CarrSupp"         <<setw(FW)<< "SBSupp"

                    strBuff<<"   ";
//                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBM"+CONV.UnsignedToString(rI+1);}
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBM"+ (rI+1);}
                    strBuff<<"   ";
//                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBC"+CONV.UnsignedToString(rI+1);}
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBC"+ (rI+1);}

                    strBuff
                    <<setw( 6)<< "freqI"    <<setw( 6)<< "sPort"            <<setw( 6)<< "mPort"     
//                    <<setw(FW)<< "msrTime"
            
                << endl;
                printHdr = false;   
            } 
            
                strBuff //strBuff
                    <<left <<setw(FW)<< portStr     <<right
                    <<setw(FW)<< rfFreq/1.0MHz      <<setw(FW)<< rfLevel ;

//                    <<setw(FW)<< measuredLsbMS      <<setw(FW)<< measuredCarMS      <<setw(FW)<< measuredUsbMS
//                    <<setw(FW)<< measuredLsbMS - measuredCarMS       <<setw(FW)<< measuredLsbMS - measuredUsbMS;


                    strBuff<<"   ";
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< resultsDbmMS[*si] [rI];}
                    strBuff<<"   ";
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< resultsDbcMS[*si] [rI];}

                    strBuff 
                    <<setw( 6)<< freqI      <<setw( 6)<< sPort              <<setw( 6)<< mPort    
//                    <<setw(FW)<< msrTime
                    
                 << endl;

    }       // freq    
    strBuff<< endl;    // index data sets
    strBuff<< endl;    // index data sets
    GPFILE.SaveStream   (__func__, strBuff ,1);



}        //port


ProfileTT::SnapProfileTTime(__func__);
}





void    ModTone     (BoolM &testFailed){
//-----------------------------------------------------------------------------------------------------------------

static  BoolS       useAwgComplex   = false;

const   BoolS       detailDlog      = true;     // to datalog all results
const   BoolS       printRaw        = true;     // to print raw data table
        BoolS       printHdr        = true;

        StringS     rfSetup         = "modTone"; 

        FloatS      rfFreqStart     = 0.1GHz;
        FloatS      rfFreqStop      = 6GHz;
        FloatS      rfFreqStep      = 0.1GHz;
        UnsignedS   nFreqSteps      = 1 + (rfFreqStop - rfFreqStart )/rfFreqStep ;
       
        FloatS      rfLevel         = -10dBm;
        FloatS      rfFreq          = rfFreqStart; 
        FloatS      rfMsrRng        = rfLevel-0.; 
      
static  FloatS      baseFS          =   26MHz/3;
//static  FloatS      baseFS          =   1.2288MHz;
static  FloatS      awgOSR          =   1;        
//static  FloatS      awgOSR          =   4;        
static  FloatS      awgFS           =   baseFS *awgOSR;
static  UnsignedS   awgN            =   8192   *awgOSR;
static  FloatS      awgCarrier      =   0;         //digFs/4;   //upconvert awg onto if     

static  FloatS      digOSR          =   1;        
static  FloatS      digFS           =   baseFS *digOSR;
static  UnsignedS   digN            =   8192   *digOSR;       

        UnsignedS   N               = digN; 
        UnsignedS   M               = 111 ;//1101 111 611 1101 7711
static  FloatS      toneFreq        = (double)M*awgFS/(double) awgN;
        FloatS      FS              = digFS  ; 
        FloatS      FF              = FS/(double)N;  
static  FloatS      UTP             = 1./FF;
        UnsignedS   carrierM        = 1101 ;//1101 111 611 1101 7711
static  FloatS      lo_offset       = (double)carrierM*FF ; //-digFS/4;   //pos offset inverts the spectrum
        
        UnsignedS   avgN            = 512; 
        UnsignedS   tnumI           = 0;

//cout<<setw(FW)<<"FS"        <<setw(FW)<<FS       /1MHz
//    <<setw(FW)<<"FF"        <<setw(FW)<<FF
//    <<setw(FW)<<"toneFreq"  <<setw(FW)<<toneFreq /1MHz
//    <<setw(FW)<<"lo_offset" <<setw(FW)<<lo_offset/1MHz
//    <<endl;

        FloatS      rbw             =  FF;

        FloatS      awgFilFreq      =   10MHz;  //10 50 
        FloatS      digFilFreq      =  250MHz;
        FloatS      rfFilFreq       =   50MHz;  // 1 25 50 100 200
        FloatS      diplexerFreq    =   50MHz;

        FloatM      measuredM3MS;
        FloatM      measuredM2MS;
        FloatM      measuredLsbMS;
        FloatM      measuredCarMS;
        FloatM      measuredUsbMS;
        FloatM      measuredP2MS;
        FloatM      measuredP3MS;

        FloatM1D    resultsDbmMS   (7,0.0);
        FloatM1D    resultsDbcMS   (7,0.0);

        FloatM      measuredMS;
        
        FloatM      refMS;
        FloatM      msrRawMS        ;
        FloatM      rbRfMsrRfGain   ;
        FloatM      rbRfMsrIfGain   ;
        FloatM      rbRfCalF        ;
        double      msrTime; 
        
        SiteIter    si = LoadedSites.Begin();  // first loaded site

        UnsignedS   sPort;
        UnsignedS   mPort;

static  FloatS1D    bbIa      (awgN/awgOSR);
static  FloatS1D    bbQa      (awgN/awgOSR);
static  StringS     iq_wave             = "tone_iq"; 
static  BoolS       first_run           = true;

    if (first_run){
        if (useAwgComplex){
        
        }else{
//            // Usb
//            bbIa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(  0.0)), false); // sin
//            bbQa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS( 90.0)), false); // cos 
//            bbIa    = 0.0;  bbIa[M*2]   = 1.0;  bbIa    = MATH.InverseFFT(bbIa);  // cos
//            bbQa    = 0.0;  bbQa[M*2+1] = 1.0;  bbQa    = MATH.InverseFFT(bbQa);  //-sin !!!!
//            // Lsb
//            bbIa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(  0.0)), false); // sin
//            bbQa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(-90.0)), false); //-cos 
            bbIa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS( 90.0)), false); // cos
            bbQa    = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq, MATH.Rad(FloatS(  0.0)), false); // sin 
//            bbIa    = 0.0;  bbIa[M*2]   = 1.0;  bbIa    = MATH.InverseFFT(bbIa);  // cos
//            bbQa    = 0.0;  bbQa[M*2+1] =-1.0;  bbQa    = MATH.InverseFFT(bbQa);  // sin !!!!
       
            RF_MATH.NormalizeToRss  (bbIa, bbQa);
        }
        first_run = false;
    } 


        FloatM1D    pwrDbmMSa;
        FloatM1D    timeMSa         (N);       
        FloatM1D    pwrDbmRawMSa;
        FloatM1D    nanMSa(100 , __builtin_nan(""));

        PinM        SRC   ;
        PinM        MSR   ;
        
        StringS     failBin     = "FAIL";
        StringS     portStr     = "";
        StringS     dlogStr     = "";
        StringS     pwrDBmFile  = "modToneSpectrum";



//--------------------------------------------------------------------------------------
        UnsignedS       nAppends = 0;           // 0 to clear file or 1  to append  
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;       // set fixed floating mode, precision and right justify
strBuff <<left <<setw(FW*3)<<"# M"         << right<<setw(FW)<<M             <<endl;
strBuff <<left <<setw(FW*3)<<"# N"         << right<<setw(FW)<<N             <<endl;
strBuff <<left <<setw(FW*3)<<"# FS"        << right<<setw(FW)<<FS       /1MHz<<endl;
strBuff <<left <<setw(FW*3)<<"# FF"        << right<<setw(FW)<<FF            <<endl;
strBuff <<left <<setw(FW*3)<<"# toneFreq"  << right<<setw(FW)<<toneFreq /1MHz<<endl;
strBuff <<left <<setw(FW*3)<<"# lo_offset" << right<<setw(FW)<<lo_offset/1MHz<<endl;
GPFILE.SaveStreamHeader   (__func__   , strBuff , nAppends); // write header
//GPFILE.SaveStreamHeader   (pwrDBmFile , strBuff , nAppends); // write header
//--------------------------------------------------------------------------------------
//static  GNUPlotMOD GP1 (1);   //  needs to be static to see the plot after stop
//        GP1.SetDebugLevel(1);  //  1 = debug on


   

//TIME.EnableSystemDelays () ; 
TIME.DisableSystemDelays() ;

// port loop 1..32
//---------------------------------
for (sPort = 1; sPort<= 1; ++sPort){

    mPort   = GetLbPort (sPort);

    SRC     = PortToPortS (sPort);
    MSR     = PortToPortS (mPort);
    portStr = PortToPortS (sPort) + "_" + PortToPortS (mPort);
 
//    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_2TONE);
    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD);
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (UTP*(avgN+1));   
    
//    RF.DeleteWaveform(iq_wave);    
    if (useAwgComplex){
        RF.DefineComplexWaveform    (iq_wave, SRC, baseFS, awgFilFreq ,  RF_MODULATION_I_Q, RF_TONE_1);
    }else{
        RF.DefineWaveform           (iq_wave, SRC,  awgFS, awgFilFreq ,  RF_MODULATION_I_Q, RF_TONE_1);
    }

    RF.LoadWaveform                 (iq_wave, bbIa , bbQa  , RF_TONE_1);

    RF.EnableModulation (SRC);
    RF.SelectWaveform   (iq_wave, SRC, RF_MODULATION_I_Q );
    RF.ConnectAWG       (         SRC, RF_MODULATION_I_Q, RF_TONE_1 );

    // frequency loop
    //---------------------------------
    for (UnsignedS freqI = 0; freqI< nFreqSteps; ++freqI){
        if (freqI == 0)    rfFreq  = rfFreqStart;
        else               rfFreq  = rfFreq + rfFreqStep;
   
        RF.SetSource        (SRC, rfLevel , rfFreq ); 
        if (SRC==MSR)   RF.SetMeasureUser (MSR, RF_INCIDENT, rfMsrRng, rfFreq-awgCarrier, lo_offset, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);
        else            RF.SetMeasureUser (MSR, RF_SCALAR  , rfMsrRng, rfFreq-awgCarrier, lo_offset, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);

        RF.Prepare();
        RF.SetDigitizer     (MSR, digFS, digN, digFilFreq, RF_LOW_PRECISION, avgN, RF_AVERAGE_UTP, 1, false); //shouldn't be here

        RF.Prepare();
        RF.StartAWG         (SRC, RF_MODULATION_I_Q , RF_TONE_1);

        rbRfCalF = GetRfCalFactor  (MSR);   // get rf cal factor

        Wait_ms(20);
        RF.StartMeasure     (MSR);
        RF.ReadTimeDomain   (MSR, RF_DATA_RAW  , timeMSa    , UTL_VOID);        

        TimeToDbm ( timeMSa , pwrDbmMSa ); 
        pwrDbmMSa   = pwrDbmMSa + rbRfCalF; 

//PLOT.Basic  ( "time" , CONV.FloatToString(rfFreq/1.0MHz)+"MHz", portStr, timeMSa  );  
//PLOT.Basic  ( "pwr " , CONV.FloatToString(rfFreq/1.0MHz)+"MHz", portStr, pwrDbmMSa);  

PLOT.Basic  (__func__, "pwr " , portStr+CONV.FloatToString(rfFreq/1.0MHz)+"MHz", pwrDbmMSa);  

//PLOT.Basic  ( "time" , "V  ", portStr+CONV.FloatToString(rfFreq/1.0MHz)+"MHz", timeMSa  );  
//PLOT.Basic  ( "pwr " , "MHz", portStr+CONV.FloatToString(rfFreq/1.0MHz)+"MHz", pwrDbmMSa);  

//GPFILE.SaveData (pwrDBmFile , timeMSa );
GPFILE.SaveData (pwrDBmFile , pwrDbmMSa );
GPFILE.SaveData (pwrDBmFile , nanMSa    );
GPW.PlotCommand ( 1,pwrDBmFile , "u 1" , "modTone " , "w l",1);


//    carrierM = RF_MATH.ComputeBinNumber(lo_offset, FS, N); 
//        carrier_pwr             = freq_domain[Carrier_bin];
        measuredLsbMS = pwrDbmMSa[carrierM-  M];
        measuredCarMS = pwrDbmMSa[carrierM    ];
        measuredUsbMS = pwrDbmMSa[carrierM+  M];

        for (UnsignedS rI = 0; rI<7; ++rI){
    //        cout<< carrierM-(rI-3)*M<<endl;
            resultsDbmMS[*si] [rI] = pwrDbmMSa [*si] [carrierM + (rI-3)*M];        
            resultsDbcMS[*si] [rI] = measuredLsbMS [*si] - resultsDbmMS[*si] [rI];        
        }


             if(printHdr){            
                strBuff //strBuff
                    <<left <<setw(FW)<< "# portStr" <<right
                    <<setw(FW)<< "rfFreq"           <<setw(FW)<< "rfLevel"; 
                    
//                    <<setw(FW)<< "Lsb"              <<setw(FW)<< "Carrier"          <<setw(FW)<< "Usb"
//                    <<setw(FW)<< "CarrSupp"         <<setw(FW)<< "SBSupp"

                    strBuff<<"   ";
//                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBM"+CONV.UnsignedToString(rI+1);}
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBM"+(rI+1);}
                    strBuff<<"   ";
//                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBC"+CONV.UnsignedToString(rI+1);}
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< "rsltDBC"+(rI+1);}

                    strBuff
                    <<setw( 6)<< "freqI"    <<setw( 6)<< "sPort"            <<setw( 6)<< "mPort"     
//                    <<setw(FW)<< "msrTime"
            
                << endl;
                printHdr = false;   
            } 
            
                strBuff //strBuff
                    <<left <<setw(FW)<< portStr     <<right
                    <<setw(FW)<< rfFreq/1.0MHz      <<setw(FW)<< rfLevel ;

//                    <<setw(FW)<< measuredLsbMS      <<setw(FW)<< measuredCarMS      <<setw(FW)<< measuredUsbMS
//                    <<setw(FW)<< measuredLsbMS - measuredCarMS       <<setw(FW)<< measuredLsbMS - measuredUsbMS;


                    strBuff<<"   ";
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< resultsDbmMS[*si] [rI];}
                    strBuff<<"   ";
                    for (UnsignedS rI = 0; rI<7; ++rI){strBuff <<setw(FW)<< resultsDbcMS[*si] [rI];}

                    strBuff 
                    <<setw( 6)<< freqI      <<setw( 6)<< sPort              <<setw( 6)<< mPort    
//                    <<setw(FW)<< msrTime
                    
                 << endl;

    }       // freq    
    strBuff<< endl;    // index data sets
    strBuff<< endl;    // index data sets
    GPFILE.SaveStream   (__func__, strBuff ,1);



}        //port


ProfileTT::SnapProfileTTime(__func__);
}



/////////////////////////////////////////////////////////////////////////////////////////////
void    ModToneTest(){

        UnsignedS   sPort =1;
        UnsignedS   mPort =2;
 
        PinM        SRC   ;
        PinM        MSR   ;

    SRC     = PortToPortS (sPort);
    MSR     = PortToPortS (mPort);

FloatS      Level        =   -10.;
FloatS      Frequency    =   1GHz;
FloatS      RF_iffreq    = 1.024MHz;
UnsignedS   Samples      = 1024*16;
BoolM       test_failed;

StringS             bin_name="FAIL";
StringS             comments        = "Waveform_Offset_Option "  ;
BoolM               test_fail;
IntS        Test_Num;



    FloatS swg_fs       = 81.92MHz;
    FloatS Fs           = RF_iffreq*4;    //decimation factor should be = 16

    FloatS      down_conv_if = 10.0MHz;
    FloatS      ft_signal    = 0.1MHz;
    //FloatS  Mbin ; 
    FloatM      freq_msr,pwr_msr,I_pwr,Q_pwr, pwr;
    FloatM      car_supp, lsb_supp;
    
    FloatM1D    rslt(4);
    UnsignedS   utp_avg = 5;
    UnsignedS   small_Samples;
    
    FloatM1D    magfft_I    (Samples/2+1);
    FloatM1D    magfft_Q    (Samples/2+1);
    FloatM1D    time_domain;
    FloatM1D    magfft_ary  (Samples/2+1);
    FloatM1D    freq_ary;
    FloatM1D    capture_ary;
    
    FloatS1D    I_data      (Samples);
    FloatS1D    Q_data      (Samples);
    FloatS1D    fftdata     (Samples);

    TMResultM DatalogTestRslt = TM_PASS;
    TMResultM OverallTestRslt = TM_PASS;
        
    SiteIter    si = LoadedSites.Begin();
    
    fftdata     = 0.0;
    fftdata[10] = 1.0;
    I_data      = MATH.InverseFFT(fftdata);
    fftdata[11] = 1.0;
    fftdata[10] = 0.0;
    Q_data      = MATH.InverseFFT(fftdata);

    magfft_I    = MATH.MagFFT(I_data);
    magfft_Q    = MATH.MagFFT(Q_data);
    
    small_Samples = Samples/4;
    
    RF.DefineSetup      ("Waveform_Offset_Setup",SRC,RF_SOURCE_MOD);
    RF.DefineSetup      ("Waveform_Offset_Setup",MSR,RF_MEASURE);
    RF.ResolveSetup     ("Waveform_Offset_Setup");
    
    RF.DefineWaveform   ("IQ_Waveforms",SRC,81.92MHz,50MHz,RF_MODULATION_I_Q);
    RF.LoadWaveform     ("IQ_Waveforms",I_data,Q_data,RF_TONE_1);
    RF.ConnectAWG       (SRC,RF_MODULATION_I_Q);
    RF.SelectWaveform   ("IQ_Waveforms",SRC,Samples/4,Samples-(Samples/4), RF_MODULATION_I_Q);
    
    RF.Prepare();
    RF.SetWaveformSampleRate        ("IQ_Waveforms",swg_fs,RF_MODULATION_I_Q);
    RF.SetWaveformFilterFrequency   ("IQ_Waveforms",50.0MHz,RF_MODULATION_I_Q);
    RF.SelectSetup                  ("Waveform_Offset_Setup"); 
    RF.SetSource                    (SRC,Level,Frequency);
    RF.EnableModulation (SRC);
    
    RF.SetMeasureUser       (MSR,RF_SCALAR,Level,Frequency,RF_iffreq,RF_FILTER_LOW_PASS,25MHz,7MHz);
    RF.SetDigitizer         (MSR,Fs,small_Samples,22.0MHz,RF_HIGH_PRECISION,utp_avg,RF_AVERAGE_UTP,1,true);  
    RF.Prepare();
    
    TIME.Wait(10msec);
    RF.StartAWG             (SRC,RF_MODULATION_I_Q);
    RF.StartMeasure         (MSR);
    RF.Wait                 (MSR);            
    RF.ReadFrequencyDomain  (MSR,RF_LOG_DBM,RF_DATA_CALIBRATED,freq_ary,UTL_VOID);
    
    IntS    carr_bin   = RF_MATH.ComputeBinNumber( RF_iffreq, Fs, Samples/4); 
    IntS    upper_bin , lower_bin, bin_delta;// = RF_MATH.ComputeBinNumber(100kHz, Fs, Samples); 
    
    upper_bin   = RF_MATH.ComputeBinNumber((RF_iffreq+40kHz), Fs, Samples/4); 
    lower_bin   = RF_MATH.ComputeBinNumber((RF_iffreq-40kHz), Fs, Samples/4); 
    
    //IntS lower_bin  = carr_bin - upper_bin;  
    FloatS zzz;         
    rslt        = MATH.Xtrm(freq_ary);
    freq_msr    = rslt[1]*Fs/Samples - RF_iffreq;
    zzz         = rslt[*si][1]*Fs/Samples - RF_iffreq;
    pwr_msr     = rslt[0];
    //upper_bin   = int(rslt[*si][1]);
    FloatM temp = freq_msr*Samples / Fs;
    bin_delta   = upper_bin-carr_bin;
    //lower_bin   = carr_bin - bin_delta; //int(100000.0/(Fs/Samples));
    car_supp    = pwr_msr - freq_ary[carr_bin];
    lsb_supp    = pwr_msr - freq_ary[lower_bin];

    DatalogTestRslt = DLOG.Value(pwr_msr,-30.0dBm,-15.0dBm,"dBm",comments,bin_name,test_fail,Test_Num);
    OverallTestRslt = ( OverallTestRslt == TM_PASS && DatalogTestRslt == TM_PASS ) ? TM_PASS: TM_FAIL;
    comments        = comments + "  Car_Supp";
    DatalogTestRslt = DLOG.Value(car_supp,8.0dBm,20.0dBm,"dBm",comments,bin_name,test_fail,UTL_VOID);
    OverallTestRslt = ( OverallTestRslt == TM_PASS && DatalogTestRslt == TM_PASS ) ? TM_PASS: TM_FAIL;
    comments        = "Waveform_Offset_Option lsb_Supp";
    DatalogTestRslt = DLOG.Value(lsb_supp,10.0dBm,35.0dBm,"dBm",comments,bin_name,test_fail,UTL_VOID);
    OverallTestRslt = ( OverallTestRslt == TM_PASS && DatalogTestRslt == TM_PASS ) ? TM_PASS: TM_FAIL;


ProfileTT::SnapProfileTTime(__func__);

}
