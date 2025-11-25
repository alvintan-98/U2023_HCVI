#include "UTL_ModDemodBluetoothCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "ModDemodBluetoothCalcImpl.h"
#include "BufferedData.h"

namespace UTL {
    namespace APPS {
    
    
BluetoothCalc::BluetoothCalc(const StringS &SetupName, const PinM &MeasurePin) 
: BaseCalc(std::move(std::unique_ptr<BluetoothCalcImpl>(new BluetoothCalcImpl(SetupName, MeasurePin))))
{
}

BluetoothCalc::~BluetoothCalc()
{}

auto BluetoothCalc::calc() -> BluetoothCalcImpl*
{  return static_cast<BluetoothCalcImpl*>(BaseCalc::calc()); }

auto BluetoothCalc::calc() const -> BluetoothCalcImpl const*
{  return static_cast<BluetoothCalcImpl const*>(BaseCalc::calc()); }
    

void BluetoothCalc::Initialize()
{
    //Signal Description 
    SignalSetSampleRate(0);
    SignalSetType(BLUETOOTH_LE_1M);

    // Demodulation Specific Configuration
    calc()->setup()->EnableCalc(true);
    DemodSetDebug(0);
    calc()->setup()->DemodSetExpectedNumComplexSamples(0);
    DemodSetBurstStartOffset(0);
    DemodSetNumBurstsToBeAnalyzed(-1);
    DemodEnablePacketLengthPduMask(false);
    
    // Demodulation Results Settings
    DemodEnableMeasuredTimeDomainResult(false);
}

//***********************************
//Signal Description 
//***********************************
void BluetoothCalc::SignalSetSampleRate(const FloatS captureSampleRate)
{
    calc()->setup()->SignalSetSampleRate(captureSampleRate);
    calc()->setup()->SetCalcSampleRate(captureSampleRate);
}

void BluetoothCalc::SignalSetType(const BLUETOOTH_TYPE btType)
{
    calc()->setup()->SignalSetSymbolRate(btType);
}

//************************************
//Demodulation Specific Configuration
//************************************
void BluetoothCalc::DemodSetDebug(const IntS debugLevel)
{
    calc()->setup()->DemodSetDebug(debugLevel);
}

void BluetoothCalc::DemodEnable(const BoolS enable)
{
    calc()->setup()->EnableCalc(enable);
}

//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void BluetoothCalc::DemodSetOffsetSamples(const UnsignedM &OffsetSamples) 
{
    calc()->setup()->SetOffsetSamples(OffsetSamples);
}
//Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM BluetoothCalc::DemodGetOffsetSamples()
{
    return calc()->setup()->CalcOffsetSamples();
}

//Sets the number of measure samples used for calculation
void BluetoothCalc::DemodSetCalcSamples(const UnsignedS &CalcSamples)
{
    calc()->setup()->SetCalcSamples(CalcSamples);
}
//Returns the number of measure samples used for calculation
UnsignedS BluetoothCalc::DemodGetCalcSamples()
{
    return calc()->setup()->CalcSamples();
}

// Sets the number of offset samples for the burst start
void BluetoothCalc::DemodSetBurstStartOffset(const IntS BurstStartOffset)
{
    calc()->setup()->DemodSetBurstStartOffset(BurstStartOffset);
}
// Returns the number of offset samples for the burst start
IntS BluetoothCalc::DemodGetBurstStartOffset() const
{
    return calc()->setup()->DemodGetBurstStartOffset();
}

// Sets the number of bursts to analyze
void BluetoothCalc::DemodSetNumBurstsToBeAnalyzed(const IntS numBursts)
{
    calc()->setup()->DemodSetNumBurstsToBeAnalyzed(numBursts);
}
// Returns the number of bursts to analyze
IntS BluetoothCalc::DemodGetNumBurstsToBeAnalyzed() const
{
    return calc()->setup()->DemodGetNumBurstsToBeAnalyzed();
}

// Enable/disable packet PDU length mask
void BluetoothCalc::DemodEnablePacketLengthPduMask(const BoolS enable)
{
    calc()->setup()->DemodEnablePacketLengthPduMask(enable);
}
// Retunrs the packet PDU length mask setting
BoolS BluetoothCalc::DemodIsEnabledPacketLengthPduMask() const
{
    return calc()->setup()->DemodIsEnabledPacketLengthPduMask();
}

//**********************************************************
// Demodulation Results Settings
//**********************************************************
void BluetoothCalc::DemodEnableMeasuredTimeDomainResult(const BoolS enable)
{
    calc()->setup()->DemodEnableMeasuredTimeDomainResult(enable);
}

//Definition of BLE test results::

//     // Modulation Characteristics include the following parameters::
//     // FloatM1D dFxAverage;                    /// <Array of either dF1Average or dF2Average values, depending on packet type. For Packet type 1 this will contain dF1Avg values and for packet type 2 will contain dF2Avg values. dF1/2Avg is defined as the average frequency value of all deltaF1max or deltaF2max frequencies. 
//     // UnsignedM1D FxCcfNumValuesPerBurst;     /// <Number of F1/2ccf values calculated per burst. The array is indexed by burst.
//     // FloatM2D FxCcf;                         /// <f1ccf or f2ccf values, depending on packet type. Array is indexed: [burst index][ccfIndex].  Ccf is the sequence center frequency and is either calculated as the average frequency of all samples over each 10101010 sequence (Packet 2) or 00001111 sequence (packet type 1)
//     // UnsignedM1D dFxMaxNumValuesPerBurst;    /// <Number of dF1Max or dF2Max values calculated per burst. Array is indexed by burst
//     // FloatM2D dFxMaxValues;                  /// <dF1Max or dF2Max values depending on packet type. Array is indexed: [burst index][dFxMaxIndex]. dF1Max/dF2Max is defined as the absolute value of the frequency offset from f1ccf or f2ccf. dF1Max is calculated as the average frequency of the samples within each bit period, where dF2Max is calculated as the max deviation from f2ccf for ecah individual data bit.


//     // Drift include the following parameters::
//     // UnsignedM1D FnNumValuesPerBurst;            /// <Number of Fn values beasured per detected burst
//     // FloatM2D Fn;                                /// <Array of Fn values per burst. Array is indexed: [burst index][FnIndex]. Fn is defined as the integral sum of the FM demodulated signal in 10-bit intervals over the payload portion of the burst, not including the CRC fields of the packet. 
//     // UnsignedM1D DriftPer50usNumValuesPerBurst;  /// <Number of frequency drift/50us values calculated per burst      
//     // FloatM2D DriftPer50us;                      /// <Array of drift values per 50us calculated per burst. Array is indexed: [burst index][driftIndex]
//     // FloatM1D MaxDriftPer50us;                   /// <Maximum drift/50us for each burst
//     // FloatM1D MaxDriftFromPreamble;              /// <Maxumum drift from the preamble center frequency for each burst



////////////////////////////////////////////
///////////// --- GET API's --- ////////////
////////////////////////////////////////////

//**********************************************************
// -- GET -- Demodulation Specific Configuration
//**********************************************************

FloatS BluetoothCalc::SignalGetSampleRate() const
{ 
    return(calc()->setup()->SignalGetSampleRate());
}
BLUETOOTH_TYPE BluetoothCalc::SignalGetType() const
{ 
    return(calc()->setup()->SignalGetSymbolRateEnum());
}
FloatS BluetoothCalc::SignalGetSymbolRate() const
{ 
    return(calc()->setup()->SignalGetSymbolRateValue());
}


//**********************************************************
// -- GET -- Demodulation Specific Configuration
//**********************************************************

IntS BluetoothCalc::DemodGetDebug() const
{
    return(calc()->setup()->DemodGetDebug());
}

BoolS BluetoothCalc::DemodIsEnabledDemodulation() const
{
    return(calc()->setup()->IsCalcEnabled());
}


//**********************************************************
// -- GET -- Demodulation Results Settings
//**********************************************************

BoolS BluetoothCalc::DemodIsEnabledMeasuredTimeDomainResult() const
{
    return(calc()->setup()->DemodIsEnabledMeasuredTimeDomainResult());
}

void BluetoothCalc::Print()
{
     std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, const BluetoothCalc& Bluetooth)
{
    os<<" ##############  Bluetooth CALC DEBUG  ############## "                 <<std::endl; 
    os << " Calc name:: "           << Bluetooth.calc()->setup()->CalcName()   <<std::endl;
    os << "Analysis Samples   :  "  << Bluetooth.calc()->setup()->DemodGetExpectedNumComplexSamples()<< std::endl;
    os << "Analysis Offset    :  "  << Bluetooth.calc()->setup()->CalcOffsetSamples()<<std::endl; 
    
    os<<" -- Signal Description -- "                                                                    <<std::endl; 
    os << "Sample rate    :  "              << Bluetooth.calc()->setup()->SignalGetSampleRate()         <<std::endl;  
    os << "Symbol rate    :  "              << Bluetooth.calc()->setup()->SignalGetSymbolRateValue()    <<std::endl;  
    os << "Burst start offset = "           << Bluetooth.DemodGetBurstStartOffset()                     <<std::endl;
    os << "Num Bursts to be analyzed = ";   Bluetooth.DemodGetNumBurstsToBeAnalyzed()<0              ? os << "All to be detected" << std::endl : os << Bluetooth.DemodGetNumBurstsToBeAnalyzed() << std::endl;
    os << "Packet length PDU mask  = ";     !(Bluetooth.DemodIsEnabledPacketLengthPduMask())         ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl; //negating bc internal demod variable is a disable true/false

    os<<" -- Demodulation Specific Configuration -- "  <<std::endl;
    os<<"Demod status: ";                           Bluetooth.DemodIsEnabledDemodulation()           ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    
    os<<" -- Demodulation Results Settings -- " <<std::endl;  
    os<<"Measured Time domain = ";                  Bluetooth.DemodIsEnabledMeasuredTimeDomainResult()    ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;

    os<<" ############  END Bluetooth CALC DEBUG  ############ " <<std::endl;
    return os;
} // operator<<


    } // APPS
} // UTL