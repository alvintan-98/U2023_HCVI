#pragma once

#include<UnisonDiag.h>

#include"RFCommonFunctions.h"

namespace RFFunctions
{


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
void RFDIAGDigitizerSetProperties(
   PinML Pins,
   FloatS ConverterRate,
   UnsignedS DecimationRatio,
   UnsignedS Samples,
   FloatS FilterFrequency,
   RFPrecisionS Precision,
   UnsignedS Loops,
   UnsignedS Averages,
   RFAverageModeS AverageMode,
   BoolS LowSampling,
   FloatS Carrier,

   RFFrequencyTypeS FrequencyType,
   FloatS Frequency,
   BoolS SyncDDC,
   BoolS UTPSync,
   DSPConverterSelectionS ConverterSelection,

   // RFDIAG.SetMeasureUser
   //PinML Pins;
   RFRcvPathS Path,
   RFMeasureModeS Mode,
   FloatM1D Level,
   FloatM1D RFFrequency,
   FloatM1D LOOffset,
   RFFilterTypeS FilterType,
   FloatM1D IFFilterFrequency,
   FloatM1D DiplexerFrequency,
   RFIFPathS if_path, // default = RF_IF_PATH_AUTO,
   UnsignedS Harmonic // default = 1
   );

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) RFInitialize
// 2) LoadboardOpen
// 3) MeasureConnect
void MeasureScalarDefineSetup( PinML srcPins); 

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) RFInitialize
// 2) LoadboardOpen
// 3) MeasureConnect
// 4) SourceDefineSetup or MeasureScalarDefineSetup
// 5) MeasureInitSettings
void RFDIAGDigitizerSetup(BoolS doSetDig, BoolS doSetMeasUser);

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) RFInitialize
// 2) LoadboardOpen
// 3) MeasureConnect
// 4) SourceDefineSetup or MeasureScalarDefineSetup
// 5) MeasureInitDigSettings
// 6) RFDIAGDigitizerSetup
FloatM1D RFDIAGDigitizerReadPower(BoolS isIncident, FloatS meterDelay);



} // namespace RFFunctions
