//


#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

#include "other.h"

#include "Unison.h"
#include "PlotWrapper.h"

#include "SearchMod.h"
#include "profileTT.h"
#include "RF_math.h"


#include "GNUPlotMod.h"
#include "GNUPlotFile.h"
//#include "GNUPlotW.h"


#define FW               10   // field width for cout
#define FW2              20   // field width for cout
#define HW               30   // header field width for cout

using namespace std;


void    GetPinInfo          (PinM SRC, PinM MSR, BoolS useSplitMode , RFToneS rftone){
//------------------------------------------------------------------

    StringS     rfSetup         = "GetPinInfo"; 
    if (useSplitMode)   {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_SPLIT   );}
    else                {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT);}

//    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_2TONE_MOD); //Cannot resolve generators/awgs
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);

    RF.EnableModulation (SRC);
//    RF.SelectWaveform   (iq_wave, SRC, RF_MODULATION_I_Q );
    RF.ConnectAWG       (         SRC, RF_MODULATION_I_Q, rftone );

   
    RF.SetSource        (SRC, 0.0 , 1GHz ); 
//    if (SRC==MSR)   RF.SetMeasureUser (MSR, RF_INCIDENT, rfMsrRng, 1GHz, 0.0, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);
//    else            RF.SetMeasureUser (MSR, RF_SCALAR  , rfMsrRng, 1GHz, 0.0, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);

    RF.Prepare();
//    RF.SetDigitizer     (MSR, digFS, digN, digFilFreq, RF_LOW_PRECISION, avgN, RF_AVERAGE_UTP, 1, false); //shouldn't be here

    RF.Prepare();


    SiteIter    si = LoadedSites.Begin();  // first loaded site
    
    IntM    slotNum;
    IntM    chanNum;
    PinM    awgI;
    PinM    awgQ;
    PinM    dig;
   
    
    cout<<"--------------------------------"<<endl;    
    cout<<"RF                              "<<endl;    
    cout<<"--------------------------------"<<endl;    
    cout<<"PIN          "<<SRC                              <<endl;
    cout<<"resourceMode "<<RF.GetResourceMode (SRC)         <<endl;
 
    slotNum    = SRC.GetSlotNumber ();
    chanNum    = SRC.GetSlotChannel();
    
    for (si = LoadedSites.Begin(); !si.End(); ++si) {cout <<setw(FW2)<< SRC.GetChannelName(*si); }cout<< endl;
    for (si = LoadedSites.Begin(); !si.End(); ++si) {cout <<setw(FW2)<< chanNum           [*si]; }cout<< endl;
    for (si = LoadedSites.Begin(); !si.End(); ++si) {cout <<setw(FW2)<< slotNum           [*si]; }cout<< endl;


//************************************************************************   
    cout<<"--------------------------------"<<endl;    
    cout<<"RF_TONE_1                       "<<endl;    
    cout<<"--------------------------------"<<endl;    
    RF.GetDSPLoopbackPins   (SRC,   RF_MODULATION_I,    RF_TONE_1,  awgI,dig);
//    RF.GetDSPLoopbackPins   (SRC,   RF_MODULATION_Q,    RF_TONE_1,  awgQ,dig);
    
    cout<<"awg      "<<setw(FW2)<<awgI      <<setw(FW2)<<awgQ    <<endl;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
        cout<<"awg S"<<*si<< "   "
            <<setw(FW2)<< awgI.GetChannelName(*si)
            <<setw(FW2)<< awgI.GetChannelName(*si)  
            << endl;
    }
    cout
        <<"slotNum  "
        <<setw(FW2)<<awgI.GetSlotNumber () 
        <<setw(FW2)<<awgQ.GetSlotNumber ()  <<endl
        <<"chanNum  "
        <<setw(FW2)<<awgI.GetSlotChannel() 
        <<setw(FW2)<<awgQ.GetSlotChannel()  <<endl
        <<endl;

    
    cout<<"dig      "<<dig      <<endl;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
        cout<<"dig S"<<*si<< "   "<<dig.GetChannelName(*si)  <<endl;
    }
    cout<<"slotNum  "<<dig.GetSlotNumber ()  <<endl
        <<"chanNum  "<<dig.GetSlotChannel()  <<endl
        <<endl;
 

////************************************************************************   
//    cout<<"--------------------------------"<<endl;    
//    cout<<"RF_MODULATION_Q     RF_TONE_1   "<<endl;    
//    cout<<"--------------------------------"<<endl;    
//    RF.GetDSPLoopbackPins   (SRC,   RF_MODULATION_Q,    RF_TONE_1,  awgQ,dig);
//    
//    cout<<"awgQ      "<<awgQ      <<endl;
//    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
//        cout<<"awg S"<<*si<< "   "<<awgQ.GetChannelName(*si)  <<endl;
//    }
//    cout<<"slotNum  "<<awgQ.GetSlotNumber ()  <<endl
//        <<"chanNum  "<<awgQ.GetSlotChannel()  <<endl
//        <<endl;
//
//    
//    cout<<"dig      "<<dig      <<endl;
//    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
//        cout<<"dig S"<<*si<< "   "<<dig.GetChannelName(*si)  <<endl;
//    }
//    cout<<"slotNum  "<<dig.GetSlotNumber ()  <<endl
//        <<"chanNum  "<<dig.GetSlotChannel()  <<endl
//        <<endl;
// 
//
////************************************************************************   
//    cout<<"--------------------------------"<<endl;    
//    cout<<"RF_MODULATION_I     RF_TONE_2   "<<endl;    
//    cout<<"--------------------------------"<<endl;    
//    RF.GetDSPLoopbackPins   (SRC,   RF_MODULATION_I,    RF_TONE_2,  awg,dig);
//    
//    cout<<"awg      "<<awg      <<endl;
//    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
//        cout<<"awg S"<<*si<< "   "<<awg.GetChannelName(*si)  <<endl;
//    }
//    cout<<"slotNum  "<<awg.GetSlotNumber ()  <<endl
//        <<"chanNum  "<<awg.GetSlotChannel()  <<endl
//        <<endl;
//
//    
//    cout<<"dig      "<<dig      <<endl;
//    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
//        cout<<"dig S"<<*si<< "   "<<dig.GetChannelName(*si)  <<endl;
//    }
//    cout<<"slotNum  "<<dig.GetSlotNumber ()  <<endl
//        <<"chanNum  "<<dig.GetSlotChannel()  <<endl
//        <<endl;
// 
//
////************************************************************************   
//    cout<<"--------------------------------"<<endl;    
//    cout<<"RF_MODULATION_Q     RF_TONE_2   "<<endl;    
//    cout<<"--------------------------------"<<endl;    
//    RF.GetDSPLoopbackPins   (SRC,   RF_MODULATION_Q,    RF_TONE_2,  awg,dig);
//    
//    cout<<"awg      "<<awg      <<endl;
//    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
//        cout<<"awg S"<<*si<< "   "<<awg.GetChannelName(*si)  <<endl;
//    }
//    cout<<"slotNum  "<<awg.GetSlotNumber ()  <<endl
//        <<"chanNum  "<<awg.GetSlotChannel()  <<endl
//        <<endl;
//
//    
//    cout<<"dig      "<<dig      <<endl;
//    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
//        cout<<"dig S"<<*si<< "   "<<dig.GetChannelName(*si)  <<endl;
//    }
//    cout<<"slotNum  "<<dig.GetSlotNumber ()  <<endl
//        <<"chanNum  "<<dig.GetSlotChannel()  <<endl
//        <<endl;



    
    
    

}
void    ModToneTry          (){
//-----------------------------------------------------------------------------------------------------------------
 
static  BoolS       useAwgComplex   = false;

const   BoolS       detailDlog      = true;     // to datalog all results
const   BoolS       printRaw        = true;     // to print raw data table
        BoolS       printHdr        = true;

        StringS     rfSetup         = "modTone"; 

        FloatS      rfFreqStart     = 1GHz;
        FloatS      rfFreqStop      = 1GHz;
        FloatS      rfFreqStep      = 1GHz;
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
//  ????  GPM.PlotCommand ( 1, pwrDBmFile , "u 1" , "modTone " , "w l",1);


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


void    ModToneDeskew       (PinM SRC, PinM MSR, BoolS useSplitMode , RFToneS rftone){
//-----------------------------------------------------------------------------------------------------------------
 
        StringS     rfSetup         = "modToneDeskew"; 
      
        FloatS      rfLevel         =   0dBm;
        FloatS      rfFreq          =   1GHz; 
        FloatS      rfMsrRng        = rfLevel-0.; 
      
static  FloatS      baseFS          = 102.4MHz;
static  FloatS      awgOSR          = 1;        

static  FloatS      awgFS           = baseFS  *awgOSR;
static  UnsignedS   awgN            = 1024*16 *awgOSR;
static  FloatS      awgCarrier      = 0;         //digFs/4;   //upconvert awg onto if     

static  FloatS      digOSR          = 1;        
static  FloatS      digFS           = baseFS  *digOSR;
static  UnsignedS   digN            = 1024*16 *digOSR;      

        UnsignedS   N               = digN; 

static  FloatS      toneFreq        = 3MHz;
        FloatS      toneM           = toneFreq*awgN/awgFS;
        UnsignedS   offsetM         = 7;

        FloatS      FS              = digFS  ; 
        FloatS      FF              = FS/N;  
static  FloatS      UTP             = 1./FF;

        FloatS      lo_offset       = -(11MHz ) ; //-digFS/4;   //pos offset inverts the spectrum
        UnsignedS   M               = (MATH.Abs(lo_offset) - MATH.Abs(toneFreq) )*N/FS;
        UnsignedS   M1 = M-0*offsetM;
        UnsignedS   M2 = M-1*offsetM;
        UnsignedS   M3 = M-2*offsetM;
        UnsignedS   M4 = M-3*offsetM;
      
        UnsignedS   avgN            = 512; 

//cout<<setw(FW)<<"FS"        <<setw(FW)<<FS       /1MHz
//    <<setw(FW)<<"FF"        <<setw(FW)<<FF
//    <<setw(FW)<<"toneFreq"  <<setw(FW)<<toneFreq /1MHz
//    <<setw(FW)<<"lo_offset" <<setw(FW)<<lo_offset/1MHz
//    <<endl;
        FloatM1D    pwrDbmMSa;
        FloatM1D    timeMSa         (N);       

        FloatS      awgFilFreq      =   10MHz;  //10 50 
        FloatS      digFilFreq      =  250MHz;
        FloatS      rfFilFreq       =   50MHz;  // 1 25 50 100 200
        FloatS      diplexerFreq    =   50MHz;

        FloatM      measured_g1;
        FloatM      measured_g2;
        FloatM      measured_g3;
        FloatM      measured_g4;

        FloatM      rbRfCalF        ;
        
        SiteIter    si = LoadedSites.Begin();  // first loaded site

static  FloatM1D    bbIa      (awgN/awgOSR);
static  FloatM1D    bbQa      (awgN/awgOSR);

static  StringS     iq_wave             = "deskewTone_iq"; 
static  BoolS       first_run           = true;

        UnsignedM   srcGen      ;
first_run           = true;//TTTTTTTTTTTTTTTTTTTTTTTTTTTT
    if (first_run){
      
        UnsignedM   srcChan     = GetChannel (SRC);
        BoolS       firstOdd    = true;
        BoolS       firstEven   = true;
            
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
            if (useSplitMode)   {firstOdd = true; firstEven = true; }   // RF_GEN_SPLIT mode only uses gen 1 or 2
            if (IsOdd (srcChan[*si]) ){
                if  (firstOdd)  {srcGen [*si] = 1;firstOdd  = false;} 
                else            {srcGen [*si] = 3;                  }   // RF_GEN_PER_PORT mode   
            }else{
                if  (firstEven) {srcGen [*si] = 2;firstEven = false;}               
                else            {srcGen [*si] = 4;                  }   // RF_GEN_PER_PORT mode                  
            }          
            bbIa[*si] = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq + (srcGen [*si]-1)*offsetM*FF, MATH.Rad(FloatS(   0.0)), false); 
            bbQa[*si] = MATH.SineFrequency  (awgFS , awgN, 1.0V, toneFreq + (srcGen [*si]-1)*offsetM*FF, MATH.Rad(FloatS(  90.0)), false);      
        }      
//        RF_MATH.NormalizeToRss  (bbIa, bbQa);

        first_run = false;
    } 


//--------------------------------------------------------------------------------------
        UnsignedS       nAppends = 0;           // 0 to clear file or 1  to append  
static  stringstream    strBuff;                // create string stream buffer
strBuff << fixed << setprecision(3) << right;       // set fixed floating mode, precision and right justify
//strBuff 
////    <<left <<setw(FW*3)<<"# M"         << right<<setw(FW)<<M             <<endl
//    <<left <<setw(FW*3)<<"# N"         << right<<setw(FW)<<N             <<endl
//    <<left <<setw(FW*3)<<"# FS"        << right<<setw(FW)<<FS       /1MHz<<endl
//    <<left <<setw(FW*3)<<"# FF"        << right<<setw(FW)<<FF            <<endl
//    <<left <<setw(FW*3)<<"# toneFreq"  << right<<setw(FW)<<toneFreq /1MHz<<endl
//    <<left <<setw(FW*3)<<"# lo_offset" << right<<setw(FW)<<lo_offset/1MHz<<endl
//;
StringS     sweepFile       = StringS(__func__) ;
BoolS       persistanceOn   = 0; 
BoolS       staggerData     = 0;
//GPFILE.SaveStreamHeader   (sweepFile , strBuff , persistanceOn); // write header
GPFILE.StartDataBlock     (sweepFile , staggerData);
//--------------------------------------------------------------------------------------





if (useSplitMode)   {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_SPLIT   );}
else                {RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT);}

//    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_2TONE_MOD); //Cannot resolve generators/awgs
    RF.DefineSetup  (rfSetup, MSR, RF_MEASURE  );
    RF.ResolveSetup (rfSetup);
    RF.SelectSetup  (rfSetup);
    RF.SetTimeout   (UTP*(avgN+1));   
    
    RF.DeleteWaveform(iq_wave);    
//    RF.DefineWaveform   (iq_wave, SRC,  awgFS, awgFilFreq ,  RF_MODULATION_I_Q, RF_TONE_1);
    RF.DefineWaveform   (iq_wave, SRC,  awgFS, awgFilFreq ,  RF_MODULATION_I_Q, rftone);
    RF.LoadWaveform     (iq_wave, bbIa , bbQa  , rftone);

    RF.EnableModulation (SRC);
    RF.SelectWaveform   (iq_wave, SRC, RF_MODULATION_I_Q );
    RF.ConnectAWG       (         SRC, RF_MODULATION_I_Q, rftone );

   
    RF.SetSource        (SRC, rfLevel , rfFreq ); 
    if (SRC==MSR)   RF.SetMeasureUser (MSR, RF_INCIDENT, rfMsrRng, rfFreq-awgCarrier, lo_offset, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);
    else            RF.SetMeasureUser (MSR, RF_SCALAR  , rfMsrRng, rfFreq-awgCarrier, lo_offset, RF_FILTER_LOW_PASS, rfFilFreq, diplexerFreq);

    RF.Prepare();
    RF.SetDigitizer     (MSR, digFS, digN, digFilFreq, RF_LOW_PRECISION, avgN, RF_AVERAGE_UTP, 1, false); //shouldn't be here

    RF.Prepare();
    RF.StartAWG         (SRC, RF_MODULATION_I_Q , rftone);

    RF.ReadCalFactorsRF (MSR, rbRfCalF );   // get rf cal factor

    Wait_ms(20);
    RF.StartMeasure     (MSR);
    RF.ReadTimeDomain   (MSR, RF_DATA_RAW  , timeMSa    , UTL_VOID);        

    TimeToDbm ( timeMSa , pwrDbmMSa ); 
    pwrDbmMSa   = pwrDbmMSa + rbRfCalF; 

PLOT.Basic  (__func__, "pwr " , CONV.FloatToString(rfFreq/1.0MHz)+"MHz", pwrDbmMSa);  

measured_g1 = pwrDbmMSa[M1];
measured_g2 = pwrDbmMSa[M2];
measured_g3 = pwrDbmMSa[M3];
measured_g4 = pwrDbmMSa[M4];

    // create results table
    //------------------------------------------
cout<<endl;
if (useSplitMode)  {cout<<"#  using    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_SPLIT   ) "; cout<<endl;}
else               {cout<<"#  using    RF.DefineSetup  (rfSetup, SRC, RF_SOURCE_MOD, RF_GEN_PER_PORT) "; cout<<endl;}

cout<<"#  using    RFToneS =  "+rftone; cout<<endl;
cout<<"#"<<endl;

cout<<setw(6)<<"#  SRC"  ; for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<setw(10)<<SRC.GetChannelName(*si);} cout<<endl;
cout<<setw(6)<<"#  GEN"  ; for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<setw(10)<<srcGen[*si];            } cout<<endl;
cout<<setw(6)<<"#  MSR"  ; for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<setw(10)<<MSR.GetChannelName(*si);} cout<<endl;
cout<<"#";  //<<endl;


    GPFILE.AddCol (sweepFile, "M"           , M1    , 6);
    GPFILE.AddCol (sweepFile, "measured"    , measured_g1     );
    GPFILE.EndRow (sweepFile);

    GPFILE.AddCol (sweepFile, ""            , M2    , 6);
    GPFILE.AddCol (sweepFile, ""            , measured_g2     );
    GPFILE.EndRow (sweepFile);

    GPFILE.AddCol (sweepFile, ""            , M3    , 6);
    GPFILE.AddCol (sweepFile, ""            , measured_g3     );
    GPFILE.EndRow (sweepFile);

    GPFILE.AddCol (sweepFile, ""            , M4    , 6);
    GPFILE.AddCol (sweepFile, ""            , measured_g4     );
    GPFILE.EndRow (sweepFile);

    GPFILE.SaveDataBlock    (sweepFile, 1);


ProfileTT::SnapProfileTTime(__func__);
}



