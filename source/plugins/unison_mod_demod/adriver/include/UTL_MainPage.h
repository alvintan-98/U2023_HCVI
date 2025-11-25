#pragma once

/*! \mainpage RF Modulation/Demodulation Library 
 * 
 *
 *
 * \section intro_sec Introduction
 *
 *
 *
 * UTL_ModDemod is a collection of objects developed for measuring and analyzing complex modulated signals. API's for modulation analysis, error vector magnitude computation, spectral analysis and waveform manipulation
 * may be found within this library. This version of the library is implemented as a Plugin and thus is available from within the
 Unison release. The Plugin is loaded automatically upon the start of the Unison runtime process and its include files are
 automatically available via the Unison MethodCompiler. The UTL_ModDemod Plugin is implemented completely within the UTL::APPS namespace so the symbols do not conflict with existing application library versions of ModDemod.
 *
 * As a Unison Plugin, any Unison long term release stream can have multiple revisions of the Plugin. To lock the application into a specific version of the Plugin it is advised to use the Test Program Release Association (TPRA) feature as the Plugin revision will be captured into the release association file (.tpra).
 * 
 * To simplify the process of identifying relevant and useful API's, the library is partitioned into numerous sub-classes by wireless standard and measurement function. These sections are defined as follows:
 *- Top Level VSigAnalyzer
 *    -# 802.11a/b/g/n/p/j/ac/ax 	&nbsp;&nbsp;&nbsp;                     			UTL::APPS::ModDemodDot11
 *    -# Bluetooth 			&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;	UTL::APPS::ModDemodBluetooth
 *    -# EDGE/GSM 			&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; 	UTL::APPS::ModDemodEdge
 *    -# LTE 			        &nbsp; &nbsp; &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;  UTL::APPS::ModDemodLte
 *    -# NR5G  				&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;  UTL::APPS::ModDemod5GNR
 *    -# WCDMA  			&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;  	UTL::APPS::ModDemodWcdma
 *    -# Zigbee 			&nbsp;  &nbsp; &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;  	UTL::APPS::ModDemodZigbee
 *    -# Spectrum Analysis &nbsp;&nbsp;&nbsp;		UTL::APPS::ModDemodSpectrum
 *    -# Math Utility Functions &nbsp;&nbsp;&nbsp;                UTL::APPS::ModDemodMath
 *    -# VSA Library Generic Control API's &nbsp;&nbsp;&nbsp; UTL::APPS::ModDemodLib
 *    -# RF Instrument and Hardware Control API's &nbsp;&nbsp;&nbsp; UTL::APPS::ModDemodHw
 *    -# Modulation Waveform Files &nbsp;&nbsp;&nbsp;	UTL::APPS::RfWaveform
 * \n\n
 * 
 * 
 * Additionally, numerous objects are provided which can assist in making modulated, CW and other measurements. 
 *    -# Power Spectrum Object 			&nbsp;		UTL::APPS::RfPowerSpectrum
 *    -# Envelope Object    			&nbsp; 		UTL::APPS::RfEnvelope
 *    -# Signal Channelizer/Resampler Object 	&nbsp;          UTL::APPS::Channelizer
 *   
 * 
 *
 * \section install_sec Getting Started
 *\ref PreparationPage \n
 *\ref UsingPage \n
 * \ref WaveformPage \n
 * 


 * 
 */
 
 /*! \page PreparationPage
  \tableofcontents
  
  \section Using UTL_ModDemod Plugin
  The ModDemod library is a collection of various services. To use it, simply include UTL_ModDemod.h in your application code:
  \code
    #include <UTL_ModDemod.h>
  \endcode
  This include file will bring in all the other services and make them available. This include file also sets up the namespace so the end user does not have to explicitely state it. This was done for compatibility with existing code that uses the ModDemod application library. As a result, use of the application library and the Unison ModDemod Plugin is mutually exclusive on a per ApplicationLibrary basis. Though not advised, you can have some of the test program use the application library version and some of the test program use the Plugin version as you transition the test program as long as each ApplicationLibrary uses a single version. Crossing over versions within an ApplicationLibrary will typically result in compile errors but could result in runtime errors only. Caution should be taken as the Plugin will continue to change over time.

  It is advised to move all ApplicationLibrary usage at once as many applications have code shared between ApplicationLibraries as a dependent library of the ApplicationLibrary and any libraries shared between application sections must use the same ModDemod solution, application library or Plugin.

  
  \section sec2 Converting from application library to Plugin
  Depending on usage, converting from the application library version of ModDemod to the UTL_ModDemod Plugin can be very simple unless the usage of the application library version of ModDemod was spread out within the application libraries. Typically the usage is determined by:

    Application library version of ModDemod: include ModDemod.h\n
                 Plugin version of ModDemod: include UTL_ModDemod.h

  But in some usages, lower level (focused) include files of the ModDemod have been directly included. When converting from the application library version of ModDemod to the UTL_ModDemod Plugin if lower level ModDemod include files were included in an ApplicationLibrary, those include files will need to be updated. The names are the same except that the Plugin include files all start with "UTL_". The following is the current list of lower level include files for both the Plugin version and the application library version:

  UTL_ModDemod Plugin               | ModDemod application library
  :-------------------------------- | :----------------------------
  UTL_IQModulatorCal.h              | IQModulatorCal.h
  UTL_IQModulatorCalData.h          | IQModulatorCalData.h
  UTL_IQModulatorCalDataV2.h        | IQModulatorCalDataV2.h
  UTL_IQModulatorCalV2.h            | IQModulatorCalV2.h
  UTL_InterpS1D.h                   | InterpS1D.h
  UTL_ModDemod5GNR.h                | ModDemod5GNR.h
  UTL_ModDemodAveragingFilters.h    | ModDemodAveragingFilters.h
  UTL_ModDemodBQpsk.h               | ModDemodBQpsk.h
  UTL_ModDemodBluetooth.h           | ModDemodBluetooth.h
  UTL_ModDemodCdma2k.h              | ModDemodCdma2k.h
  UTL_ModDemodChannelizer.h         | ModDemodChannelizer.h
  UTL_ModDemodDot11.h               | ModDemodDot11.h
  UTL_ModDemodDot11AC.h             | ModDemodDot11AC.h
  UTL_ModDemodDot11AG.h             | ModDemodDot11AG.h
  UTL_ModDemodDot11AX.h             | ModDemodDot11AX.h
  UTL_ModDemodDot11B.h              | ModDemodDot11B.h
  UTL_ModDemodDot11N.h              | ModDemodDot11N.h
  UTL_ModDemodDot11Ofdm.h           | ModDemodDot11Ofdm.h
  UTL_ModDemodDot11axEnums.h        | ModDemodDot11axEnums.h
  UTL_ModDemodEdge.h                | ModDemodEdge.h
  UTL_ModDemodEnvelope.h            | ModDemodEnvelope.h
  UTL_ModDemodFilters.h             | ModDemodFilters.h
  UTL_ModDemodGDemod.h              | ModDemodGDemod.h
  UTL_ModDemodGsm.h                 | ModDemodGsm.h
  UTL_ModDemodHardware.h            | ModDemodHardware.h
  UTL_ModDemodIQCal.h               | ModDemodIQCal.h
  UTL_ModDemodIQCorrection.h        | ModDemodIQCorrection.h
  UTL_ModDemodIQCorrectionManager.h | ModDemodIQCorrectionManager.h
  UTL_ModDemodLib.h                 | ModDemodLib.h
  UTL_ModDemodLte.h                 | ModDemodLte.h
  UTL_ModDemodLtem.h                | ModDemodLtem.h
  UTL_ModDemodMath.h                | ModDemodMath.h
  UTL_ModDemodNsd.h                 | ModDemodNsd.h
  UTL_ModDemodPlotSocket.h          | ModDemodPlotSocket.h
  UTL_ModDemodPlotter.h             | ModDemodPlotter.h
  UTL_ModDemodPowerSpectrum.h       | ModDemodPowerSpectrum.h
  UTL_ModDemodPre5G.h               | ModDemodPre5G.h
  UTL_ModDemodRecorder.h            | ModDemodRecorder.h
  UTL_ModDemodSpectrum.h            | ModDemodSpectrum.h
  UTL_ModDemodTrigger.h             | ModDemodTrigger.h
  UTL_ModDemodWaveform.h            | ModDemodWaveform.h
  UTL_ModDemodWcdma.h               | ModDemodWcdma.h
  UTL_ModDemodZigbee.h              | ModDemodZigbee.h

  It is advised to move the complete application from the application library version of ModDemod to the Plugin version at the same time. If you do this, please remove references to the application library version of ModDemod so you are not wasting resources including something that you are not using. 

@par If completely removing the application library version of ModDemod from a test program, please follow these steps:

  First, remove the application library version of ModDemod from the test program search paths which stop the application library from being loaded into memory upon load of the test program:
  \code
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "$CUSTOMER_DIR/unison/ltx/code_templates";
          "$CUSTOMER_DIR/unison/site/methods";
          "$CUSTOMER_DIR/unison/site/libraries";
          "$CUSTOMER_DIR/unison/site/code_templates";
          "./";
          "../Libraries";
          remove:               "../Libraries/ModDemodLib";
        }
  \endcode

  Remove references to the application library version of ModDemod from the ApplicationLibrary blocks:
  \code
        __ApplicationLibrary APPS_LTE {
           __LibraryPath = "../Libraries";
           __BuildPath = "../Libraries";
           __LibraryType = __Debug;
           __Source = "../Libraries/my_source.cpp";
           remove:              "__IncludePath = "../Libraries/ModDemodLib/API";
           remove:              "__DependsOnLibrary = "libModDemodLib.un.so";
        }
  \endcode

  Remove any hard coded include paths within your application code. You do not want relative or absolute paths into the application library version of the ModDemod library (i.e. using the ModDemodLib/API path). Best practice is to use the __IncludePath clause of the __ApplicationLibrary to point to the include file path and include only the include file:
  \code
        #include <UTL_ModDemod.h>
  \endcode

  Once you have successfully integrated to the Unison ModDemod Plugin, it is recommended that you remove the copy of the library that you have installed into your library.
*/


/*! \page UsingPage Using the Library
  \tableofcontents
  
  \section section1 Structure
  
  At the top level of the "ModDemod" library is the VSigAnalyzer class. VSigAnalyzer serves as a container for the various classes which make up the library. A single
  instantiation of this class called "VSA" has been provided to serve as the main entry point. Therefore, all functions within the library may be accesed
  by first typing "VSA." 
  
  Classes are grouped by wireless standard and/or function within VSA. For example, all LTE relevant measurements or utility functions may be accessed through the instantiation of ModDemodLte
  called LTE. Similarly, 802.11 measurements and functions may be discovered in DOT11 (UTL::APPS::ModDemodDot11) and math support functions are available in Math (UTL::APPS::ModDemodMath). 
   
  With the guided programming feature of the TestTool it is easy to drill down and find the desired function. For example, finding a math function to calculate a waveform
  envelope is as simple as typing "VSA"... 
  
  \image html GuidedLevel1.png
  
  Selecting "Math" and then navigating the pop-up to find the desired function. 
  
  \image html GuidedLevel2.png
  
  \section section2 What to #include
  
  All required header files are included within one file called UTL_ModDemod.h. Therefore, source code
  using the library should include only UTL_ModDemod.h. 
  
  
  \section section3 Example Use
  
  The following code is an example of calling the 802.11b demodulator to measure EVM. 
  
 \code
 #include "Unison.h"
 #include "UTL_ModDemod.h"  //Top level of the ModDemodLib. All functions are accessible through here
 
 void ExampleCall()
 {
    //Specify the path to DSP_LIBS. Only required if library is installed at an alternate location.
    //It's best to put this on_load.
    
    UnsignedS N = 8192;
    FloatS    SampleRate = 88MHz;
    FloatM1D  timeDomain(N);
    FloatS1D  filter(257);
    
    //Nyquist Filter
    filter = 0.0;
    filter[129] = 1.0;
    
    //Get timeDomain from your favorite RF instrument
    timeDomain = RfCapture(.....);

    BqpskEvmData results;

    //Call the 802.11b EVM Calculation with debug plotting enabled.
    VSA.DOT11.B.Evm(timeDomain, filter, DOT11B_2MBPS, SampleRate, BQPSK_DATA_REAL, BQPSK_FREQ_CORR_ON, results, true, "Dot11EVM Test");

    results.evm.Print();

 }
 
 
 
 \endcode
  
  
  
*/


/*! \page WaveformPage RF Waveform Files
  \tableofcontents
  
  \section section4 Overview
  
  There are many routines provided within this library for reading and writing waveform files. The most basic of these are available in the ModDemodMath class (VSA.MATH...) and include the GetFloatArray and WriteFloatArray routines. These functions allow for reading and 
  writing floating point arrays to file in various formats. The default formatting is Big Endian single precision for compatibility with legacy files used in earlier operating systems. However, the formatting may be specified as Little Endian single precision, Big Endian double precision, 
  Little Endian double precision, ASCII (one number per line) or ASCII-CSV (comma separated values) if required. 
 
  A more advanced waveform format is also supported by this library. Files utilizing this format, often identified by the .urf extension, may encapsulte both waveform arrays and waveform specific parameters such as sampling rate, peak to average power ratio, measure filter taps, etc. 
  Included within the "ModDemod" library are a number of classes to manage the reading and caching of parameters from these files for later retrieval. The RfWaveform class is a simplified user interface to the file reader and parameter cache. Additionally, library API's provided
  for demodulation and RF test may also utilize the cached information in various ways to facilitate a measurement. 
  
  RfWaveform may be accessed through the instantiation called WAVE within the VSA class (VSA.WAVE). 
  
  
  \section section5 Waveform Specifics
  
  Waveform files used by the "ModDemod" library are most often identified by the .urf file extension, however, it is not a strict requirement that waveform files include this extension. These
  waveform files are not simply saved arrays of binary data. Instead, the "urf" file is a flexible format capable of encapsulating baseband source waveforms, reference waveforms, filter taps, 
  sampling parameters (sample rate, bandwidth, etc) among other measurement specific parameters into one simple file. 
  
  The flexibility of the file format lies in the ability of the end library to register its own parameters with the waveform parsing engine. The parsing engine scans the file at load time 
  and caches any parameter which has been previously registered. Unrecognized parameters are simply ignored. This allows measurement functions, demodulators and other functions to develop and grow without having
  to modify the core waveform format. At a most basic level, without registering any additional parameters, the parser provides some basic functionality by scanning for the following basic parameters:
  
  
  "BBSourceWaveInPhase"  /   RF_FLOAT_ARRAY       \n
  "BBSourceWaveInPhaseFormat"  /  RF_UNSIGNED    \n 
  "BBSourceWaveQuadrature"  /  RF_FLOAT_ARRAY  \n
  "BBSourceWaveQuadratureFormat" / RF_UNSIGNED \n
  "BBSourceWaveComplex"  /  RF_FLOAT_ARRAY \n
  "BBSourceWaveComplexFormat" /  RF_UNSIGNED \n 
  "BBSourceNumSamples" /   RF_UNSIGNED  \n
  "BBSourceSampleRate" /  RF_FLOAT \n
  "BBSourcePeakToAverage" /  RF_FLOAT \n  
        
   "RefWaveReal"  /  RF_FLOAT_ARRAY \n
   "RefWaveComplex"  /  RF_FLOAT_ARRAY \n
   "RefWaveComplexFormat"/ RF_UNSIGNED \n
   "RefWaveRealFormat"  /  RF_UNSIGNED \n
   "RefWaveNumSamples"  /  RF_UNSIGNED \n
   "RefWaveSampleRate"  /  RF_FLOAT \n
   "RefWaveIFOffsetFreq"  /  RF_FLOAT \n
  
  When a library utilizing the waveform parser wishes to extract additional parameters, it may register its own parameter tag and datatype. These are typically registered within the constructor and documentation 
  about which parameters are registered may be found there. For example, the ModDemodDot11Ofdm class will use information about the 802.11 channel type if it is found in the waveform file. Therefore, it registers
  "Dot11ChannelType" / RF_UNSIGNED with the parser within the constructor. 
  
  
  \section section6 Loading Waveforms
  
  Waveform files are loaded into memory by executing the LoadWaveformFile function of the RfWaveform class. Upon executing this function all recognized
  parameters found in the file will be saved for future use. An identification tag is required to later address the extracted parameters. This tag is defined by the waveIdString parameter of the LoadWaveformFile API. 
  Any API's which need to extract parameters from the loaded waveform will accept this waveIdString as a parameter. For example, the following code loads a zigbee waveform from file and then retrieves the baseband I/Q
  waveforms in addition to other waveform parameters using the defined "zigbee" tag. 
  
   \code
   
    
    VSA.WAVE.LoadWaveformFile("zigbee",  SYS.GetProgramPath()+"WAVEFORMS/ZigBeeOqpsk.urf");
    
 
    FloatS WaveSampleRate   = VSA.WAVE.GetBasebandSampleRate("zigbee");
    FloatS WavePeriod       = VSA.WAVE.GetBasebandPeriod("zigbee");
    
     
    printf("@Wave Sample Rate = %f\n", WaveSampleRate.GetScalarValue());
    printf("@Wave Period      = %f\n", WavePeriod.GetScalarValue());

    FloatS1D itest, qtest;
    VSA.WAVE.GetBasebandArrays("zigbee", itest, qtest);
    
    VSA.WAVE.PrintWaveformParameters("zigbee"); 
    VSA.WAVE.PlotRfWaveform("zigbee");
   
   
   
   
   \endcode
    
 
 
  
*/

