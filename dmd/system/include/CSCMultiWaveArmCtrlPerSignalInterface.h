/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveArmCtrlPerSignalInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_ARM_CTRL_PER_SIGNAL_INTERFACE_H
#define CSC_MW_ARM_CTRL_PER_SIGNAL_INTERFACE_H

#include "CSCMultiWaveRipples.h"
/**
\n CSCMultiWaveArmCtrlPerSignalInterface is the abstract class that contains 
the arming of the generator and digitizer channels functions. The basic channel setup
is written to the hardware.
/see CSCMultiWaveInputCtrlPerSignalInterface
/see CSCMultiWaveOutputCtrlPerSignalInterface
*/

class CSCMultiWaveArmCtrlPerSignalInterface
{
	public:		
            virtual ~CSCMultiWaveArmCtrlPerSignalInterface() {}
	
	// awg

	/**
	\brief
	Arm the Generator (apply wave object before), prepare AWG setup: amplitude scaling, amplitude vs. range check, memory handling,
	fill internal data pipeline
	\par Synopsis: cscTester->MultiWave()->Signal()->ArmCtrl()->armAWG(CSCMultiWaveRipples *waveFormObject);
	\param[in] waveFormObject  
	\arg pointer to waveform object (The waveform object can be a type of arbitrary wave, sine or ramp wave.)
	\returns void
	\par Example 
	\code
	// generator setup

	DspWaveform *awgDspWave = new DspWaveform();
	awgDspWave->readAwavFile("./waves/diffGainAWG.awav");
	
	CSCMultiWaveArbitraryWave  awgWave("awg_diffGain");
	
	awgWave.setDspWaveform(awgDspWave);
	awgWave.setPath(HIGH_FREQUENCY);
	awgWave.setIncrement(1);
	awgWave.setLoop(LOOP_FOREVER);
	awgWave.setAmplitude( 1.0 );
	
	// send to generator memory
	
	cscTester->MultiWave()->Signal("sigA")->Memory()->loadWaveform(&awgWave);
	
	// filter/range Setup
	
	cscTester->MultiWave()->Signal("sigA")->ConnectionCtrl()->connect(SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
	cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->setHfFilter(F_12_MHZ);
	cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->setHfRange(1.0);
	
	// arm and start
	
	cscTester->MultiWave()->Signal("sigA")->ArmCtrl()->armAWG(&awgWave);
	cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->start();
	\endcode
	*/

	virtual void armAWG(CSCMultiWaveRipples *waveFormObject) = 0;
	
	/**
	\brief
	Arm the Generator, prepare AWG setup: amplitude scaling, amplitude vs. range check, memory handling,
	fill internal data pipeline
	\par Synopsis: cscTester->MultiWave()->Signal()->ArmCtrl()->armAWG(CSC::DMD::CSCSignalPath path);
	\returns void
	\see armAWG
	*/

	virtual void armAWG() = 0;
	
	// acp
	
	/**
	\brief
	Arm digitizer
	\par Synopsis: cscTester->MultiWave()->Signal()->ArmCtrl()->armDIG(&waveObject);
	\param[in]  path  
	\arg LOW_FREQUENCY
	\arg HIGH_FREQUENCY
	\returns void
	\see armDIG
	*/

	virtual void armDIG(CSC::DMD::CSCSignalPath path) = 0;
	
	/**
	\brief
	Prepare digitizer setup: memory handling, sample length
	\par Synopsis: cscTester->MultiWave()->Signal()->ArmCtrl()->armDIG(CSCMultiWaveRipples *waveFormObject);
	\param[in]  waveFormObject  
	\arg pointer to waveform object (The waveform object can be a type of arbitrary wave, sine or ramp wave.)
	\returns void
	\par Example
	\code
	// digitizer setup
		
	CSCMultiWaveArbitraryWave  digWave("dig_diffGain");
	digWave.setPath(HIGH_FREQUENCY);  	                       
	digWave.setLength(1024);
	digWave.setIncrement(1);	
	                          
	// allocate
	             
	cscTester->MultiWave()->Signal("sigA")->Memory()->createWaveform(&digWave);
	
	// connect
	
	cscTester->MultiWave()->Signal("sigA")->ConnectionCtrl()->connect(SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
	
	// set filter
	
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setHfLowPassFilter(F_12_MHZ);       
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setHfInputTermination(SINGLE_ENDED ); 
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setHfTermMinus(DIG_HF_TERMINATION_50);
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setHfTermPlus(DIG_HF_TERMINATION_50);
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->setHfRange(2.0, DIFFERENTIAL);
	
	// arm and start
	
	cscTester->MultiWave()->Signal("sigA")->ArmCtrl()->armDIG(&digWave);	
	cscTester->MultiWave()->Signal("sigA")->InputCtrl()->start();
	\endcode
	*/
	
	virtual void armDIG(CSCMultiWaveRipples *waveFormObject) = 0;
	
};

#endif


