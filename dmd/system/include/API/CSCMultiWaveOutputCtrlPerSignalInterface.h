/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveOutputCtrlPerSignalInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2008-04-23 16:10:29 +0200 (Wed, 23 Apr 2008) $
\version    1.0
\par        $Revision: 3593 $
\par        $Source:   $
\par        $Header:   $

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_OUTPUTCTRL_PER_SIGNAL_INTERFACE_H
#define CSC_MW_OUTPUTCTRL_PER_SIGNAL_INTERFACE_H


#include "CSCMultiWaveArbitrary.h"

/**
\n CSCMultiWaveInputCtrlPerSignalInterface is the abstract class that contains
 all functionality to control the generator path settings. Four high speed and
four high precision generator paths are available per MultiWave board. The
analog high speed and high precision paths share the same DUT output lines and can be alternatively selected in the test program upon demand.
*/

class CSCMultiWaveOutputCtrlPerSignalInterface
{
	public:
            virtual ~CSCMultiWaveOutputCtrlPerSignalInterface() {}

	/**
	\brief
	Return Generator status
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->getAWGStatus();
	\returns CSC::DMD::CSCRunStatus
	\arg READY ready
	\arg BUSY is running
	\arg UNKNOWN_STATUS invalid status
	*/

	virtual CSC::DMD::CSCRunStatus getAWGStatus() = 0;

	/**
	\brief
	Select a low pass filter for the high speed generator path. The -3dB attenuation point of the filter is located at the frequencies listed below.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setHfFilter(CSC::DMD::CSCFilterSelections filter);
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
	\par Example
	\code
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setHfFilter(F_12_MHZ);
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setHfRange(1.0);
	\endcode
	\warning Condition 100 MHz LP (F_100_MHZ) is deprecated. Selecting F_100_MHZ
	\warning would display a warning message and F_50_MHZ would be selected instead.
	*/

	virtual void setHfFilter(CSC::DMD::CSCFilterSelections filter) = 0;

	/**
	\brief
	Setup the high frequency generator range.
	Note: Range refers to maximum amplitude to be generated without external load.
	With a load of 50 Ohm for optimal line termination only half of the amplitude applies on the generator output.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setHfRange(double range);
	\param[in] range in Volt
	\arg CONDITION 0.5V output range (0.25V at 50 Ohm load)
	\arg range <= 0.5
	\arg CONDITION 1.0V output range (0.50V at 50 Ohm load)
	\arg 0.5 < range <= 1.0
	\arg CONDITION 2.0V output range (1.00V at 50 Ohm load)
	\arg 1.0 < range <= 2.0
	\arg CONDITION 3.4V output range (1.70V at 50 Ohm load)
	\arg range > 2.0
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setHfFilter(F_12_MHZ);
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setHfRange(1.0);
	\endcode
	*/

	virtual void setHfRange(double range) = 0;

	/**
	\brief
	Setup DC baseline offset voltage for positive and negative high frequency generator output terminal.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setHfBaseline(double baseP, double baseN);
	\param[in] baseP positive baseline offset in Volt
	\arg CONDITION positive baseline
	\arg -3.4V <= baseline <= +3.4V
	\param[in] baseN negative baseline offset in Volt
	\arg CONDITION negative baseline
	\arg -3.4V <= baseline <= +3.4V
	\returns void
	*/

	virtual void setHfBaseline(double baseP, double baseN) = 0;

	/**
	\brief
	Select a low pass filter for the high precision generator path. The -3dB attenuation point of the filter is located at the frequencies listed below.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setLfFilter(CSC::DMD::CSCFilterSelections filter);
	\param[in]  filter
	\arg CONDITION  no Low Pass Filter
	\arg BYPASS 
	\arg CONDITION  1.4 kHz LP (6 pole Butterworth)
	\arg F_1P4_KHZ
	\arg CONDITION  5 kHz LP (6 pole Butterworth)
	\arg F_5_KHZ
	\arg CONDITION  10 kHz LP (4 pole Butterworth)
	\arg F_10_KHZ
	\arg CONDITION  25 kHz LP (4 pole Butterworth)
	\arg F_25_KHZ
	\arg CONDITION  110 kHz LP (4 pole Butterworth)
	\arg F_110_KHZ
	\returns void
	\par Example 
	\code
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setLfFilter(F_10_KHZ);
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setLfRange(1.0);
	\endcode
	*/

	virtual void setLfFilter(CSC::DMD::CSCFilterSelections filter) = 0;

	/**
	\brief
	Setup the high precision, low frequency generator range.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setLfRange(double range);
	\param[in] range
	\arg UNIT volt
	\arg CONDITION 1.25 V input range
	\arg 	range <= 1.25
	\arg CONDITION 2.50 V input range
	\arg 	1.25 < range <= 2.5
	\arg CONDITION 5.00 V input range
	\arg 	2.5 < range <= 5.0
	\arg CONDITION 10.00 V input range
	\arg 	range > 5.0
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setLfFilter(F_10_KHZ);
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setLfRange(1.0);
	\endcode
	*/

	virtual void setLfRange(double range) = 0;

	/**
	\brief
	Setup DC baseline voltage for positive and negative low frequency generator output terminal.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setLfBaseline(double baseP, double baseN);
	\param[in]  baseP
	\arg UNIT volt
	\arg CONDITION  postive baseline
	\arg MIN -10
	\arg MAX 10
	\param[in]  baseN
	\arg UNIT volt
	\arg CONDITION  negative baseline
	\arg MIN -10
	\arg MAX 10
	\returns void
	\par Example
	*/

	virtual void setLfBaseline(double baseP, double baseN) = 0;

	/**
	\brief
	Start generator by software
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->start();
	\returns void
	*/

	virtual void start() = 0;

	/**
	\brief
	Stop generator by software
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->stop();
	\returns void
	\par Example
	\code
DspWaveform *awgDspWave = new DspWaveform("awg.awav"); // get Wave from file

CSCMultiWaveArbitraryWave awgWave("awg_pal");
awgWave.setDspWaveform(awgDspWave);
awgWave.setPath(HIGH_FREQUENCY);
awgWave.setIncrement(1);
awgWave.setLoop(LOOP_FOREVER);

// to memory
cscTester->MultiWave()->Signal("SigA")->Memory()->loadWaveform(&awgWave);

// setup and start
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setHfFilter(F_12_MHZ);
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->setHfRange(1.0);
cscTester->MultiWave()->Signal("SigA")->ArmCtrl()->armAWG(&awgWave);
cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->start();

// ...

// stop

cscTester->MultiWave()->Signal("SigA")->OutputCtrl()->stop();
	\endcode
	*/

	virtual void stop() = 0;

	/**
	\brief
	Apply a Waveformobject to generator
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->apply(CSCMultiWaveRipples *waveObject);
	\param[in]  waveObject
	\arg pointer to a waveform object
	\returns void
	\see start
	*/

	virtual void apply(CSCMultiWaveRipples *waveObject) = 0;

	/**
	\brief
	Enable/Disable sample Clock for HF-Generator
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setHfClock(bool on);
	\param[in]  on
	\arg true  	- enable
	\arg false	- disable
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("sigA")->Clock()->setClock(CLOCK_1, 370E+6, 50, true);
cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->setLfClock(true);
	\endcode
	*/

	virtual void setHfClock(bool on) = 0;

	/**
	\brief
	Enable/Disable sample Clock for LF-Generator
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->setLfClock(bool on);
	\param[in]  on
	\arg true  	- enable
	\arg false	- disable
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("sigA")->Clock()->setClock(CLOCK_1, 370E+6, 50, true);
cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->setLfClock(true);
	\endcode
	*/

	virtual void setLfClock(bool on) = 0;

	/**
	\brief
	Force an event through software command
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->forceEvent(CSC::DMD::CSCTriggerForceEvent event);
	\param[in] event
	\arg CONDITION single step mode
	\arg FE_STEP_TRIGGER
	\arg CONDITION ramp up at trigger
	\arg FE_RAMP_UP
	\arg CONDITION ramp down at trigger
	\arg FE_RAMP_DOWN
	\arg CONDITION start at trigger
	\arg FE_START
	\returns void
	*/

	virtual void forceEvent(CSC::DMD::CSCTriggerForceEvent event) = 0;

	/**
	\brief
	Setup Generator start source. The start source can be either controlled from
	SOFTWARE through the command forceEvent(), from a back plane event or through the DUT interface trigger line.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->selectStartInput(const CSC::DMD::CSCTriggerQualification &triggerQualification);
	\param[in]  triggerQualification
	\arg TQ_SOFTWARE (default) start generator software on software command forceEvent()
	\arg TQ_GATE_LB generator waveform when load brd trigger line is high
	\arg TQ_GATE_BP generator. waveform when backplane trigger ev. line is high
	\arg TQ_GATE_INVERTED_LB generator wave when load board trigger line is low
	\arg TQ_GATE_INVERTED_BP generator wave when backplane trigger event line is low
	\arg TQ_RISING_EDGE_LB start generator on rising edge of load board trigger line
	\arg TQ_RISING_EDGE_BP start generator on rising edge of backplane event line
	\arg TQ_FALLING_EDGE_LB start generator on falling edge of load board trig. line
	\arg TQ_FALLING_EDGE_BP start generator on falling edge of backplane event line
	\arg TQ_ANY_EDGE_LB start generator on any edge of load board trigger line
	\arg TQ_ANY_EDGE_BP start generator on any edge of backplane event line
	\returns void
	*/

	virtual void selectStartInput(const CSC::DMD::CSCTriggerQualification &triggerQualification) = 0;

	/**
	\brief
	Setup the control signal for the single trigger mode. A single sample is generated or
	digitised when a trigger occurs. The trigger source can be either from SOFTWARE,
	from the backplane trigger line or from the DUT interface trigger line. The mode
	"TQ_DISABLE" which is the default value switches back to normal generator/sample mode.
	\par Synopsis: cscTester->MultiWave()->Signal()->OutputCtrl()->selectStepTrigger(const CSC::DMD::CSCTriggerQualification &triggerQualification);
	\param[in] triggerQualification
	\arg TQ_SOFTWARE generate trigger for next generator sample withsoftware command forceEvent(FE_STEP_TRIGGER)
	\arg TQ_RISING_EDGE_LB next sample on rising edge of load board trigger line
	\arg TQ_RISING_EDGE_BP next sample on rising edge of backplane event line
	\arg TQ_FALLING_EDGE_LB next sample on rising edge of load board trigger line
	\arg TQ_FALLING_EDGE_BP next sample on rising edge of backplane event line
	\arg TQ_ANY_EDGE_LB next sample on any edge of load board trigger line
	\arg TQ_ANY_EDGE_BP next sample on any edge of backplane event line
	\arg TQ_DISABLE (default) disable single step mode
	*/

	virtual void selectStepTrigger(const CSC::DMD::CSCTriggerQualification &triggerQualification) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
	virtual void selectRampCtrl(const CSC::DMD::CSCTriggerQualification &) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */	
};
#endif
