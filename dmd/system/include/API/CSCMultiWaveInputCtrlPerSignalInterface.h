/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveInputCtrlPerSignalInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2008-06-17 11:33:22 +0200 (Tue, 17 Jun 2008) $
\version    1.0
\par        $Revision: 3723 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_INPUTCTRL_PER_SIGNAL_INTERFACE_H
#define CSC_MW_INPUTCTRL_PER_SIGNAL_INTERFACE_H

#include "CscDmdApi.h"

class CSCMultiWaveRipples;

 /**
\n CSCMultiWaveInputCtrlPerSignalInterface is the abstract class that contains
all functionality to control the digitizer input path settings. Four high speed
and four high precision digitizer paths are available per MultiWave board. The
analog high speed and high precision paths share the same DUT input lines and can
be alternative selected in the test program upon demand.
*/

class CSCMultiWaveInputCtrlPerSignalInterface 
{
	public:		
            virtual ~CSCMultiWaveInputCtrlPerSignalInterface() {}
	
	/**
	\brief
	Readback actual digitizer status
	Digitizer status behavior is
	READY --> ARMED --> BUSY --> READY
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->getStatus();
	\returns CSC::DMD::CSCRunStatus getStatus
	\arg READY - digitizer is ready (default state)
	\arg BUSY - digitizer is busy sampling data
	\arg ARMED - digitizer is armed
	\arg UNKNOWN_STATUS - unkown status (error)
	\code
	CSCMultiWaveArbitraryWave digWave("capture_lf");
	digWave.setPath(LOW_FREQUENCY);
	digWave.setLength(262144);
	digWave.setIncrement(1);

	// reserve memory
	cscTester->MultiWave()->Signal("sigA")->Memory()->createWaveform(&digWave);

	// digitizer setup
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfLowPassFilter(F_25_KHZ);
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfRange(10, DIFFERENTIAL);
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfOSRMode(256, FULLY_FILTERED);

	// ...

	CSC::DMD::CSCRunStatus digStatus = cscTester->MultiWave()->Signal("sigA")->InputCtrl()->getStatus(); // default status is READY. If status is not READY, prior capture did not complete.

	cscTester->MultiWave()->Signal("sigA")->ArmCtrl()->armDIG(&digWave);
	digStatus = cscTester->MultiWave()->Signal("sigA")->InputCtrl()->getStatus(); // digitizer is ARMED

	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->start();
	digStatus = cscTester->MultiWave()->Signal("sigA")->InputCtrl()->getStatus(); // digitizer is BUSY while sampling data

	if (cscTester->MultiWave()->Signal("sigA")->InputCtrl()->waitForCaptureFinish() == false) // wait for digitizer READY (with timeout)
	{
		// timeout occurred
	}

	digStatus = cscTester->MultiWave()->Signal("sigA")->InputCtrl()->getStatus(); // digitizer is READY because sampling finish

	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->stop();
	\endcode 
	*/

	virtual CSC::DMD::CSCRunStatus getStatus() = 0;
					
	/**
	\brief
	Setup the AD-Converter operating mode.
	The converter core is build up as a "Sigma-Delta-Converter".
	The converter has a decimation unit and a build in FIR filter.
	The output data rate and the pass-band frequency depends on the converter
	clock (ICLK) and the decimation and FIR filter settings.
	The table below shows the possible settings and the achievable output data rates and pass-band frequencies.
	\verbatim
	+---------+--------------------+---------------------+------------------+
	| Divider |     Filter Mode    | Pass-Band Bandwidth | Output Data rate | 
	+---------+--------------------+---------------------+------------------+
	|     8   |     Fully filtered |       1.0    MHz    |      2.5   MHz   |
	|     8   | Partially filtered |     562.5    kHz    |      2.5   MHz   |
	|    16   |     Fully filtered |     500.0    kHz    |      1.25  MHz   |
	|    16   | Partially filtered |     281.25   kHz    |      1.25  MHz   |
	|    32   |     Fully filtered |     250.0    kHz    |    625.0   kHz   |
	|    32   | Partially filtered |     140.625  kHz    |    625.0   kHz   |
	|    64   |     Fully filtered |     125.0    kHz    |    312.5   kHz   |
	|    64   | Partially filtered |      70.3125 kHz    |    312.5   kHz   |
	|   128   |     Fully filtered |      62.5    kHz    |    156.25  kHz   |
	|   128   | Partially filtered |      35.156  kHz    |    156.25  kHz   |
	|   256   |     Fully filtered |      31.25   kHz    |     78.125 kHz   |
	+---------+--------------------+---------------------+------------------+
	\endverbatim
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setLfOSRMode(unsigned int divider,CSC::DMD::CSCFilterTypeSettings mode);
	\param[in] divider   
	\arg divider values: 8, 16, 32, 64, 128, 256
	\param[in]  mode   
	\arg FULLY_FILTERED
	\arg PARTIAL_FILTERED
	\returns void
	\par Example
	\code
	// digitizer setup
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfLowPassFilter(F_25_KHZ);
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfRange(10, DIFFERENTIAL );
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfOSRMode(256, FULLY_FILTERED );
	\endcode 
	*/
	
	virtual void setLfOSRMode(unsigned int divider,CSC::DMD::CSCFilterTypeSettings mode) = 0;
	
	/**
	\brief
	start digitizing
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->start();
	\returns void
	\par Example
	\code
	CSCMultiWaveArbitraryWave  digWave("capture_lf");
	digWave.setPath(LOW_FREQUENCY);
	digWave.setLength(8192);
	digWave.setIncrement(1);
	
	// reserve memory
	
	cscTester->MultiWave()->Signal("sigA")->Memory()->createWaveform(&digWave);
	
	// digitizer setup
	
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfLowPassFilter(F_25_KHZ);
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfRange(10 V,DIFFERENTIAL );
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setLfOSRMode(256,  FULLY_FILTERED );
	
	// ...

	cscTester->MultiWave()->Signal("sigA")->ArmCtrl()->armDIG(&digWave);
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->start();
	
	if( cscTester->MultiWave()->Signal("sigA")->InputCtrl()->waitForCaptureFinish() == false )
	{
		// ...
	}
	
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->stop();
	
	cscTester->MultiWave()->Signal("sigA")->Memory()->getWaveform(&digWave);
	digWave.getDspWaveform()->writeAwavFile("./waves/LF_AC_Capture.awav");
	\endcode
	*/
	
	virtual void start() = 0;
	
	/**
	\brief
	stop digitizing
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->stop();
	\returns void
	\see start
	*/
	
	virtual void stop() = 0;
					
	/**
	\brief
	Select a low pass filter for the high speed digitizer path. The -3dB attenuation point
	of the filter is located at the frequencies listed below.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setHfFilter(CSC::DMD::CSCFilterSelections filter);
	\param[in]  filter
	\arg CONDITION no Low Pass Filter   
	\arg BYPASS 	
	\arg CONDITION 1.2 MHz LP (5 pole Butterworth)
	\arg F_1P2_MHZ 
	\arg CONDITION 12 MHz LP (5 pole Butterworth)
	\arg F_12_MHZ
	\arg CONDITION 50 MHz LP (5 pole Butterworth)
	\arg F_50_MHZ
	\returns void
	*/
	
	virtual void setHfLowPassFilter(CSC::DMD::CSCFilterSelections filter) = 0;
	
	/**
	\brief
	Setup the high speed digitizer range.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setHfRange(double range,CSC::DMD::CSCChannelConfiguration mode);
	\param[in] range
	\arg UNIT volt
	\arg CONDITION 0.50V output range (0.250V at 50 Ohm load)
	\arg range <= 0.5 		
	\arg CONDITION 1.00V output range (0.500V at 50 Ohm load) 
	\arg 0.5 < range <= 1.0
	\arg CONDITION 3.33V output range (1.665V at 50 Ohm load)
	\arg range > 1.0 
	\param[in]  mode
	\arg CONDITION x 1 scaling
	\arg SINGLE_ENDED
	\arg CONDITION x 0.5 attenuator for correct scaling
	\arg DIFFERENTIAL	
	\returns void
	*/
	
	virtual void setHfRange(double range ,CSC::DMD::CSCChannelConfiguration mode ) = 0;
	
	/**
	\brief
	Set the HF Input Termination
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setHfInputTermination(CSC::DMD::CSCChannelConfiguration mode);
	\param[in]  mode   
	\arg SINGLE_END		- both P and N are terminated with 50 Ohm to ground
	\arg DIFFERENTIAL	- P and N are terminated with 100 Ohm differential
	\returns void
	*/
	
	virtual void setHfInputTermination(CSC::DMD::CSCChannelConfiguration mode) = 0;
	
	/**
	\brief
	Set the HF Input Termination Negative
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setHfTermMinus(CSC::DMD::CSCDIGHighFreqTermination term);
	\param[in]  term
	\arg CONDITION 50 Ohm input impedance   
	\arg R_50
	\arg CONDITION High impedance input
	\arg R_500
	\returns void
	*/

	virtual void setHfTermMinus(CSC::DMD::CSCDIGHighFreqTermination term) = 0;
	
	/**
	\brief
	Set the HF Input Termination Positive
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setHfTermPlus(CSC::DMD::CSCDIGHighFreqTermination term);
	\param[in]  term   
	\arg CONDITION 50 Ohm input impedance   
	\arg R_50
	\arg CONDITION High impedance input
	\arg R_500
	\returns void
	*/ 

	virtual void setHfTermPlus(CSC::DMD::CSCDIGHighFreqTermination term) = 0;
	
	/**
	\brief
	Select a low pass filter for the high precision digitizer path. The -3dB attenuation point
	of the filter is located at the frequencies listed below.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setLfLowPassFilter(CSC::DMD::CSCFilterSelections filter);
	\param[in]  filter
	\arg CONDITION  no Low Pass Filter  
	\arg BYPASS
	\arg CONDITION   1 kHz 40dB Notch filter 
	\arg NOTCH
	\arg CONDITION  25 kHz LP (6 pole Butterworth)  
	\arg F_25_KHZ
	\arg CONDITION 100 kHz LP (4 pole Butterworth)  
	\arg F_100_KHZ
	\arg CONDITION 250 kHz LP (4 pole Butterworth)  
	\arg F_250_KHZ
	\returns void
	\warning Condition 22 kHz LP (F_22_KHZ) is deprecated. Selecting F_22_KHZ
	\warning would display a warning message and F_25_KHZ would be selected instead.
	*/
	
	virtual void setLfLowPassFilter(CSC::DMD::CSCFilterSelections filter) = 0;  
	
	/**
	\brief
	Setup the high precision digitizer range.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setLfRange(double range,CSC::DMD::CSCChannelConfiguration mode);
	\param[in] range
	\arg UNIT volt
	\arg CONDITION 1.25 V input range   
	\arg range <= 1.25
	\arg CONDITION 2.50 V input range
	\arg 1.25 < range <= 2.5
	\arg CONDITION 5.00 V input range
	\arg 2.5 < range <= 5.0
	\arg CONDITION 10.00 V input range
	\arg range > 5.0
	\param[in]  mode
	\arg CONDITION x 1 sacling
	\arg SINGLE_ENDED
	\arg CONDITION x 0.5 attenuator for correct scaling
	\arg DIFFERENTIAL
	\returns void
	\see start
	*/
	
	virtual void setLfRange(double range,CSC::DMD::CSCChannelConfiguration mode) = 0;

	/**
	\brief
	Apply a Waveformobject to digitizer (only arbitrary is allowed)
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->apply(&myWaveform);
	\param[in]  waveObject   
	\arg pointer to a waveform object
	\returns void
	\see start
	*/
	virtual void apply(CSCMultiWaveRipples *waveObject) = 0;
	
	/**
	\brief
	Enable/disable Low Frequency ADC. Auto powered up during program load.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->powerUpLf(bool powerUp);
	\param[in]  powerUp   
	\arg true 	- power up
	\arg false 	- power down
	\returns void
	*/
	
	virtual void powerUpLf(bool powerUp) = 0;
	
	/**
	\brief
	Reset Lf Path
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->resetLf();
	\returns void
	*/
	virtual void resetLf() = 0;
	
	/**
	\brief
	Enable/disable HF Clock
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setHfClock(bool on);
	\param[in]  on   
	\arg true 	- turn on
	\arg false 	- turn off
	\returns void 
	*/
	
	virtual void setHfClock(bool on) = 0;
	
	/**
	\brief
	Enable/disable LF Clock
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->setLfClock(bool on);
	\param[in]  on   
	\arg true 	- turn on
	\arg false 	- turn off
	\returns void 
	*/
	
	virtual void setLfClock(bool on) = 0;
	
	/**
	\brief
	The functions waits until the digitizer has finish a running sample job. The command
	has be applied site by site inside a serial loop for multi site applications.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->waitForCaptureFinish();
	\param[in] t
	\arg UNIT seconds   
	\arg time in seconds for timeout (by default 5.0)
	\returns bool
	\arg true digitizer(s) finish
	\arg false digitizer(s) dont finish in selected time
	\see start
	*/
	
	virtual bool waitForCaptureFinish(double t = 5.0) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS	
		
	/**
	\brief
	Not tested yet, will be used/documented in future version.
	*/	
	
	virtual double getMin(CSC::DMD::CSCSignalPath path) = 0;
	
	/**
	\brief
	Not tested yet, will be used/documented in future version.
	*/	
	
	virtual double getMax(CSC::DMD::CSCSignalPath path) = 0;
	
	/**
	\brief
	Not tested yet, will be used/documented in future version.
	*/	
	
	virtual double getAverage(CSC::DMD::CSCSignalPath path) = 0;
	
#endif /* DOXYGEN_SHOULD_SKIP_THIS */	
	
	/**
	\brief
	Force an event through software command
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->forceEvent(FE_START);
	\param[in]  event   
	\arg FE_STEP_TRIGGER single step mode
	\arg FE_START start at trigger
	\returns void
	*/
	
	virtual void forceEvent(CSC::DMD::CSCTriggerForceEvent event) = 0;	

	/**
	\brief
	Setup digitizer start source. The start source can be either controlled from
	SOFTWARE through the command forceEvent(), from a back plane event or through the
	DUT interface trigger line.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->selectStartInput(TQ_GATE_LB);
	\param[in]  qualification   
	\arg TQ_SOFTWARE (default) start digitizer software on software command forceEvent()
	\arg TQ_GATE_LB digitizer waveform when load brd trigger line is high
	\arg TQ_GATE_BP digitizer. waveform when backplane trigger ev. line is high
	\arg TQ_GATE_INVERTED_LB digitizer wave when load board trigger line is low
	\arg TQ_GATE_INVERTED_BP digitizer wave when backplane trigger event line is low
	\arg TQ_RISING_EDGE_LB start digitizer on rising edge of load board trigger line
	\arg TQ_RISING_EDGE_BP start digitizer on rising edge of backplane event line
	\arg TQ_FALLING_EDGE_LB start digitizer on falling edge of load board trig. line
	\arg TQ_FALLING_EDGE_BP start digitizer on falling edge of backplane event line
	\arg TQ_ANY_EDGE_LB start digitizer on any edge of load board trigger line
	\arg TQ_ANY_EDGE_BP start digitizer on any edge of backplane event line	
	\returns void
	*/
	
	virtual void selectStartInput(const CSC::DMD::CSCTriggerQualification &qualification) = 0;
	
	/**
	\brief				
	Setup the control signal for the single trigger mode. A single sample is generated or
	digitised when a trigger occurs. The trigger source can be either from SOFTWARE,
	from the backplane trigger line or from the DUT interface trigger line. The mode
	"TQ_DISABLE" which is the default value switches back to normal generator/sample mode.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->selectStepTrigger(TQ_RISING_EDGE_LB);
	\param[in]  qualification   
	\arg TQ_SOFTWARE generate trigger for next generator sample withsoftware command forceEvent(FE_STEP_TRIGGER)
	\arg TQ_RISING_EDGE_LB next sample on rising edge of load board trigger line
	\arg TQ_RISING_EDGE_BP next sample on rising edge of backplane event line
	\arg TQ_FALLING_EDGE_LB next sample on rising edge of load board trigger line
	\arg TQ_FALLING_EDGE_BP next sample on rising edge of backplane event line
	\arg TQ_ANY_EDGE_LB next sample on any edge of load board trigger line
	\arg TQ_ANY_EDGE_BP next sample on any edge of backplane event line
	\arg TQ_DISABLE (default) disable single step mode
	*/
	
	virtual void selectStepTrigger(const CSC::DMD::CSCTriggerQualification &qualification) = 0;

	/**
	\brief
	Enable/disable ADC clock output to test head.
	The ADC output clock could be used to trigger an external sample-and-hold circuit or other application-specific
	circuitry, or used for debug purposes. The ADC output clock may need to go through a jitter reduction and phase
	alignment circuitry on the user load board to provide a good clock.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->enableOutputClock(bool enable);
	\param[in]  enable
	\arg true   -  enable output of ADC clock
	\arg false  - disable output of ADC clock
	\returns void
	*/
	virtual void enableOutputClock(bool enable) = 0;

	/**
	\brief
	Check the status of the ADC clock output.
	\par Synopsis: cscTester->MultiWave()->Signal()->InputCtrl()->isOutputClockEnabled();
	\returns true if ADC clock is available at the output (enabled), otherwise false
	\see enableOutputClock
	*/
	virtual bool isOutputClockEnabled() = 0;
};
#endif


