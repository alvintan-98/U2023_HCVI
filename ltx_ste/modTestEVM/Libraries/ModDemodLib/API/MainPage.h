/*! \mainpage RF Modulation/Demodulation Library 
 * 
 *
 *
 * \section intro_sec Introduction
 *
 * ModDemod is a collection of classes developed for measuring and analyzing complex modulated signals. API's for modulation analysis, error vector magnitude computation, spectral analysis and waveform manipulation
 * may be found within this library. 
 * 
 * To simplify the process of identifying relevant and useful API's, the library is partitioned into numerous sub-classes by wireless standard and measurement function. These sections are defined as follows:
 * 
 *- Top Level VSigAnalyzer
 *	-# 802.11a/b/g/n/p/j/ac	ModDemodDot11
 * 	-# Zigbee ModDemodZigbee
 * 	-# WCDMA ModDemodWcdma
 * 	-# LTE ModDemodLte
 *	-# EDGE/GSM ModDemodEdge
 *	-# Bluetooth ModDemodBluetooth
 * 	-# Spectrum Analysis ModDemodSpectrum
 * 	-# Math Utility Functions ModDemodMath
 * 	-# VSA Library Generic Control API's ModDemodLib
 *	-# RF Instrument and Hardware Control API's ModDemodHw
 *	-# Modulation Waveform Files RfWaveform
 * \n\n
 * 
 * 
 * Additionally, numerous objects have been defined which can assist in making modulated and CW measurements. 
 * 	-# Power Spectrum Object RfPowerSpectrum
 *	-# Envelope Object	RfEnvelope
 * 
 *
 * \section install_sec Getting Started
 *\ref InstallPage \n
 *\ref UsingPage \n
 * \ref WaveformPage \n
 * 


 * 
 */
 
 /*! \page InstallPage Installing the Library
  \tableofcontents
  
  \section sec Unpacking the .tar.gz
  The library is provided as a tar.gz file which must first be uncompressed and unpacked before it can be installed in a test program. The tarfile name will
  begin with "ModDemodLib_" followed by the Unison release for which the library was built. This tar.gz file should be placed in the test program directory, 
  at the same level as the test program .una file, and extracted with the following command in the terminal:
  
  \code
	> tar xvfz  ModDemodLib_U3.0.tar.gz 
  \endcode
  
  This should create a directory called "ModDemodLib" at the same directory level as the test program .una file, this is the default and preferred location for the library. \n\n
  
  <em> NOTE: Although it is suggested to install the library at the same directory level as the test program .una, it is not a requirement. The "ModDemod" library may be installed at any location. However,
  when the library is installed at a location other than the default there is one additional step required in the test program. This step involves two lines of code which must be placed in the onLoad flow, 
  and is required to tell the library where it has been installed. See section \ref sec6 for more details. </em>
  
  \section sec2 Directory Structure
  Found within the "ModDemodLib" directory tree are numerous subdirectories containing API header files, shared library files, documentation and example code.
  
  - "ModDemodLib"
	- "API": All API header files
	- "DOC": Library documentation
	- "DSP_LIBS": Shared object files for DSP math used within the "ModDemodLib"
	- "EXAMPLES": Example test program which uses the library
	- "i686_linux_2.6....": Shared object files for the library
  
  
  \section sec3 Adding To The Test Program Search Path
  To use the library within a test program it must first be added to the program search path so that it will be automatically discovered upon program load. Adding the 
  library to the search path requires editing the Global Paths of the test program. Global paths may be accessed through the test tool by expanding the Application Libraries
  tree in the File panel located on the lefthand side of the test tool. 
  
  \image html GlobalPathsTree.png
  
  Double clicking on "Global Paths" will bring into focus the GlobalPaths editor pane on the lower section of the test tool. Click on the "Add path..." button, navigate to and select the "ModDemodLib" directory.
  
  \image html GlobalPaths.png
  
  Save the test program by selecting File->Save in the optool window. At this point the "ModDemodLib" should be discovered and available when test program is loaded. The Test program should be unloaded and reloaded before continuing.
  
  
  \section sec4 Adding the Library as a Dependency
  Before "ModDemodLib" can become part of a test, it must first be added as a dependency to the application library where the test is being developed. To add the dependency first double click the desired applications library
  from the tree on the left hand side of the test tool window. The applications library configuration panel will appear, and the ModDemod library may be added by following the steps below. 
  
  \image html DependenciesShrink.png
  
  \section sec5 Setting the Include Path
  After the library has been added as a dependency, the include path must also be specified. The include path tells the compiler where to find the API header files when building the application library. The steps are similar to adding the dependency. 
   
  \image html IncludePaths.png
  
 
  
  
  \section sec6 Alternate Install Locations
  The "ModDemodLib" depends on a number of core DSP algorithms provided through a collection of dynamically loaded shared libraries. These libraries are located within DSP_LIBS directory and are automatically loaded on the first run of the test program. 
  If the "ModDemodLib" has been installed at the same directory level as the test program .una file the libraries will be loaded from their default path, ./ModDemodLib/DSP_LIBS, and there is nothing more to do. However, if the library has been installed
  at an alternate location the path to the DSP_LIBS directory must be specified prior to the first run of the test program. This is easily done by putting the following code in an on_load flow or at the beginning of a test:
  
  \code
  #include "Unison.h"
  #include "ModDemod.h"
  
  void SetVsaDspPath()
  {
   VSA.Library.ClearLibPathsFirstRun();
   VSA.Library.AddLibPath(SYS.GetProgramPath() + "../DSP_LIBS");  //Replace "../" with the path to DSP_LIBS
  }
  \endcode
  
*/


/*! \page UsingPage Using the Library
  \tableofcontents
  
  \section section1 Structure
  
  At the top level of the "ModDemod" library is the VSigAnalyzer class. VSigAnalyzer serves as a container for the various classes which make up the library. A single
  instantiation of this class called "VSA" has been provided to serve as the main entry point. Therefore, all functions within the library may be accesed
  by first typing "VSA." 
  
  Classes are grouped by wireless standard and/or function within VSA. For example, all LTE relevant measurements or utility functions may be accessed through the instantiation of ModDemodLte
  called LTE. Similarly, 802.11 measurements and functions may be discovered in DOT11 (ModDemodDot11) and math support functions are available in Math (ModDemodMath). 
   
  With the guided programming feature of the TestTool it is easy to drill down and find the desired function. For example, finding a math function to calculate a waveform
  envelope is as simple as typing "VSA"... 
  
  \image html GuidedLevel1.png
  
  Selecting "Math" and then navigating the pop-up to find the desired function. 
  
  \image html GuidedLevel2.png
  
  \section section2 What to #include
  
  All required header files are included within one file called ModDemod.h. Therefore, source code using the library should include only ModDemod.h. 
  
  
  \section section3 Example Use
  
  The following code is an example of calling the 802.11b demodulator to measure EVM. 
  
 \code
 #include "Unison.h"
 #include "ModDemod.h"  //Top level of the ModDemodLib. All functions are accessible through here
 
 void ExampleCall()
 {
	//Specify the path to DSP_LIBS. Only required if library is installed at an alternate location.
	//It's best to put this on_load.
	VSA.Library.ClearLibPathsFirstRun();
	VSA.Library.AddLibPath(SYS.GetProgramPath() + "../DSP_LIBS");
	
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
  
  
  "BBSourceWaveInPhase"  /   RF_FLOAT_ARRAY	   \n
  "BBSourceWaveInPhaseFormat"  /  RF_UNSIGNED	\n 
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

