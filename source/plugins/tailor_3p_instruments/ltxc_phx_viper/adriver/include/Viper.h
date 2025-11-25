#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/** @file
    @brief VIPER Application Library */


#include "Unison.h"


/// A name space to differentiate between vendors
namespace LTXC {

  /// VIPER driver API set
  enum VIPER_ConnectMode_ENUM 
  {
      VIPER_Disconnected,  // Only used for Get return.
      VIPER_AWG_TO_TX, 
      VIPER_DIG_TO_RX, 
      VIPER_EXT_TO_TX, 
      VIPER_EXT_TO_RX, 
      VIPER_AWG_TO_DUT, 
      VIPER_DIG_TO_DUT
  };
  typedef EnumS  <VIPER_ConnectMode_ENUM> VIPER_ConnectModeS;
  typedef EnumM  <VIPER_ConnectMode_ENUM> VIPER_ConnectModeM;
  typedef EnumM1D<VIPER_ConnectMode_ENUM> VIPER_ConnectModeM1D;

  /// VIPER driver API set
  enum VIPER_ModulationMode_ENUM 
  {
      VIPER_I, 
      VIPER_Q, 
      VIPER_I_Q
  };
  typedef EnumS  <VIPER_ModulationMode_ENUM> VIPER_ModModeS;
  typedef EnumM  <VIPER_ModulationMode_ENUM> VIPER_ModModeM;
  typedef EnumM1D<VIPER_ModulationMode_ENUM> VIPER_ModModeM1D;

  /// VIPER reference clock
  enum VIPER_RefClock_ENUM 
  {
      VIPER_REFCLK_1 = 1,
      VIPER_REFCLK_2,
	  VIPER_TX,
	  VIPER_RX
  };
  typedef EnumS  <VIPER_RefClock_ENUM> VIPER_RefClockS;
  typedef EnumM  <VIPER_RefClock_ENUM> VIPER_RefClockM;
  typedef EnumM1D<VIPER_RefClock_ENUM> VIPER_RefClockM1D;

  class Viper
  {
  public:
    /** @addtogroup VIPERSoftware
    @{ 

    The VIPER is controlled using APIs. 

    To use these APIs in an ApplicationLibrary, 
    -# The ApplicationLibrary object needs to set the include path to include the directory containing the header file: <br>
    /opt/unison_addons/viper/<OS name, e.g. U5.1.0>/<revision, e.g. "Rev1" or "latest">/$ARCH_NAME/plugin/include
    -# The ApplicationLibrary source code needs to have "#include <Viper.h>"
    
    To stay locked to a specific version of the plugin as newer versions get installed, the 
    TestTool > Services > Set Qualified OS menu can be used to select the current OS as the one to 
    be used when loading the program from the Launcher.
    */     

    /** @par Synopsis
    
        - VIPER.Initialize()
    
        @par Description
        
        This is utilized to put the Viper into a default (reset) state.
        - Set reference clocks to the default frequency.
        - Set Pasternak modules to default.
        - Default for relays:  AWG to TX / DIG to RX

        The full setup sequence needs to be re-applied after the Viper has been initialized.<br>
        Initialization is part of the standard Test-Program Pre-load startup sequence. 
	 */
    static void Initialize();

    /** @par Synopsis
    
        - VIPER.SetRefClock(pin, VIPER_REFCLK_1, freq)
    
        @par Description
        
        Function to set frequency for the two 230MHz clocks.<br>
        
    */
    static void SetRefClock(const PinM& pin, const VIPER_RefClockM refClk, const FloatM freq);

    /** @par Synopsis
    
        - VIPER.GetRefClockFrequency(pin, VIPER_REFCLK_1)
    
        @par Description
        
        Function to get a frequency for the two 230MHz clocks.<br>
        
    */
    static FloatM GetRefClockFrequency(const PinM& pin, const VIPER_RefClockM refClk);

    /** @par Synopsis
    
        - VIPER.TerminateClock(pin, VIPER_RX )
    
        @par Description
        
        Function to terminate TX or RX clocks into 50 ohms and set reference frequency to 200 MHz.
        The user and system reference clocks are set to 0 MHz but do not have a resistive load setting.<br>
        
    */
    static void TerminateClock(const PinM& pin, const VIPER_RefClockM refClock );

    /** @par Synopsis
    
        - VIPER.SetSource(pin, RF_Freq, level, filter, I_Array, Q_Array, sampleRate, WaveformName, reload, loops)
    
        @par Description
        
        Function to set the reference sample rate and level of a DDS.<br>
        
    */
    static void SetSource(const PinM& 	 	Pin, 
						  const FloatM	 	RF_Freq, 				//	Viper carrier frequency
						  const FloatM	 	Level, 					//	Viper output level
						  const FloatS1D 	I_Array, 				//	Viper I Waveform for SwgHSB
						  const FloatS1D 	Q_Array,				//	Viper Q Waveform for SwgHSB
						  const	FloatM	 	SampleRate, 			       //	SwgHSB sample rate
						  const FloatM	 	SWG_Filter, 			       //	SwgHSB filter
						  const BoolS    	Reload, 		               //	load waveform into SwgHSB, or not
						  const StringS  	WaveformName, 			       //	name of DSP waveform for SwgHSB
						  const	UnsignedS       Loops  = UTL_VOID  );                    //	number of repeats
                                                  		       


    /** @par Synopsis
    
        - VIPER.SetCWSource(pin, RF_Freq, level, filter)
    
        @par Description
        
        Function to set the Viper source to an RF freq and
        Level using IF Waveforms and AWG sampling rate and
        number of samples.<br>
        
    */

    static void SetCWSource(const PinM& 	pin, const FloatM   RF_Freq, const FloatM   Level ,const FloatM  SWG_Filter);

    /** @par Synopsis
    
        - VIPER.SetCWMeasure(pin, RF_Freq, level, range,numberUTP )
    
        @par Description
        
        Function to set the Viper Measure to an RF freq , range and
        number of UTP averages.<br>
        
    */

    static void SetCWMeasure(const PinM&  pin,const FloatM RF_Freq,const FloatM range, const UnsignedS numberUTP);




    /** @par Synopsis
    
        - VIPER.GetCarrierFrequency(pin)
    
        @par Description
        
        Function to get the output carrier frequency.<br>
        
    */



    static FloatM GetCarrierFrequency(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.GetLevel(pin)
    
        @par Description
        
        Function to get the output level.<br>
        
    */
    static FloatM GetLevel(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.StartSource(pin)
    
        @par Description
        
        Function to set the measure range and sample rate.<br>
        
    */
    static void StartSource(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.StopSource(pin)
    
        @par Description
        
        Function to set the measure range and sample rate.<br>
        
    */
    static void StopSource(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.SetMeasure(pin, RF_Freq, level, sampleRate, filter, LO_Offset, numSamples, 
							DSP_Filter, averages, DDC_LO_Freq, VIPER_I );
    
        @par Description
        
        Function to set the measure range and sample rate.<br>
        
    */
    static void SetMeasure(	const PinM& 	  	 Pin, 
						  	const FloatM 	  	 RF_Freq, 				//	Viper input frequency
						  	const FloatM 	  	 Level, 				//	Viper input level
						  	const FloatM 	  	 SampleRate, 			//	Digitizer sample rate
						  	const FloatM 	  	 LO_Offset, 			//	LO offset for DigHSB
						  	const UnsignedS 	 NumSamples, 			//	Number of samples to digitize
						  	const FloatM 	  	 DSP_Filter, 			//	DigHSB filter
						  	const UnsignedS 	 Averages, 				// 	UTP averages
						  	const FloatM    	 DDC_LO_Freq, 			//	
						  	const VIPER_ModModeS ModMode = VIPER_I );	//	

    /** @par Synopsis
    
        - VIPER.StartMeasure(pin)
    
        @par Description
        
        Function to start the Viper and DigHSB measurementment.<br>
        
    */
    static void StartMeasure(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.Wait(pin)
    
        @par Description
        
        Function to wait for the measurement to complete or a timeout. Returns true on timeout.<br>
        
    */
    static BoolM Wait(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.ReadTimeDomain(pin, dataArray, simData)
    
        @par Description
        
        Function to readback time domain data.<br>
        
    */
    static void ReadTimeDomain(const PinM& Pin, FloatM1D &data, const FloatM1D &simData);

    /** @par Synopsis
    
        - VIPER.GetLoFrequency(pin)
    
        @par Description
        
        Function to get the measure RF frequency.<br>
        
    */
    static FloatM GetLoFrequency(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.GetRange(pin)
    
        @par Description
        
        Function to get the measure range.<br>
        
    */
    static FloatM GetRange(const PinM& Pin);

    /** @par Synopsis
    
        - VIPER.Connect(connPins, connMode, VIPER_I_Q)
    
        @par Description
        
        The connPins are connected based on the given mode.<br>
        
    */
    static void Connect(const PinM&,  const VIPER_ConnectModeM &val, const VIPER_ModModeM &modMode = VIPER_I_Q);

    /** @par Synopsis
    
        - VIPER.Disconnect(connPins)
    
        @par Description
        
        The connPins are connected based on the given mode.<br>
        
    */
    static void Disconnect(const PinM&);

    /** @par Synopsis
    
        - void GetConnectMode(const PinM& pinM, VIPER_ConnectModeM1D &txConnect, VIPER_ConnectModeM1D &rxConnect)
    
        @par Description
        
        Returns the TX and RX connection types for the requested pins.
    */
	static	void GetConnectMode(const PinM&, VIPER_ConnectModeM1D &, VIPER_ConnectModeM1D &);

	/** @par Synopsis

			- VIPER.ReadRFCalFactor(pins, frequency)

			@par Description

			Function to read back the RF calibration factor.<br>

	*/
	static FloatM ReadRFCalFactor(const PinM& pin, const FloatM& frequency);

	/** @par Synopsis

			- VIPER.ReadIFCalFactor(pin, frequency)

			@par Description

			Function to read back the IF calibration factor.<br>

	*/
	static FloatM ReadIFCalFactor(const PinM& pin, const FloatM& frequency);



        /** @} */

    /** @par Synopsis
    
        - VIPER.SetTimeout(timeout)
    
        @par Description
        
        Function to set the measurement timeout.<br>
        
    */
    static void SetTimeout(const FloatS Timeout);



	Viper( void );

  };

  extern Viper VIPER; ///< Global Viper instance
}
