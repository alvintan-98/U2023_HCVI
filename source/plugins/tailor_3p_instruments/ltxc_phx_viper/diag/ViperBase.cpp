// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperBase.cpp
// Description: Viper DCV source file
//

//#include "UnisonDlog.h"
#include "UnisonIncludeDiag.h"
#include "ViperBase.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"
#include "ViperGNUplotSV.h"
//#include "gpib_N1914.h" // for power sensor

bool ViperBase::SetupTaskPassed = true;
bool ViperBase::TaskPassed = true;
bool ViperBase::CalPassed = true;
bool ViperBase::ViperTrace = false;
bool ViperBase::UsingPrototype = false;
bool ViperBase::ExpandedDatalog = false;
int ViperBase::SelectedSlot = 0;
int ViperBase::SelectedChannel = 0;


double ViperBase::Viper_Freq[1000];
int    ViperBase::Viper_Freq_N = 1;
double ViperBase::Viper_Freq7Hz[1000];
double ViperBase::Viper_VCO[1000];
double ViperBase::Viper_LO[1000];
double ViperBase::Viper_IF[1000];
double ViperBase::Viper_PLL[1000];
double ViperBase::Viper_Reference[1000];
double ViperBase::Viper_DDSFreq[1000];
double ViperBase::Viper_TuningWord[1000];
//Source Paths
//double ViperBase::awgRangePaths[VIPER_MAX_SRC_PATHS];
//double ViperBase::awgFilterPaths[VIPER_MAX_SRC_PATHS] ; 
//int ViperBase::txVgaAttenPaths[VIPER_MAX_SRC_PATHS] ; 
//int ViperBase::txVgaFilterPaths[VIPER_MAX_SRC_PATHS] ;
//double ViperBase::awgWaveFormGainPaths[VIPER_MAX_SRC_PATHS] ;   //gain applied to the Awg waveform
//double ViperBase::calLevelPaths[VIPER_MAX_SRC_PATHS] ;




//Measure Paths
int ViperBase::rxIFAttenPaths[VIPER_MAX_MSR_PATHS];
int ViperBase::rxIFFilterPaths[VIPER_MAX_MSR_PATHS];
int ViperBase::rxBBLPFilterPaths[VIPER_MAX_MSR_PATHS];
int ViperBase::rxBBHPFilterPaths[VIPER_MAX_MSR_PATHS];
int ViperBase::rxBBAttenCoarsePaths1[VIPER_MAX_MSR_PATHS];
int ViperBase::rxBBAttenCoarsePaths2[VIPER_MAX_MSR_PATHS];
int ViperBase::rxBBAttenFinePaths[VIPER_MAX_MSR_PATHS];
double ViperBase::digHsbFilterPaths[VIPER_MAX_MSR_PATHS];


double      ViperBase::CalFF =  10e3;
double      ViperBase::CalDigSampleRate = 102.4e6;
int      ViperBase::CalDigNumSamples  = MATH.Round(CalDigSampleRate / CalFF); 
double      ViperBase::CalAwgSampleRate = CalDigSampleRate * 2;
int      ViperBase::CalAwgNumSamples  = CalDigNumSamples * 2;
double      ViperBase::CalLOOffset =  20e6;
int      ViperBase::CalNumberOfAverages = 256;

 int rxIFAttenPaths[VIPER_MAX_MSR_PATHS];
 int rxIFFilterPaths[VIPER_MAX_MSR_PATHS];
 int rxBBLPFilterPaths[VIPER_MAX_MSR_PATHS];
 int rxBBHPFilterPaths[VIPER_MAX_MSR_PATHS];
 int rxBBAttenCoarsePaths1[VIPER_MAX_MSR_PATHS];
 int rxBBAttenCoarsePaths2[VIPER_MAX_MSR_PATHS];
 int rxBBAttenFinePaths[VIPER_MAX_MSR_PATHS];
 double digHsbFilterPaths[VIPER_MAX_MSR_PATHS];







//Calibration Object
VIPER_CAL_OBJECT* ViperBase::CalObj = NULL;



using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace ViperDCV;
//using namespace GX1DiagPatPsr;
//using GX1DiagPatPsr::GX1DiagPatLoader;


extern const char* testModeStrings[17]; // = { "cFI", "cFQ", "cPS", "rFI", "rFQ", "rPS", "dFI", "dFQ", "dPS", "drFI", "drFQ", "drPS", "lDC", "lH2", "lH3", "lNF", "Invalid" }; see ViperChkConnections.cpp



ViperBase::ViperBase()
{

    if((getenv("VIPER_TRACE") != NULL))
    {
        ViperTrace = true;  // enables cout traces in task methods for debug purposes when environment variable DCV_TRACE is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        VIPER_TRACE("ViperBase", "Begin")
    }
    VIPER_TRACE("ViperTrace", ViperTrace)

    //StartTestID = 0;        // default value. must be assigned in tasks
    EndTestID = 2000000000; // same for all tasks

    // disable plots by default
    CP_EnableTimeDomainPlots = false;
    CP_EnableFreqDomainPlots = false;
    VIPER_TRACE("ViperBase", "End")

}

//----------------------------------------------------------------------------
ViperBase::~ViperBase()
{
    VIPER_TRACE("~ViperBase", "Begin")

    VIPER_TRACE("~ViperBase", "End")
}



//----------------------------------------------------------------------------
bool ViperBase::GetViperFreqArray()
{
    VIPER_TRACE("GetViperFreqArray", "Begin")

    bool rtnStatus = true;
    bool getStatus = false;

    // Get the carrier frequencies from xml
    rtnStatus &= getStatus = GetTaskParameter("CarrierFreq_N", Viper_Freq_N, Viper_Freq_N);
    if(getStatus == false) cout << "Internal Error:  ViperBase::GetViperFreqArray Parameter: CarrierFreq_N not in Global Task List." << endl;
    VIPER_TRACE("Viper_Freq_N", Viper_Freq_N)


    // Get the PLL_N from xml
    int pllN = 64;
    rtnStatus &= getStatus = GetTaskParameter("PLL_N", pllN, pllN);
    if(getStatus == false) cout << "Internal Error:  ViperBase::GetViperFreqArray Parameter: PLL_N not in Global Task List." << endl;
    VIPER_TRACE("PLL_N", pllN);

    for( int n = 1; n <= Viper_Freq_N; n++ )
    {
        rtnStatus &= getStatus = GetTaskParameterArrayValueByIndex("CarrierFreq", n, Viper_Freq[n], 0.0);
        if(getStatus == false) cout << "Internal Error:  ViperBase::GetViperFreqArray Parameter: CarrierFreq_" << n << " not in Global Task List." << endl;

        VIPER_TRACE("n", n)
        VIPER_TRACE("Viper_Freq[n]", Viper_Freq[n])

        Viper_Freq7Hz[n] = int(Viper_Freq[n]/7.0 + 0.5) * 7;
        VIPER_TRACE("Viper_Freq7Hz[n]", Viper_Freq7Hz[n])

        Viper_VCO[n] = double(Viper_Freq7Hz[n]) * 2.0 / 7.0;
        VIPER_TRACE("Viper_VCO[n]", Viper_VCO[n])

        Viper_LO[n] = Viper_VCO[n] * 3.0;
        VIPER_TRACE("Viper_LO[n]", Viper_LO[n])

        Viper_IF[n] = Viper_VCO[n] / 2.0;
        VIPER_TRACE("Viper_IF[n]", Viper_IF[n])

        Viper_PLL[n] = pllN;
        VIPER_TRACE("Viper_PLL[n]", Viper_PLL[n]);

        Viper_Reference[n] = Viper_VCO[n] / Viper_PLL[n];
        VIPER_TRACE("Viper_Reference[n]", Viper_Reference[n])

        Viper_DDSFreq[n] = Viper_Reference[n] / 2.0;
        VIPER_TRACE("Viper_DDSFreq[n]", Viper_DDSFreq[n])

        Viper_TuningWord[n] = Viper_DDSFreq[n] * 1024.0 * 256.0;
        VIPER_TRACE("Viper_TuningWord[n]", Viper_TuningWord[n])
    }

    VIPER_TRACE("GetViperFreqArray", "End")
    return( rtnStatus );

} // GetViperFreqArray



IntS ViperBase::GetSrcPathforLevel(int channel, FloatS rfFreq, FloatS sourceLevel)
{
FloatS pathDiff;
FloatS pathDiffMin = 100;
BoolS pathFound = false;
int bestPath = 0;

   for (int n = 0; n < VIPER_MAX_SRC_PATHS; n++) 
   {

      VIPER_TRACE("GetSrcPathforLevel: Viper Get the Source RF cal Factors","");
      double *pwrSensorFactor = GetCalFactor(VIPER_COEFFICIENT_SRC_RF, int(channel),  n+1, 0, 0, 0, 0, 0, 0, (double) rfFreq);
      VIPER_TRACE("GetSrcPathforLevel: Viper Source RF Power Sensor Cal Factor",pwrSensorFactor[0]);

      pathDiff = pwrSensorFactor[0] - sourceLevel;
      if (( pathDiff > 0) && (pathDiff < pathDiffMin )) 
      {
         VIPER_TRACE("GetSrcPathforLevel: Found Path",n);
         pathFound = true;
         pathDiffMin = pathDiff;
         bestPath = n;
      }
  }

   if (!pathFound) cout<< "No Path Found. Level too Large"<<endl; 



   VIPER_TRACE("GetSrcPathforLevel: Returning Path",bestPath);

//TODO Fix
   return(0); 
                
}//GetSrcPathforLevel







void ViperBase::GetViperMsrPaths()
{
   VIPER_TRACE("GetViperMsrPath", "Begin")

rxIFAttenPaths[0]=       15;   
rxIFAttenPaths[1]=       12;
rxIFAttenPaths[2]=       9;

rxIFFilterPaths[0]=       0;
rxIFFilterPaths[1]=       0;
rxIFFilterPaths[2]=       0;

rxBBLPFilterPaths[0] =    0;
rxBBLPFilterPaths[1] =    0;
rxBBLPFilterPaths[2] =    0;

rxBBHPFilterPaths[0] =    0;
rxBBHPFilterPaths[1] =    0;
rxBBHPFilterPaths[2] =    0;

rxBBAttenCoarsePaths1[0] = 3;
rxBBAttenCoarsePaths1[1] = 3;
rxBBAttenCoarsePaths1[2] = 3;

rxBBAttenCoarsePaths2[0] = 3;
rxBBAttenCoarsePaths2[1] = 3;
rxBBAttenCoarsePaths2[2] = 3;

rxBBAttenFinePaths[0] =   5;
rxBBAttenFinePaths[1] =   5;
rxBBAttenFinePaths[2] =   5;

digHsbFilterPaths[0] =    150e6;
digHsbFilterPaths[1] =    150e6;
digHsbFilterPaths[2] =    150e6;

   VIPER_TRACE("GetViperMsrPath", "End")
}

//----------------------------------------------------------------------------
bool ViperBase::TxRxViper( int index, utl_PinSRec& txRxPinSRec,
                   double txInVp, double txCarHz, double txIGn, double txQGn, int txIfAIdx, int txIfQIdx, int txSIdx,
                   double rxCarHz, int rxIfAIdx, int rxIfQIdx, int rxBbHIdx, int rxBbLIdx, int rxBbShort, int rxCsAIdx, int rxFnAIdx, int rxSIdx,
                          double rxWaitSec, double rxOutVp, int testMode, double& rxVal, char *comment)
{
    VIPER_TRACE("TxRxViper", "Begin")

    bool rtnStatus = true;
    double loOff = 0.0;

    // Set the slot and channel to talk to
    StringS pinNameS = txRxPinSRec.GetPinName();
    VIPER_TRACE("pinNameS", pinNameS)
    int slot    = txRxPinSRec.GetBoardSlot();
    VIPER_TRACE("slot", slot)
    int channel = txRxPinSRec.GetBoardChannel();
    VIPER_TRACE("channel", channel)
       int chanIndex = channel - 1;
    VIPER_TRACE("chanIndex", chanIndex)
    VIPER_TRACE("txCarHz", txCarHz) 


    PinM txPin = PinM(pinNameS);
    VIPER_TRACE("txPin", txPin)

    // Viper Register Dump
    if(ViperTrace)
    {
        VIPERDIAG.DumpVDDSRegisters(txPin, false); // transmit
        VIPERDIAG.DumpVDDSRegisters(txPin, true); // receive
        VIPERDIAG.DumpVTHATRegisters(txPin, false); // transmit
        VIPERDIAG.DumpVTHATRegisters(txPin, true); // receive
    }

    //---------------------------------------------------------
    // Set TxCarrier Freq
    //---------------------------------------------------------
    // set Tx carrier frequency to txCarHz
    VIPER_TRACE("TxRxViper", "Set TxRef")   
    if(!SYS.TesterSimulated())
    {

        // Tester code
        // Viper code
        VIPER_TRACE("VIPERDIAG.SetCarrierFrequency( txPin, txCarHz )", "")   
        BoolM srcLocked;
        int waitCount = 0;
        do
        {
        VIPERDIAG.SetCarrierFrequency(txPin, txCarHz);
            VIPERDIAG.SetLOFrequency(txPin, rxCarHz-loOff);
            TIME.Wait( 0.1);
            srcLocked = VIPERDIAG.IsSourceLocked(txPin);
            waitCount++;          
        }
        while( !srcLocked[SITE_1] && waitCount<100 ); 
        VIPER_TRACE("waitCount", waitCount) 

        if(!srcLocked[SITE_1]) cout << "Source PLL not Locked" << endl;
        else if(ViperTrace) cout << "Source PLL  Locked" << endl;
    }
    else
    {
        // Simulator code
    }

    //---------------------------------------------------------
    // Set SWG
    //---------------------------------------------------------
    VIPER_TRACE("TxRxViper", "Set AWG")
    // set SWG I and Q level to nominal value
    // set SWG I Gain to txIGn
    // set SWG Q gain to txQGn

    PinML swgPinIs;   
    PinML swgPinQs;   
    PinM swgPinI;  
    PinM swgPinQ;  
    if(!SYS.TesterSimulated())
    {
        // Tester code
        // Viper code
        VIPER_TRACE("VIPERDIAG.GetSrcDspPinI() and VIPERDIAG.GetSrcDspPinQ()", "")
        swgPinIs =  VIPERDIAG.GetSrcDspPinI();   
        swgPinQs =  VIPERDIAG.GetSrcDspPinQ();   
        VIPER_TRACE("swgPinIs", swgPinIs)
        VIPER_TRACE("swgPinQs", swgPinQs)
        swgPinI =  swgPinIs[chanIndex];   
        swgPinQ =  swgPinQs[chanIndex];   
    }
    else
    {
        // Simulator code
        PinM swgPinI =   "Slot2_AWG_1_AP";  
        PinM swgPinQ =   "Slot2_AWG_1_AN";  
    }
    VIPER_TRACE("swgPinI", swgPinI)
    VIPER_TRACE("swgPinQ", swgPinQ)

    DSPConnectPathS swgConnectPath = DSP_TO_DUT; 
    VIPER_TRACE("swgConnectPath", swgConnectPath)

    FloatS swgRng = 1.25;
    FloatS swgIGain = txIGn;
    FloatS swgQGain = txQGn;
    FloatS swgSampleRate = 51.2e6; //245.76e6; 
    UnsignedS swgNSamples = 51200; //1920000; 
    FloatS swgFreq = 10.0e6; //48.0e6; // Num of Waveform Cycles = swgFreq * swgNSamples / swgSamplingRate
    FloatS swgVpk = txInVp * 10.0;  // txInVp * 20dB 
    VIPER_TRACE("swgRng", swgRng)
    VIPER_TRACE("swgIGain", swgIGain)
    VIPER_TRACE("swgQGain", swgQGain)
    VIPER_TRACE("swgSampleRate", swgSampleRate)
    VIPER_TRACE("swgNSamples", swgNSamples)
    VIPER_TRACE("swgFreq", swgFreq)
    VIPER_TRACE("swgVpk", swgVpk)
    VIPER_TRACE("SwgStartSource( swgPinI, swgPinQ, swgConnectPath, swgRng, swgIGain, swgQGain, swgSampleRate, swgNSamples, swgFreq, swgVpk);", "")
    SwgStartSource(swgPinI, swgPinQ, swgConnectPath, swgRng, swgIGain, swgQGain, swgSampleRate, swgNSamples, swgFreq, swgVpk);

 
    //---------------------------------------------------------
    // Set TX
    //---------------------------------------------------------
    VIPER_TRACE("TxRxViper", "Set TX")

    // set TX Attenuation to txIfAIdx
    VIPER_TRACE("VIPERDIAG.SetTxIfAttenIndex( txPin, txIfAIdx );", txIfAIdx)
    VIPERDIAG.SetTxIfAttenIndex(txPin, txIfAIdx);

    // set TX filter num to txIfQIdx
    VIPER_TRACE("VIPERDIAG.SetTxIfFilterIndex( txPin, txIfQIdx );", txIfQIdx)
    VIPERDIAG.SetTxIfFilterIndex(txPin, txIfQIdx);

    // set TX switch num to txSIdx
    VIPER_ConnectModeS txConnEnum = VIPER_AWG_TO_TX;
    switch( txSIdx )
    {
        case 0:
            txConnEnum = VIPER_AWG_TO_TX; // connected
            break;
        case 1:
            txConnEnum = VIPER_AWG_TO_DUT; // disconnected
            break;
        case 2:
            txConnEnum = VIPER_EXT_TO_TX; // disconnected
            break;
        default:
            txConnEnum = VIPER_AWG_TO_TX; // connected
            break;
    }
    VIPER_TRACE("txSIdx", txSIdx)
    VIPER_TRACE("txConnEnum", txConnEnum)
    VIPER_TRACE("VIPER.Connect( txPin, txConnEnum);", txConnEnum)
    VIPER.Connect(txPin, txConnEnum);

    //---------------------------------------------------------
    // Set Rx Carrier
    //---------------------------------------------------------
    VIPER_TRACE("TxRxViper", "Set RxRef")
    // set Rx carrier frequency to rxCarHz
    PinM rxPin = txPin;
    FloatM loOffM = loOff; 
    FloatM lvlS = 1.0;

    if(!SYS.TesterSimulated())
    {
    VIPER_TRACE("VIPERDIAG.SetLOFrequency( rxPin, rxCarHz-loOff);", "")
        BoolM msrLocked;            
        int waitCount = 0;
        do
        {
            // Tester code
            //Viper code
    VIPERDIAG.SetLOFrequency(rxPin, rxCarHz-loOff);
            TIME.Wait(0.1);
    msrLocked = VIPERDIAG.IsMeasureLocked(rxPin);
            waitCount++;       
        }
        while( !msrLocked[SITE_1] & waitCount<10 ); 

        if(!msrLocked[SITE_1]) cout << "Measure PLL not Locked" << endl;
        else if(ViperTrace) cout << "Measure PLL  Locked" << endl;
    }

    //---------------------------------------------------------
    // Set Rx
    //---------------------------------------------------------
    VIPER_TRACE("TxRxViper", "Set Rx")

    if(!SYS.TesterSimulated())
    { 
        // Tester code
        // set RX Attenuation to rxIfAIdx
        VIPER_TRACE("VIPERDIAG.SetRxIfAttenIndex( rxPin, rxIfAIdx );", rxIfAIdx)
        VIPERDIAG.SetRxIfAttenIndex(rxPin, rxIfAIdx);

        // set RX filter num to rxIfQIdx
        VIPER_TRACE("VIPERDIAG.SetRxIfFilterIndex( rxPin, rxIfQIdx );", rxIfQIdx)
        VIPERDIAG.SetRxIfFilterIndex(rxPin, rxIfQIdx);

        // set RX Baseband hipass filter num to rxBbHIdx
        // set RX Baseband lopass filter num to rxBbLIdx
        VIPER_TRACE("rxBbHIdx", rxBbHIdx)
        VIPER_TRACE("rxBbLIdx", rxBbLIdx)
        VIPER_TRACE("VIPERDIAG.SetRxBBFilterIndex( rxPin, rxBbHIdx, rxBbLIdx );", "")
        VIPERDIAG.SetRxBBFilterIndex(rxPin, rxBbHIdx, rxBbLIdx);
               
        // set RX Baseband I Attenuation num to rxCsAIdx
        // set RX Baseband Q Attenuation num to rxFnAIdx
        VIPER_TRACE("VIPERDIAG.SetRxBBAttenCoarseIndex( rxPin, (0x000C & rxCsAIdx)>>2, 0x3 & rxCsAIdx ); rxCsAIdx", rxCsAIdx)
        VIPER_TRACE("VIPERDIAG.SetRxBBAttenCoarseIndex( rxPin, (0x000C & rxCsAIdx)>>2, 0x3 & rxCsAIdx ); (0x000C & rxCsAIdx)>>2", ((0x000C & rxCsAIdx)>>2) ) 
        VIPERDIAG.SetRxBBAttenCoarseIndex(rxPin, (0x000C & rxCsAIdx)>>2, 0x3 & rxCsAIdx);
        VIPER_TRACE("VIPERDIAG.SetRxBBAttenFineIndex( rxPin, rxFnAIdx ); ", rxFnAIdx) 
        VIPERDIAG.SetRxBBAttenFineIndex(rxPin, rxFnAIdx, rxFnAIdx);



        // set RX Baseband output short num to rxBbShort
        // Write 0x1 to regIdx=2
        if( rxBbShort)
        {
           int rxRegIdx = 2;
           bool isTx = false;
           bool validWrite = WriteTxRxReg( rxPin, isTx, channel, rxRegIdx, rxBbShort);
           if(validWrite == false)
           {
               // Error: Write timed out
               cout << "Error: Time Out - writing RX Reg2 rxBbShort."  << endl;
           }               
        }
        // set RX switch num to rxSIdx
        VIPER_ConnectModeS rxConnEnum = VIPER_DIG_TO_RX;
        switch( rxSIdx )
        {
        case 0:
            rxConnEnum = VIPER_DIG_TO_RX; // connected
            break;
        case 1:
            rxConnEnum = VIPER_DIG_TO_DUT; // disconnected
            break;
        case 2:
            rxConnEnum = VIPER_EXT_TO_RX; // disconnected
            break;
        default:
            rxConnEnum = VIPER_DIG_TO_RX; // connected
            break;
        }
        VIPER_TRACE("rxSIdx", rxSIdx)
        VIPER_TRACE("rxConnEnum", rxConnEnum)
        VIPER_TRACE("VIPER.Connect( rxPin, rxConnEnum);", "")
        VIPER.Connect(rxPin, rxConnEnum);
    }
    else
    {
        // Simulator code
    }

    //---------------------------------------------------------
    // Set DIG
    //---------------------------------------------------------
    VIPER_TRACE("TxRxViper", "Set DIG")
    PinM digPin;
    PinML digPins;
    if(!SYS.TesterSimulated())
    { 
        // Tester code
        // Viper code
        switch( testMode ) // "cFI", "cFQ", "cPS", "rFI", "rFQ", "rPS", "dFI", "dFQ", "dPS", "drFI", "drFQ", "drPS", "lDC", "lH2", "lH3", "lNF", "Invalid" 
        {
        case cFI:
        case rFI:
        case dFI:
        case drFI:
            digPins = VIPERDIAG.GetMsrDspPinI();
            VIPER_TRACE("digPins", digPins)
            digPin = digPins[chanIndex];
        case cFQ:
        case rFQ:
        case dFQ:
        case drFQ:
            digPins = VIPERDIAG.GetMsrDspPinQ();
            digPin = digPins[chanIndex];
        default: 
            digPins = VIPERDIAG.GetMsrDspPinI();
            digPin = digPins[chanIndex];
            break;
        }
    }
    else
    {
        // Simulator code
         digPin = "Slot3_DIG_1_AN"; // I DIGHSB Input for ViperChan1
    }
    VIPER_TRACE("digPin", digPin)

    //---------------------------------------------------------
    // Wait
    //---------------------------------------------------------
    VIPER_TRACE("Wait", rxWaitSec)
    TIME.Wait(rxWaitSec);

    //---------------------------------------------------------
    // Measure
    //---------------------------------------------------------
    VIPER_TRACE("TxRxViper", "Measure")
    DSPConnectPathS digConnect = DSP_TO_DUT;
    double digFreq = swgFreq; // 10MHz 48MHz
    FloatS digRngS = rxOutVp;
    FloatS digFltFreq = 50.0e6;
    FloatS digRate = 102.4e6;
    UnsignedS digNSamps = 102400;
    UnsignedS digAvgs = 256; //64;
    FloatS DC_dBm = 0.0;
    FloatS Fund_dBm = 0.0;
    FloatS Harm2_dBm = 0.0;
    FloatS Harm3_dBm = 0.0;
    FloatS Floor_dBm = 0.0;
    VIPER_TRACE("digConnect", digConnect)
    VIPER_TRACE("digFreq", digFreq)
    VIPER_TRACE("digRngS", digRngS)
    VIPER_TRACE("digFltFreq", digFltFreq)
    VIPER_TRACE("digRate", digRate)
    VIPER_TRACE("digNSamps", digNSamps)
    VIPER_TRACE("digAvgs", digAvgs)
    UnsignedS N1914Channel = channel;
    VIPER_TRACE("N1914Channel", N1914Channel)
    FloatS N1914PowerReading = 0.0;
    switch( testMode ) // "cFI", "cFQ", "cPS", "rFI", "rFQ", "rPS", "dFI", "dFQ", "dPS", "drFI", "drFQ", "drPS", "lDC", "lH2", "lH3", "lNF", "Invalid"
    {
    case cFI:
    case cFQ:
    case cPS:
    case rFI:
    case rFQ:
    case rPS:
    case dFI:
    case dFQ:
    case dPS:
    case drFI:
    case drFQ:
    case drPS:
        // Read Digitizer
        VIPER_TRACE("DigReadWaveform( index, digPin, digConnect, &digFreq, digRngS, digFltFreq, digRate, digNSamps, digAvgs, digAmp_dBm );", "")
        DigReadWaveform(index, digPin, digConnect, &digFreq, digRngS, digFltFreq, digRate, digNSamps, digAvgs, DC_dBm, Fund_dBm, Harm2_dBm, Harm3_dBm, Floor_dBm);
        rxVal = Fund_dBm;
    // Read the power sensor
        if(!SYS.TesterSimulated() &&  PowerSensorFound)
    {
        N1914PowerReading = FloatS(ReadPower_N1914(N1914Channel));
    }
    Current_Power_Sensor_dBm = N1914PowerReading;
    VIPER_TRACE("Current_Power_Sensor_dBm", Current_Power_Sensor_dBm)
        break;
    default:
        rxVal = 0.0; // "lDC", "lH2", "lH3", "lNF" do not require a new waveform reading or power sensor reading
        break;
    }
    VIPER_TRACE("rxVal", rxVal)

    // Viper Register Dump
    if(ViperTrace)
    {
        VIPERDIAG.DumpVDDSRegisters(txPin, false); // transmit
        VIPERDIAG.DumpVDDSRegisters(txPin, true); // receive
        VIPERDIAG.DumpVTHATRegisters(txPin, false); // transmit
        VIPERDIAG.DumpVTHATRegisters(txPin, true); // receive
    }

    //---------------------------------------------------------
    // Append conditions to comment, which contains the Test name to make the datalog comment   
    //---------------------------------------------------------
    char inComment[1000];
    strncpy(inComment, comment, 1000);
    VIPER_TRACE("inComment", inComment)
    snprintf(comment, 999, "Idx[%i]  %s  %s TX: %5.3fV %6.3eHz %5.3fIGn %5.3fQGn IFA%i IFQ%i S%i  RX: %6.3eHz IFA%i IFQ%i BBH%i BBL%i BBG%i ICA%i IFA%i S%i %5.2fmS", 
             index+1, inComment, testModeStrings[testMode], txInVp, txCarHz, txIGn, txQGn, txIfAIdx, txIfQIdx, txSIdx, rxCarHz, rxIfAIdx, rxIfQIdx, rxBbHIdx, rxBbLIdx, rxBbShort, rxCsAIdx, rxFnAIdx, rxSIdx, rxWaitSec * 1000);
    VIPER_TRACE("comment", comment)

    VIPER_TRACE("rtnStatus", rtnStatus)
    VIPER_TRACE("TxRxViper", "End")
    return( rtnStatus );
} // TxRxViper


//----------------------------------------------------------------------------
void ViperBase::SwgStartSource(PinM PinI, PinM PinQ, DSPConnectPathS Connect, FloatS Range, FloatS IGain, FloatS QGain, FloatS SampleRate, UnsignedS NSamples, FloatS Freq, FloatS Vpk)
{
    VIPER_TRACE("SwgStartSource", "Begin")

    FloatS1D SineIWaveform(NSamples, 0.0);
    FloatS1D SineQWaveform(NSamples, 0.0);
    FloatS phaseOffset = 90;
    FloatS IPhase = 0.0;
    FloatS QPhase = MATH.Rad(FloatS(phaseOffset)); 
    BoolS DoSinx = false;    

    SineIWaveform = MATH.SineFrequency(SampleRate, NSamples, Vpk/Range, Freq, IPhase, DoSinx);
    VIPER_TRACE("SineIWaveform", SineIWaveform)
    SineQWaveform = MATH.SineFrequency(SampleRate, NSamples, Vpk/Range, Freq, QPhase, DoSinx);
    VIPER_TRACE("SineQWaveform", SineQWaveform)

    if(!SYS.TesterSimulated()) // TODO...remove when pins get resolved
    {
        PinML swgPins = PinI + PinQ;
        DSP.Initialize(swgPins);
        DSP.Connect(swgPins, Connect, DSP_MODE_DIFF);
        DSP.SetOffsetMode(swgPins, DSP_OFFSET_INTERNAL);
        DSP.SetCommonModeOffset(swgPins, 0.750);
        DSP.SetGain(swgPins, 1.0, DSP_ANALOG_GAIN);     
        DSP.SetStaticDCOutputOnStop(swgPins, 0.750);
                     
       
        StringS WaveformNameI = "sineWaveI";
        DSP.DefineWaveform(WaveformNameI, PinI);
        DSP.SetSampleRate(WaveformNameI, SampleRate);
        DSP.SetFilter(WaveformNameI, DSP_FILTER_LOW_PASS, Freq); //FilterFreq =50e6;
        DSP.SetRange(WaveformNameI, Range);
        DSP.LoadWaveform(WaveformNameI, SineIWaveform);
        DSP.SetGain(PinI, IGain, DSP_DIGITAL_GAIN);
        DSP.Select(WaveformNameI, PinI);

        StringS WaveformNameQ = "sineWaveQ";
        DSP.DefineWaveform(WaveformNameQ, PinQ);
        DSP.SetSampleRate(WaveformNameQ, SampleRate);
        DSP.SetFilter(WaveformNameQ, DSP_FILTER_LOW_PASS, Freq); //FilterFreq =50e6;
        DSP.SetRange(WaveformNameQ, Range);
        DSP.LoadWaveform(WaveformNameQ, SineQWaveform);
        DSP.SetGain(PinQ, QGain, DSP_DIGITAL_GAIN);
        DSP.Select(WaveformNameQ, PinQ);

        DSP.Prepare();
        TIME.Wait(0.001);
        
        DSP.Start(swgPins);
        TIME.Wait(0.001);
    }
    VIPER_TRACE("SwgStartSource", "End")
    
}


//----------------------------------------------------------------------------
void ViperBase::DigReadWaveform(int index, PinM PinIn, DSPConnectPathS Connect, double *pFundFreq, FloatS Range, FloatS FilterFreq, FloatS SampleRate, UnsignedS NSamples, UnsignedS NumAverages, FloatS& DC_dBm, FloatS& Fund_dBm, FloatS &Harm2_dBm, FloatS &Harm3_dBm,FloatS &Floor_dBm)
{
    VIPER_TRACE("DigReadWaveform", "Begin")

    IntS indexS = index;

    if(!SYS.TesterSimulated())
    {
        // Tester

        VIPER_TRACE("PinIn;", PinIn)
        VIPER_TRACE("DSP.Initialize( PinIn);", "")
        DSP.Initialize(PinIn);

        // Connect DIGHSB to input pin
        DSPConnectModeS ConnectMode = DSP_MODE_DIFF;
        VIPER_TRACE("Connect;", Connect)
        VIPER_TRACE("ConnectMode;", ConnectMode)
        VIPER_TRACE("DSP.Connect( PinIn,  Connect, ConnectMode);", "")
        DSP.Connect(PinIn,  Connect, ConnectMode);

        VIPER_TRACE("DSP.SetOffsetMode( PinIn, DSP_OFFSET_INTERNAL);", "")
        DSP.SetOffsetMode(PinIn, DSP_OFFSET_INTERNAL);

        VIPER_TRACE("DSP.SetCommonModeOffset( PinIn, 0.0);", "")
        DSP.SetCommonModeOffset(PinIn, -1.26);

        if(SampleRate < 50e6)
        {
            VIPER_TRACE("DSP.EnableLowSamplingMode(PinIn);", "")
            DSP.EnableLowSamplingMode(PinIn);  
        }
        else
        {
            VIPER_TRACE("DSP.DisableLowSamplingMode(PinIn);", "")
            DSP.DisableLowSamplingMode(PinIn);               
        }
        VIPER_TRACE("DSP.DefineWaveform (WaveformName, PinIn );", "")
        StringS WaveformName = "SingleEndedWave";
        DSP.DefineWaveform(WaveformName, PinIn);

        VIPER_TRACE("DSP.SetSampleRate(WaveformName, SampleRate);", SampleRate)
        DSP.SetSampleRate(WaveformName, SampleRate);

        //FloatS SamplePerPoint = DSP.GetSamplesPerPoint(WaveformName);

        VIPER_TRACE("DSP.SetRange ( WaveformName, Range);", Range)
        DSP.SetRange(WaveformName, Range);
        
        VIPER_TRACE("DSP.SetPoints( WaveformName, NSamples);", NSamples)
        DSP.SetPoints(WaveformName, NSamples);

        VIPER_TRACE("DSP.SetFilter( WaveformName, DSP_FILTER_LOW_PASS, FilterFreq);", FilterFreq)
        DSP.SetFilter(WaveformName, DSP_FILTER_LOW_PASS, FilterFreq); //FilterFreq =50e6;

        VIPER_TRACE("DSP.SetUTPAveraging( WaveformName, NumAverages);", NumAverages)
        DSP.SetUTPAveraging(WaveformName, NumAverages);

        // Select and prepare waveform
        VIPER_TRACE("DSP.Select(WaveformName, PinIn); ", "")
        DSP.Select(WaveformName, PinIn);
        VIPER_TRACE("DSP.Prepare();", "")
        DSP.Prepare();
        TIME.Wait(0.001);
    
        // Start the digitizer and wait for capture to finish
        DSP.SetTimeout(((float)NSamples / (float)SampleRate) * NumAverages * 5.0);

        VIPER_TRACE("DSP.Start( PinIn);", PinIn)
        DSP.Start(PinIn);

        double waitTime = ((double)NSamples / (double)SampleRate) * (double)NumAverages * 1.5;
        VIPER_TRACE("TIME.Wait( waitTime);", waitTime)
        TIME.Wait(waitTime);  //add more time for LowSamplingRate mode SPR need

        VIPER_TRACE("DSP.Wait( PinIn);", PinIn)
        DSP.Wait(PinIn);

        // Read back data
        FloatM1D waveData(NSamples);
        FloatM1D simData(NSamples, 0.0);
        FloatS1D timeDataS1D(NSamples, 0.0);
        VIPER_TRACE("DSP.ReadWaveform( WaveformName, PinIn, waveData, simData);", PinIn)
        DSP.ReadWaveform(WaveformName, PinIn, waveData, simData);
        VIPER_TRACE("waveData", waveData)
        
        timeDataS1D = waveData[SITE_1];
        VIPER_TRACE("timeDataS1D", timeDataS1D)

        FloatS MaxTimeDomain = MATH.Max(timeDataS1D);
        FloatS MinTimeDomain = MATH.Min(timeDataS1D);
        Current_Peak_V = (MaxTimeDomain - MinTimeDomain)/2;
        VIPER_TRACE("MaxTimeDomain", MaxTimeDomain)
        VIPER_TRACE("MinTimeDomain", MinTimeDomain)
        VIPER_TRACE("Current_Peak_V", Current_Peak_V)


        // Calculate the Fundamental Magnitude in dB
        int fundBin = CalculateBin(NSamples, SampleRate, pFundFreq);
        VIPER_TRACE("fundBin", fundBin)

        FloatS1D magFFTS1D(NSamples);
        FloatS1D magFFTdBmS1D(NSamples);
        magFFTS1D = MATH.MagFFT(timeDataS1D); 
        VIPER_TRACE("magFFTS1D", magFFTS1D)
        // Convert to dBm
        magFFTdBmS1D = 10 * MATH.Log( (0.707*magFFTS1D) * (0.707*magFFTS1D) /50 /0.001 );
        VIPER_TRACE("magFFTdBmS1D", magFFTdBmS1D)


        FloatS1D pwrFFTS1D(NSamples);
        FloatS1D pwrFFTdBmS1D(NSamples);
        pwrFFTS1D = MATH.PowerFFT(timeDataS1D); 
        VIPER_TRACE("pwrFFTS1D", pwrFFTS1D)
        // Convert to dBm
        pwrFFTdBmS1D = 10 * MATH.Log( pwrFFTS1D /50 /0.001 ); //TODO- fix variable name
        VIPER_TRACE("pwrFFTdBmS1D", pwrFFTdBmS1D)


        DC_dBm = pwrFFTdBmS1D[0]; 
        Current_DC_dBm = DC_dBm; 
        VIPER_TRACE("DC;", DC_dBm)

        Fund_dBm = pwrFFTdBmS1D[fundBin];
        Current_Fund_dBm = Fund_dBm;
        VIPER_TRACE("Fund_dBm", Fund_dBm)

        Harm2_dBm = pwrFFTdBmS1D[2*fundBin];
        Current_Harm2_dBm = Harm2_dBm;
        VIPER_TRACE("Harm2", Harm2_dBm)

        Harm3_dBm = pwrFFTdBmS1D[3*fundBin];
        Current_Harm3_dBm = Harm3_dBm;
        VIPER_TRACE("Harm3;", Harm3_dBm)

        Floor_dBm = -200.0;
        for( int i=1; i<NSamples/2; i++)
        {
            // skip below fundamental, skirt and harmonics
            if( i==fundBin || i==2*fundBin || i==3*fundBin || i==4*fundBin || i==5*fundBin || (i<(fundBin+fundBin/2) ) ) continue;
            // find floor
            if( pwrFFTdBmS1D[i] > Floor_dBm) Floor_dBm = pwrFFTdBmS1D[i];
        }
        Current_Floor_dBm = Floor_dBm;
        VIPER_TRACE("Floor",Floor_dBm)

        if(ViperTrace)
        {
            for(int i = 9950; i<10050 ; i++)
            {
                std::cout << "     pwrFFTdBmS1D[" << i << "] =" << pwrFFTdBmS1D[i] << std::endl;
            }
        }

        if(CP_EnableTimeDomainPlots)
        {
            StringS plotTitle = StringS("Time Domain: Pin") +  PinIn.GetText() + StringS("Spec") + (indexS+1).GetText();
            ViperGNUPlotSV tdPlot("TimeDomainPlot");
            tdPlot.SetTitle(plotTitle);
            tdPlot.SetBinaryDataFileMode(false);
            tdPlot.SetPersist(true);
            tdPlot.PlotYSeries(0, timeDataS1D.Slice(0,102)); // FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true
            tdPlot.Close();
        }
        if(CP_EnableFreqDomainPlots)
        {
            StringS plotTitle  = StringS("Frequency Domain Power: Pin") +  PinIn.GetText() + StringS("Spec") + (indexS+1).GetText();
            ViperGNUPlotSV freqPlotSV("FreqDomainPwrPlot");
            freqPlotSV.SetTitle(plotTitle);
            freqPlotSV.SetBinaryDataFileMode(false);
            freqPlotSV.SetPersist(true);
            freqPlotSV.PlotYSeries(0, pwrFFTdBmS1D);
            freqPlotSV.Close(); 
        }
    }
    else // Sim
    {
        Fund_dBm = 0.0;
        VIPER_TRACE("Sim: Fund_dBm", Fund_dBm)
    }
    VIPER_TRACE("DigReadWaveform", "End")
    
} // ViperBase::DigReadWaveform


//----------------------------------------------------------------------------
int ViperBase::CalculateBin(int    N,          // (in)    number of samples
                 double Fs,         // (in)    sampling frequency
                 double *Ftone)     // (inout) desired tone frequency
{
    VIPER_TRACE("CalculateBin", "Begin")

    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;

   //cout<<"nUM SAMPLES: "<< N <<  "  Sample Rate: " << Fs<<"  Frequency:"<< *Ftone<<endl;

    M_local =  (*Ftone * (double)(N)) / Fs;         // calculate fractional M:
    M  =  (int)(M_local + 0.5);                  // round to get an integer value for M:
    Mtemp = M;

    *Ftone = ((double)(M)) * Fs / ((double)N); // calculate actual bin tone
    while( Mtemp > (N / 2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if(Mtemp < 0)
        {
            Mtemp = (Mtemp * (-1));
        }
    }           
    M = (int)Mtemp;

    VIPER_TRACE("CalculateBin", "End")
    return M;
} // RF32CheckAwgToGenerator::CalculateBin()

void ViperBase::ConfigureCalObject(VIPER_DIAG_TYPE diag_type)
{
	// cal object pointer
	CalObj = VIPERDIAG.GetCalObject();
FILE*a=fopen("/tmp/viper", "a+");fprintf(a, "VB::CCO %08lX\n", (uintptr_t)CalObj);fclose(a);

	// setup cal object
	if (diag_type == VIPER_DIAG_TYPE_CAL)
	{
		CalObj->SetupCalObject(RF_CALIBRATION_FULL_CAL);
		CalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
	}

	// collect board info
	ClearInstalledBoardSlotMap();
	char key[10];
	int slot = 1;
	sprintf(key, "VIPER-%d", slot); 
	StringS part = SYSTEMDIAG.ReadPartNumber(slot) + "-" + SYSTEMDIAG.ReadBoardVersion(slot) + "-" + SYSTEMDIAG.ReadBoardRevision(slot);
	AddBoardSlotToInstalledMap(key, (const char*)part, atol((const char*)(SYSTEMDIAG.ReadSerialNumber(slot))));
	slot = 2;
	sprintf(key, "AWGHSB-%d", slot); 
	part = SYSTEMDIAG.ReadPartNumber(slot) + "-" + SYSTEMDIAG.ReadBoardVersion(slot) + "-" + SYSTEMDIAG.ReadBoardRevision(slot);
	AddBoardSlotToInstalledMap(key, (const char*)part, atol((const char*)(SYSTEMDIAG.ReadSerialNumber(slot))));
	slot = 3;
	sprintf(key, "DIGHSB-%d", slot); 
	part = SYSTEMDIAG.ReadPartNumber(slot) + "-" + SYSTEMDIAG.ReadBoardVersion(slot) + "-" + SYSTEMDIAG.ReadBoardRevision(slot);
	AddBoardSlotToInstalledMap(key, (const char*)part, atol((const char*)(SYSTEMDIAG.ReadSerialNumber(slot))));
}

double* ViperBase::GetCalFactor(int mode, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency)
{
	return CalObj->Get((UTL::RF_CALIBRATION_COEFFICIENT_TYPE)mode, k1, k2, k3, k4, k5, k6, k7, k8, frequency);
}

void ViperBase::SetCalFactor(int mode, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency, double factor[])
{
FILE*a=fopen("/tmp/viper", "a+");fprintf(a, "VB:SCF %08lX\n", (uintptr_t)CalObj);fclose(a);
	CalObj->Set((UTL::RF_CALIBRATION_COEFFICIENT_TYPE)mode, k1, k2, k3, k4, k5, k6, k7, k8, frequency, factor);
}

 


FloatS1D ViperBase::CreateWaveForm(IntS1D bins, FloatS SampleRate, UnsignedS NumPoints)
{


                //Generate the Multi Tone
                FloatS1D ix(NumPoints), qx(NumPoints);
                MD_MATH.GenerateMultitone(ix, bins);
                MD_MATH.GenerateMultitone(qx, bins, -90.0);


                UnsignedS NumPointsTotal = NumPoints*6;

//TODO reenable whe math api is ready
                //MD_MATH.AppendCopy(ix, 1); //copy array and append it to the end of the first array
               // MD_MATH.AppendCopy(qx, 1); //copy array and append it to the end of the first array


                FloatS1D cplxAllI;
                FloatS1D cplxAllQ;
                FloatS1D zeros(ix.GetSize(), 0.0); //create a zeror array

               // qx*=-1.0;
                MD_MATH.InterleaveComplex(ix, zeros, cplxAllI);   //interleave ix with 0s. Looks Like [I1,0,I2,0...]
                MD_MATH.InterleaveComplex(zeros, qx, cplxAllQ);   //interleave iq with 0s. Looks Like [0,Q1,0,Q2...]

//TODO is there redundant code here
//It Looks pick element is changing   cplxAllQ from  [0,Q1,0,Q2....Qn] to  [Qn,0,Q1,0,Q2....0]

                cplxAllI.Resize(NumPointsTotal*2); //x2 cplx
                cplxAllQ.Resize(NumPointsTotal*2);
                FloatS1D cplxAllQDel(NumPointsTotal*2);

                VP.PickElements(cplxAllQ, 0, 1, NumPointsTotal*2-1, cplxAllQDel, NumPoints*4, 1, NumPoints*4);
                cplxAllQ = cplxAllQDel;


               FloatS1D it, qt;
               
               MD_MATH.DeInterleaveComplex(cplxAllQ, it, qt);

//TODO reenable whe math api is ready
//               MD_MATH.CarrierRotation(it, qt, 0.0);
               MD_MATH.InterleaveComplex(it, qt, cplxAllQ);
  FloatS1D    cplxA = cplxAllI + cplxAllQ;



//FloatS1D cplxA;

               return cplxA;

}//CreateWaveForm







void ViperBase::SourceWaveForm(PinML swgPins, FloatS1D iArray , FloatS1D qArray, FloatS sampleRate , FloatS AwgRange, FloatS awgFilter, FloatS digitalGain, FloatS IBalanceOffset,FloatS QBalanceOffset)
{
FloatS IOffset = 1.5/2;
FloatS QOffset = 1.5/2;
StringS WaveformNameI = "IWaveForm";
StringS WaveformNameQ = "QWaveForm";
PinM swgPinI = swgPins[0];
PinM swgPinQ = swgPins[1];


//DSP.SetDUTImpedance(swgPinI,50);
//DSP.SetDUTImpedance(swgPinQ,50);



               //MD_MATH.NormalizeToRss(iArray, qArray);


//cout<<"Max Value i Array After Gain Imbalance: "<< MATH.Max(iArray) <<  endl;
//cout<<"Max Value q Array After Gain Imbalance: "<< MATH.Max(qArray) <<  endl;


 if (digitalGain > 1)
 {
    cout<< "Dsp Gain too Large: "<< digitalGain << "\tSetting to Max: 1" << endl;
    digitalGain = 1;
 }

                    VIPER_TRACE("Connect AWG", "DSP_TO_DUT. DSP_MODE_DIFF");
                    DSP.Connect(swgPins,  DSP_TO_DUT, DSP_MODE_DIFF);

                    VIPER_TRACE("SetOffsetMode", "DSP_OFFSET_INTERNAL");
                    DSP.SetOffsetMode (swgPins, DSP_OFFSET_INTERNAL);

                    VIPER_TRACE("DefineWaveform", "WaveformNameI");
                    DSP.DefineWaveform (WaveformNameI, swgPinI);

                    VIPER_TRACE("SetSampleRate", sampleRate);
                    DSP.SetSampleRate  (WaveformNameI, sampleRate);

                    VIPER_TRACE("SetFilter", awgFilter);
                    DSP.SetFilter      (WaveformNameI, DSP_FILTER_LOW_PASS, awgFilter);


                    VIPER_TRACE("Connect AWG", "DSP_TO_DUT. DSP_MODE_DIFF");
                    DSP.Connect(swgPins,  DSP_TO_DUT, DSP_MODE_DIFF);

                    VIPER_TRACE("SetRange", AwgRange);
                    DSP.SetRange       (WaveformNameI, AwgRange);

                    VIPER_TRACE("SetCommonModeOffset", IOffset);
                    DSP.SetCommonModeOffset (swgPinI,IOffset);

                    VIPER_TRACE("LoadNormalizedWaveform", WaveformNameI);
                    DSP.LoadNormalizedWaveform   (WaveformNameI, iArray);

                    VIPER_TRACE("Set Analog Gain", 1.0);
                    DSP.SetGain  (swgPinI, 1.0, DSP_ANALOG_GAIN);   
                      
                    VIPER_TRACE("Set Digital Gain", digitalGain);	  
                    DSP.SetGain        (swgPinI, digitalGain, DSP_DIGITAL_GAIN);

                    VIPER_TRACE("Select", DSP_ANALOG_GAIN);
                    DSP.Select         (WaveformNameI, swgPinI);


                    DSP.DefineWaveform(WaveformNameQ, swgPinQ);
                    DSP.SetSampleRate  (WaveformNameQ, sampleRate);
                    DSP.SetFilter      (WaveformNameQ, DSP_FILTER_LOW_PASS, awgFilter);      
                    DSP.SetRange       (WaveformNameQ, AwgRange);
                    DSP.LoadNormalizedWaveform   (WaveformNameQ, qArray);
                    DSP.SetCommonModeOffset (swgPinQ,QOffset);
                    DSP.SetGain  (swgPinQ, 1.0, DSP_ANALOG_GAIN);
                    DSP.SetGain        (swgPinQ, digitalGain, DSP_DIGITAL_GAIN);
                    DSP.Select         (WaveformNameQ, swgPinQ);
                    DSP.SetStaticDCOutputOnStop(swgPins, 0.0);
                    DSP.Prepare();





    FloatS1D pdaci, ndaci;
    FloatS1D pdacq, ndacq;

    utl_IPinML internal_pin = UTL_GetInternalPinML(swgPinI);
    utl_IPinMLIter      piter;
    piter = internal_pin.Begin();

    int  slot= (*piter).GetBoardSlot();
    int  chan =(*piter).GetBoardChannel();


    VIPERDIAG.GetCompensationDacs(swgPinI, pdaci, ndaci);
    VIPERDIAG.GetCompensationDacs(swgPinQ, pdacq, ndacq);

    float compDacValueP,compDacValueN;
    VIPERDIAG.GetCompDacCalFactors (slot, chan, AwgRange ,compDacValueP, compDacValueN);
    //cout<<"AwgHsb I CompDac Calfactors from AWG Driver. compDacValueP: " << compDacValueP << ".\tcompDacValueN: " << compDacValueN << endl;

    pdaci[0] = compDacValueP + IBalanceOffset;
    ndaci[0] = compDacValueN - IBalanceOffset;

    internal_pin = UTL_GetInternalPinML(swgPinQ);
    piter = internal_pin.Begin();
    chan =(*piter).GetBoardChannel();
    VIPERDIAG.GetCompDacCalFactors (slot, chan, AwgRange ,compDacValueP, compDacValueN);

      // cout<<"AwgHsb Q CompDac Calfactors from AWG Driver. compDacValueP: " << compDacValueP << ".\tcompDacValueN: " << compDacValueN << endl;






pdacq = compDacValueP + QBalanceOffset;
ndacq = compDacValueN - QBalanceOffset;

      // cout<< "pdaci Level: " << pdaci <<"\tndaci Level: "<<ndaci  << "\tpdacq Level: " << pdacq  <<"\tqdaci Level: "<<ndacq  << endl;

    FloatS limitVoltage = 1.9;
    
    //Protect the Transmitter
    if ( pdaci > limitVoltage)
    {
       pdaci = limitVoltage;
       cout<< "ERROR Comp Dac I P Overrange Setting to " << limitVoltage  <<endl;
    }
    if ( ndaci < -limitVoltage)
    {
       ndaci = -limitVoltage;
       cout<< "ERROR Comp Dac I N Overrange Setting to " << -limitVoltage  <<endl;
    }

    if ( pdacq > limitVoltage)
    {
       pdacq = limitVoltage;
       cout<< "ERROR Comp Dac Q P Overrange Setting to " << limitVoltage <<endl;
    }
    if ( ndacq < -limitVoltage)
    {
       ndacq = -limitVoltage;
       cout<< "ERROR Comp Dac Q N Overrange Setting to " << -limitVoltage <<endl;
    }

    VIPERDIAG.SetCompensationDacs(swgPinI, pdaci[0], ndaci[0]);
    VIPERDIAG.SetCompensationDacs(swgPinQ, pdacq[0], ndacq[0]);
/*



{
    VIPERDIAG.GetCompensationDacs(swgPinI, pdaci, ndaci);
    VIPERDIAG.GetCompensationDacs(swgPinQ, pdacq, ndacq);
    VIPER_TRACE("After GetCompensationDacs swgPinI pdaci", pdaci);
    VIPER_TRACE("After GetCompensationDacs swgPinI ndaci", ndaci);
    VIPER_TRACE("After GetCompensationDacs swgPinI pdacq", pdacq);
    VIPER_TRACE("After GetCompensationDacs swgPinI ndacq", ndacq);
}

*/
      DSP.Start(swgPins);
      TIME.Wait(0.001);

}




/*
void ViperBase::SetCalibratedSource(PinM viperPin , FloatS1D IWaveForm , FloatS1D QWaveForm, FloatS awgSampleRate ,FloatS rfFreq , FloatS awgFilter,FloatS sourceLevel)
{
      PinM swgPinI; 
      PinM swgPinQ;
      int channel = 1;

ViperDiag::SOURCE_SETTINGS sourceSettings ;






   if (viperPin.GetName() == "Slot1_VIPER_1") 
   {
      swgPinI = "Slot2_AWG_1_BP";
      swgPinQ  = "Slot2_AWG_2_BP";
      channel = 1;

   }
   else
   {
      swgPinI = "Slot2_AWG_1_BP";   //TODO put second channel AWG pins here
      swgPinQ = "Slot2_AWG_2_BP";  //TODO put second channel AWG pins here
       channel = 2;
   }
PinML   swgPins = swgPinI + swgPinQ;


            //Get the path and the maxLevel For Source path
            IntS pathIndex = 0; 


sourceSettings = ViperDiag::GetSourceSettings(pathIndex+1);




            
            
            VIPER_TRACE("Viper Set The Transmit Path", pathIndex);
            VIPERDIAG.SetTxIfAttenIndex(viperPin, sourceSettings.IFAttenuator);
            VIPERDIAG.SetTxIfFilterIndex(viperPin, sourceSettings.IFFilter);
            FloatS awgRange = sourceSettings.AWGRange;
            awgFilter = sourceSettings.AWGFilter;
            FloatS awgWaveFormGain = sourceSettings.AWGWaveformGain;
            //cout<<"awgWaveFormgain From Table: " <<awgWaveFormGain <<endl;


            VIPER_TRACE("Viper Channel",channel);
            VIPER_TRACE("Viper Path Index",pathIndex);
            VIPER_TRACE("Viper rfFreq",rfFreq);



double slope;
double intercept;

            VIPER_TRACE("Viper Get the Source RF cal Factors","");
            double *calFactors = GetCalFactor(VIPER_COEFFICIENT_SRC_RF, int(channel),  pathIndex+1, 0, 0, 0, 0, 0, 0, rfFreq);
            VIPER_TRACE("Viper Source RF Power Sensor Cal Factor",calFactors[0]);



  
slope = calFactors[0];
intercept = calFactors[1];
if (ViperTrace)   cout<<"Slope:" << slope <<"\tIntercept: "<< intercept  <<endl;


            FloatS dspGain = slope * MATH.Pow(10,sourceLevel/20);



VIPER_TRACE("Viper dspGain Calculated from cal factor and Level",dspGain);
            

            //Adjust dspGain for waveform based on Required Level
            awgWaveFormGain *= dspGain;
            VIPER_TRACE("WaveFormGain calculated using Calibrated level and gain for path: ", awgWaveFormGain);




            VIPER_TRACE("Viper Get the Source DC cal Factors","");
            double  *OffsetCalFactors = GetCalFactor(VIPER_COEFFICIENT_SRC_DC_OFFSET, int(channel), pathIndex+1, 0, 0, 0, 0, 0, 0, (double)rfFreq);

            FloatS IBalanceOffset = OffsetCalFactors[0];
            FloatS QBalanceOffset = OffsetCalFactors[1];
            VIPER_TRACE("IBalanceOffset: ", IBalanceOffset);
            VIPER_TRACE("QBalanceOffset: ", QBalanceOffset)


            VIPER_TRACE("Viper Get the Source IQ Imbalance cal Factors","");
            double  *IQImbalance =  GetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, int(channel), pathIndex+1,IntS(modFrequency/1e6), 0, 0, 0, 0, 0,(double)rfFreq);
            FloatS IQGainImbalance =  IQImbalance[0];
            FloatS IQQuadrature  = IQImbalance[1];
            FloatS IQSqew = IQImbalance[2];



            VIPER_TRACE("IQGainImbalance: ", IQGainImbalance);
            VIPER_TRACE("IQQuadrature: ", IQQuadrature);
            VIPER_TRACE("IQSqew: ", IQSqew);


            VIPER_TRACE("Viper Apply the cal Factors","");
            //MD_MATH.SkewIQ(IWaveForm, QWaveForm, awgSampleRate, -IQSqew);

            if (IQGainImbalance <= 1)
               IWaveForm *= IQGainImbalance;
            else
               QWaveForm /= IQGainImbalance;
 
            MD_MATH.QuadraturePhaseCorrection(IWaveForm, QWaveForm, IQQuadrature);

            //Start the Waveform
            VIPER_TRACE("Source WaveForm", "");
            SourceWaveForm(swgPins, IWaveForm, QWaveForm, awgSampleRate, awgRange, awgFilter, awgWaveFormGain,  IBalanceOffset, QBalanceOffset);
            TIME.Wait(0.1);



}//source Calibrated wave form
*/


FloatM1D ViperBase::Capture(PinM m_DspPin ,const FloatS &sampleRate, const UnsignedS &numPoints , const UnsignedS &averages, const FloatS &filter, const FloatS &level)
{
    FloatS DigRange  = 0.077;       //max digitizer gain
    FloatS ff = sampleRate/numPoints;

   
    DSP.Connect(m_DspPin, DSP_TO_DUT,DSP_MODE_DIFF);
    DSP.SetOffsetMode (m_DspPin, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(m_DspPin, -1.26);

    DSP.DefineWaveform("wave", m_DspPin);
    DSP.SetUTPAveraging("wave", averages);
    DSP.SetPoints("wave", numPoints);
    DSP.SetRange("wave", DigRange);
    VIPER_TRACE("SetSampleRate",sampleRate);
    DSP.SetSampleRate("wave", sampleRate);  

    DSP.SetFilter      ("wave", DSP_FILTER_LOW_PASS, filter); 
    DSP.Select("wave", m_DspPin);
    VIPER_TRACE("Prepare WaveForm", "");


    //Because Prepare wipes these out. Get them and put them back after prepare
    FloatS1D pdaci, ndaci;
    FloatS1D pdacq, ndacq;

      PinML  swgPinI =  VIPERDIAG.GetSrcDspPinI();   
      PinML  swgPinQ =  VIPERDIAG.GetSrcDspPinQ();  



    VIPERDIAG.GetCompensationDacs(swgPinI, pdaci, ndaci);
    VIPERDIAG.GetCompensationDacs(swgPinQ, pdacq, ndacq);




    DSP.Prepare();
//Because Prepare wipes these out reset them
    VIPERDIAG.SetCompensationDacs(swgPinI, pdaci[0], ndaci[0]);
    VIPERDIAG.SetCompensationDacs(swgPinQ, pdacq[0], ndacq[0]);


    TIME.Wait(0.01);

    VIPER_TRACE("Start WaveForm", "");
    DSP.Start(m_DspPin);

    VIPER_TRACE("WaveForm Started", "");
    TIME.Wait((1/sampleRate) * numPoints * averages * 1.5);

    DSP.Wait(m_DspPin);
    UnsignedS arraySize = numPoints;
    FloatM1D data(arraySize);
    FloatM1D simu(arraySize);


    VIPER_TRACE("ReadWaveform","");
    DSP.ReadWaveform("wave", m_DspPin, data, simu);

    return(data);
}



bool ViperBase::WriteTxRxReg(PinM& txrxPin, bool isTx, int chan, int regIdx, int data)
{
    VIPER_TRACE("WriteTxRxReg", "Begin")
    VIPER_TRACE("txrxPin", txrxPin)
    VIPER_TRACE("isTx", isTx)
    VIPER_TRACE("chan", chan)
    VIPER_TRACE("regIdx", regIdx)
    VIPER_TRACE("data", data)

    bool rtnBool = false;

    //write to TX1_WAVEG the data with the 1 bit set in bit 12 (Write Operation), register you want in bits 11:8 (Waveguide Reg addr) and the data in bits 7:0 
    int regData = (1 << 12) | (regIdx << 8) | data;
    VIPERDIAG.WriteRegVTHAT(txrxPin, (isTx == true ? (chan == 1 ? VTHAT_TX1_WAVEG : VTHAT_TX2_WAVEG) : (chan == 1 ? VTHAT_RX1_WAVEG : VTHAT_RX2_WAVEG)), regData  );

    //write to the WAVEG_CTRL register the the bit for TX1_XFER set. 
    VIPERDIAG.WriteRegVTHAT(txrxPin, VTHAT_WAVEG_CTRL, (isTx==true ? (chan==1 ? 0x0002 : 0x0008) : (chan==1 ? 0x0001 : 0x0004) )  );

    //For waiting on the busy read back that bit from WAVEG_CTRL until it goes low.
    int busy = 1;
    int count = 0;
    int busyMask = (isTx==true ? (chan==1 ? 0x0002 : 0x0008) : (chan==1 ? 0x0001 : 0x0004) ) ;
    while( busy && count < 10000 )
    {
        UnsignedM busyM = VIPERDIAG.ReadRegVTHAT(txrxPin, VTHAT_WAVEG_CTRL);
        busy = busyM[SITE_1];
        busy = busy & busyMask;
        count++;
    }
    VIPER_TRACE("count", count)
    VIPER_TRACE("busy", busy)

    if( !busy)
    {
        rtnBool =  true;
    }

    VIPER_TRACE("WriteTxRxReg", "End")

    return( rtnBool );
} // WriteTxReg

bool ViperBase::ReadTxRxReg(PinM& txrxPin, bool isTx, int chan, int regIdx, int& rtnData)
{
    VIPER_TRACE("ReadTxRxReg", "Begin")
    VIPER_TRACE("txrxPin", txrxPin)
    VIPER_TRACE("isTx", isTx)
    VIPER_TRACE("chan", chan)
    VIPER_TRACE("regIdx", regIdx)
    VIPER_TRACE("rtnData", rtnData)

    bool rtnBool = false;
    rtnData = 0xFF;

    //write to TX1_WAVEG the data without  the 1 bit set in bit 12 (Read Operation), register you want in bits 11:8 (Waveguide Reg addr) 
    int regData = 0x0000 | (regIdx<<8);
    VIPERDIAG.WriteRegVTHAT(txrxPin, (isTx == true ? (chan == 1 ? VTHAT_TX1_WAVEG : VTHAT_TX2_WAVEG) : (chan == 1 ? VTHAT_RX1_WAVEG : VTHAT_RX2_WAVEG)), regData );

    //write to the WAVEG_CTRL register the the bit for TX1_XFER set.
    VIPERDIAG.WriteRegVTHAT( txrxPin, VTHAT_WAVEG_CTRL, (isTx==true ? (chan==1 ? 0x0002 : 0x0008) : (chan==1 ? 0x0001 : 0x0004) ) );

    //For waiting on the busy read back that bit from WAVEG_CTRL until it goes low.
    int busy = 1;
    int count = 0;
    int busyMask = (isTx==true ? (chan==1 ? 0x0002 : 0x0008) : (chan==1 ? 0x0001 : 0x0004) ) ;
    while( busy && count < 10000 )
    {
        UnsignedM busyM = VIPERDIAG.ReadRegVTHAT(txrxPin, VTHAT_WAVEG_CTRL);
        busy = busyM[SITE_1];
        busy = busy & busyMask;
        count++;
    }
    VIPER_TRACE("count", count)
    VIPER_TRACE("busy", busy)

    //read from the TX1_WAVEG_RD register to get your data
    int readMask = 0x00FF;
    if(!busy)
    {
        UnsignedM dataM = VIPERDIAG.ReadRegVTHAT(txrxPin, (isTx==true ? (chan == 1 ? VTHAT_TX1_WAVEG_RD : VTHAT_TX2_WAVEG_RD) : (chan == 1 ? VTHAT_RX1_WAVEG_RD : VTHAT_RX2_WAVEG_RD)));
        VIPER_TRACE("dataM", dataM)
        rtnData = dataM[SITE_1];
        rtnData = rtnData & readMask;
        rtnBool = true;
    }

    VIPER_TRACE("rtnData", rtnData)
    VIPER_TRACE("rtnBool", rtnBool)
    VIPER_TRACE("ReadTxRxReg", "End")
    return( rtnBool );

} // ReadTxReg


std::vector<std::string> ViperBase::split_string(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
    comment_found = st.find("#");  //Find a comment on the line
    if(comment_found == std::string::npos)    //We didnt find a comment
    {
       // printf("            No Comment on line\n");
        string_stop = st.size(); 
    }
    else
    {
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }
    
    if(string_start == string_stop) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return(tokens);  
    }
    const char* delims = ",";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims ); 
    std::string space = " ";   
    while(delimiter_found != std::string::npos)
    {
/*        // Move past leading spaces
        while( no_comment_string.substr(string_start,1) == space)
        {
            string_start++;
        }
*/
       // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));
       // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }
    
    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain. 
    unsigned num_tokens = tokens.size();
    for(int i = 0;i<num_tokens;i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r " );    
        if(delimiter_found == std::string::npos)
        {
            tokens.erase (tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }  
    }
    
    if(0)
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for(int i = 0;i<num_tokens;i++)
        {
            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return(tokens);
}


void ViperBase::OpenCouplerCalFiles(PinML ViperPins)
{
        StringS pathName;
        pathName = "/opt/ltx_nic/calfiles/ViperCouplerCalFiles";
        ViperCouplerCalObject =  new RFUserCal(ViperPins[0],3);
        ViperCouplerCalObject->turnOff();
        cout << "Loading Coupler Cal files from " << pathName <<endl;
        ViperCouplerCalObject->Load(pathName);
}//OpenCouplerCalFiles


void ViperBase::CloseCouplerCalFiles()
{

        delete ViperCouplerCalObject; 

}//OpenCouplerCalFiles







IntS ViperBase::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    double Nyquist = sample_rate/2.0;
    double Fourier = sample_rate/FloatS((double)num_samples);
    double aliasfreq;
    //int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));

    int NyquistBand =  ((int)(MATH.Abs(signal_freq)/Nyquist));

    if((NyquistBand % 2) == 0)
        //aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist); 
        aliasfreq = MATH.Abs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
    else
        //aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());
         aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-MATH.Abs(signal_freq.GetScalarValue());

    return(MATH.Round(FloatS(aliasfreq/Fourier)));
}
