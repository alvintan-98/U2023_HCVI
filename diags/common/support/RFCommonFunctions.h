#pragma once

//---------
// INCLUDES
//---------

#include<UnisonDiag.h>                                      // for Diags




#include "Source/IDrivers/AwgHsb/AwgHsb.h"  // for Inventory

#include "include/UnisonDlog.h"                 // for DCV Datalogger

//----------
// NAMESPACE
//----------

namespace RFFunctions
{
    //----------------
    // COMMON TYPEDEFS
    //----------------

    typedef EnumS<RF_SYSTEM> RFSystemS;

    enum RF_FUNCTIONS_METER
    {
        RF_LB_MTR,
        RF_DIG,
        RF_DET,
        RF_DIG_PORT_PAIR
    };
    typedef EnumS<RF_FUNCTIONS_METER> RFFunctionsMeterS;

    enum RF_FUNCTIONS_DSA
    {
        RF_MUXMOD_DSA_IN,
        RF_MUXMOD_DSA_OUT,
        RF_PORTMOD_DSA_IN,
        RF_PORTMOD_DSA_OUT,
        RF_PORTEXP_DSA
    };
    typedef EnumS<RF_FUNCTIONS_DSA> RFFunctionsDsaS; 

    //---------------------
    // FORWARD DECLARARIONS
    // --------------------

    class RFDIAGDigitizer;
    class CSVFile;
    
    //-----------------
    // COMMON VARIABLES 
    //-----------------

    extern UTL_CAL_OBJECT*  pCalObject;     // defined in RFInitializeFunctions.cpp
    extern DCV::UnisonDlog* pDatalogger;    // defined in RFInitializeFunctions.cpp
    extern BoolS Trace;                     // defined in RFCommonFunctions.cpp
    extern BoolS ExpandedDatalog;           // defined in RFCommonFunctions.cpp
    extern BoolS UseAppsDlog;               // defined in RFCommonFunctions.cpp
    extern BoolS InCalMode;                 // defined in RFInitializeFunctions.cpp
    extern RFDIAGDigitizer* pRFDiagDig;     // defined in RFCommonFunctions.cpp
    extern CSVFile* pcsvFile;               // defined in RFCommonFunctions.cpp

    //-----------------
    // COMMON FUNCTIONS
    //-----------------
    
    int getChanFromPinM( const PinM  &pinm );
    
    FloatS2D GetOutlierPoints(FloatS2D calData, int degree, float deviationValue, bool plotEnable, StringS graphTitle);
    
    //--------------------------------------------------------------------------------------------------------
    void plotFloatS2DArray(
                                       const UTL::FloatS2D& inArray,          // the S2D inArray
                                       const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
                                       const UTL::IntS length,                // dim2, Rows, length of inArray
                                       const UTL::FloatS emptyVal,            // initial value to be used to identify empty rows
                                       const UTL::StringS plotFileName,       // plotFileName,
                                       const UTL::StringS plotTitle,          // plotTitle,
                                       const UTL::StringS plotXLabel,         // XLabel,
                                       const UTL::StringS plotYLabel,         // YLabel,
                                       const UTL::StringS plotDescription,    // Series 0 description
                                       const UTL::StringS plotSeriesPrefix,   // SeriesPrefix,
                                       const UTL::BoolS plotShowGrid,         // Show Grid
                                       const UTL::IntS plotLinesPointsStyle,  // LinesPointsStyle
                                       const UTL::StringS1D& plotSeriesSuffixArray,
                                       const UTL::BoolS enablePlot
                                    );
                                   
   //--------
   // CLASSES
   //--------

   class CSVFile
   {
   public:
   
       // Properties
       std::ofstream ofs;
       bool IsOpen;
       StringS1D ColumnHeadingsS1D;
       FloatS1D RowDataS1D;
       int CurrentColumnIndex;
       int NumColumns;
       bool HeadingsHaveBeenWritten;
       
       // Methods
       CSVFile( int  numColumns);  // calls Clear
       ~CSVFile();  
       void Clear();  // sets ColumnHeadings blank  for 10 columns and -999.9 for Row data for 10 columns
       bool Open( StringS fullPathFileName ); // opens file for appending
       void SetHeading( UnsignedS columnIndex, StringS columnStr); // sets the columnIndex starting at zero 
       void WriteHeadings(); // writes ColumnHeadingsS1D to file in CSV format
       void SetRowData( UnsignedS columnIndex, FloatS columnData); // sets the columnIndex starting at zero
       void SetNextHeadingData( StringS columnStr, FloatS columnData); // increments the columnIndex from the current columnIndex
       void WriteRowData();  // writes RowDataS1D to file in CSV format     
       void ClearRowData();  // clear RowDataS1D called inside WriteRowData     
       void Close( ); // closes fullPathFileName
   };


   //--------------------------------------------------------------------------------------------------------
   // Class encapsulating RFDIAG Digitizer measurements
   // Properties are arguments to RFDIAG.SetMeasureUser and RFDIAG.SetDigitizer
   // Methods use RF and RFDIAG methods that use or depend upon these properties
   class RFDIAGDigitizer
   {
   private:
       //static RFDIAGDigitizer *pInstance;
       bool IsDDC;  // set in SetDefault and SetDigitizer

   public:

       //------------------------------------
       // Constructor & Destructor & Instance
       //------------------------------------
       RFDIAGDigitizer(); // construct with default settings
       ~RFDIAGDigitizer();
       //static RFDIAGDigitizer* Instance();

       //-----------
       // Properties
       //-----------
       
       //--------------------
       // RFDIAG.SetDigitizer
       //--------------------
       PinML Pins;                      // Slot228_RF_1 etc.
       FloatS ConverterRate;            // ADC sample rate in Hz      
       UnsignedS DecimationRatio;       // 1,2,4,8...65536
       UnsignedS Samples;               // number of samples to be aquired by digitizer
       FloatS FilterFrequency;          // Cutoff frequency of a low pass filter or the center frequency of a band pass filter.  
       DSPFilterTypeS DSPFilterType;    // Type of filter being selected for the digitizer.  DSP_FILTER_BANDPASS, DSP_FILTER_ByPASS, DSP_FILTER_LOW_PASS
       RFPrecisionS Precision;          // RF_LOW_PRECISION, RF_HIGH_PRECISION
       UnsignedS Loops;                 // Number of loops to be performed. Loops require the use of SyncRef triggers
       UnsignedS Averages;              // Optional number of averages, default is 1
       RFAverageModeS AverageMode;      // RF_AVERAGE_UTP - Average over number of UTPs, RF_AVERAGE_POWER - Average over number of samples 
       BoolS LowSampling;               // Selects low sample clock mode
       DSPConverterSelectionS ConverterSelection;   // DSP_CONVERTER_AUTO, DSP_CONVERTER_LOW_SPEED, DSP_CONVERTER_HIGH_SPEED

       // Carrier is Used to select between DDC and non-DDC measurements. 
       FloatS Carrier;                  // Expected signal carrier frequency or UTL_VOID.  If set to UTL_VOID, a non-DDC measurement will be made.  If set to a valsue, a DDC measurement will be made.

       // These are DDC related, ignored for non-DDC measurements.
       RFFrequencyTypeS FrequencyType;  // RF_IF_FREQUENCY, RF_LO_FREQUENCY
       FloatS Frequency;                // LO or IF frequency setting
       BoolS SyncDDC;                   // Synchronize DDC for dual channel. Optional parameter and default is false. If true, it makes both channels internal DDC phase accumulators start together from the same initial conditions. This allows DDC based measurements to be compared mag and phase as is done for 2 port vector measurements.

       // This is used for non-DDC measurements, ignored for DDC.
       BoolS UTPSync;                   // Sync to UTP. Optional parameter and default is false. If true, it sets a counter within the Dig-HSB instrument equal to a capture length (N) and it wraps around modulo N. When a trigger event is sent to the digitizer it will start capturing when the counter wraps around. This ensures that you can compare two captures very separated in time with the exact same phase relationship to the sample clock. You could even read from memory between events as long as the sample clock is not changed. 

       //----------------------
       // RFDIAG.SetMeasureUser
       // ---------------------
       //PinML Pins;                    // redundant - same as SetDigitizer
       RFRcvPathS Path;                 // RF_RCV_PATH_1 to 20
       RFMeasureModeS Mode;             // RF_SCALAR, RF_INCIDENT, RF_REFLECTED, or RF_LOOPBACK,
       FloatM1D Level;                  // Max expected input level in dBm 
       FloatM1D RFFrequency;            // RF Frequencies in Hz 
       FloatM1D LOOffset;               // LO frequency offset in Hz
       RFFilterTypeS FilterType;        // RF_FILTER_BAND_PASS, RF_FILTER_LOW_PASS or RF_FILTER_HIGH_PASS
       FloatM1D IFFilterFrequency;      // IF Filter frequency in Hz 
       FloatM1D DiplexerFrequency;      // Diplexer frequency in Hz 
       RFIFPathS if_path;               // RF_IF_PATH_AUTO, RF_IF_PATH_THRU or RF_IF_PATH_GAIN, default=RF_IF_PATH_AUTO
       UnsignedS Harmonic;              // Harmonic number, default=1

       //--------
       // Methods
       //--------
       void SetProperties(
          PinML Pins,                       // Slot228_RF_1 etc.
          
          //---------------
          //RF.SetDigitizer
          //---------------
          FloatS ConverterRate,             // ADC sample rate in Hz 
          UnsignedS DecimationRatio,        // 1,2,4,8...65536       
          UnsignedS Samples,                // number of samples to be aquired by digitizer
          FloatS FilterFrequency,           // Cutoff frequency of a low pass filter or the center frequency of a band pass filter.  
          DSPFilterTypeS DSPFilterType,     // Type of filter being selected for the digitizer.  DSP_FILTER_BANDPASS, DSP_FILTER_ByPASS, DSP_FILTER_LOW_PASS
          RFPrecisionS Precision,           // RF_LOW_PRECISION, RF_HIGH_PRECISION
          UnsignedS Loops,                  // Number of loops to be performed. Loops require the use of SyncRef triggers
          UnsignedS Averages,               // Optional number of averages, default is 1
          RFAverageModeS AverageMode,       // RF_AVERAGE_UTP - Average over number of UTPs, RF_AVERAGE_POWER - Average over number of samples 
          BoolS LowSampling,                // Selects low sample clock mode

          // Carrier is Used to select between DDC and non-DDC measurements. 
          FloatS Carrier,                   // Expected signal carrier frequency or UTL_VOID. If set to UTL_VOID, a non-DDC measurement will be made.  If set to a valsue, a DDC measurement will be made.               

          // These are DDC related, Ignored for non-DDC measurements.          
          RFFrequencyTypeS FrequencyType,   // RF_IF_FREQUENCY, RF_LO_FREQUENCY
          FloatS Frequency,                 // LO or IF frequency setting
          BoolS SyncDDC,                    // Synchronize DDC for dual channel. Optional parameter and default is false. If true, it makes both channels internal DDC phase accumulators start together from the same initial conditions. This allows DDC based measurements to be compared mag and phase as is done for 2 port vector measurements.
          BoolS UTPSync,

          // This is used for non-DDC measurements, ignored for DDC.
          DSPConverterSelectionS ConverterSelection,

          //----------------------
          // RFDIAG.SetMeasureUser
          // ---------------------
          //PinML Pins;                     // redundant - same as SetDigitizer
          RFRcvPathS Path,                  // RF_RCV_PATH_1 to 20
          RFMeasureModeS Mode,              // RF_SCALAR, RF_INCIDENT, RF_REFLECTED, or RF_LOOPBACK,
          FloatM1D Level,                   // Max expected input level in dBm
          FloatM1D RFFrequency,             // RF Frequencies in Hz
          FloatM1D LOOffset,                // LO frequency offset in Hz
          RFFilterTypeS FilterType,         // RF_FILTER_BAND_PASS, RF_FILTER_LOW_PASS or RF_FILTER_HIGH_PASS
          FloatM1D IFFilterFrequency,       // IF Filter frequency in Hz
          FloatM1D DiplexerFrequency,       // Diplexer frequency in Hz
          RFIFPathS if_path,                // RF_IF_PATH_AUTO, RF_IF_PATH_THRU or RF_IF_PATH_GAIN, default=RF_IF_PATH_AUTO
          UnsignedS Harmonic                // Harmonic number, default=1
          );    
       void DumpProperties( bool dump); 
       
       void SetDefaults();
       void SetDigitizer();
       void SetMeasureUser();
       void SetDigMeasUser();
       void SetIFDSA( FloatS IFDSAAtten);
       void Prepare();
       FloatM1D ReadPower( FloatS meterDelay, RFDataModeS rawTimeDomain = RF_DATA_RAW, int ddcBin = 0);   // Reads Power by calculating it from the time domain
       FloatM1D RFReadPower( FloatS meterDelay); // Reads Power using the RF driver to calculate it
       FloatM1D RFReadEnvelopePower( FloatS meterDelay); // Reads Envelope Power using the RF driver to calculate it
       
       bool ReadOverRangeTimeDomainFreqDomain( bool enableTD, bool enableFD, bool plot, StringS optMessage="");
       
       IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);

        //Debug retrieval
        FloatM2D digGetTdAryPrior_pwrAvgs();
        FloatM2D digGetTdAryLast_pwrAvgs();
        
        FloatM2D tdAryPrior_pwrAvgsLoc;
        FloatM2D tdAryLast_pwrAvgsLoc;
        
   }; // class RFDIAGDigitizer


} // namespace RFFunctions
