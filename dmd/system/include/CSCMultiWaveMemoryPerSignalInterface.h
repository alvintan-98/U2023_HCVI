/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveMemoryPerSignalInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2007-12-10 11:33:44 +0100 (Mon, 10 Dec 2007) $
\version    1.0
\par        $Revision: 3258 $
\par        $Source:   $
\par        $Header:   $

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_MEMORY_PER_SIGNAL_INTERFACE_H
#define CSC_MW_MEMORY_PER_SIGNAL_INTERFACE_H

#include "CSCMultiWaveArbitrary.h"

/**
\n CSCMultiWaveMemoryPerSignalInterface is the abstract class that contains the memory managment functions for the generator and digitizer path.
*/

class CSCMultiWaveMemoryPerSignalInterface
{
	public:
            virtual ~CSCMultiWaveMemoryPerSignalInterface() {}

	/**
	\brief
	Upload data from capture memory and store data in waveform object
	\par Synopsis: cscTester->MultiWave()->Signal()->Memory()->getWaveform(CSCMultiWaveArbitraryWave *waveFormObject);
	\param[in] waveFormObject
	\arg pointer to waveform object
	\returns void
	\par Example
	\code
// digitizer setup
CSCMultiWaveArbitraryWave digWave("dig_diffGain");

digWave.setPath(HIGH_FREQUENCY);
digWave.setLength(1024);
digWave.setIncrement(1);

// allocate memory
cscTester->MultiWave()->Signal("sigA")->Memory()->createWaveform(&digWave);

// ...

// arm and start
cscTester->MultiWave()->Signal("sigA")->ArmCtrl()->armDIG(&digWave);
cscTester->MultiWave()->Signal("sigA")->InputCtrl()->start();

// ...

cscTester->MultiWave()->Signal("sigA")->InputCtrl()->stop();

// get waveform from capture memory
cscTester->MultiWave()->Signal("sigA")->Memory()->getWaveform(&digWave);
DspWaveform *acpDspWave = digWave.getDspWaveform();

//  store to awav file
acpDspWave->writeAwavFile("./waves/diffGainPhase_Capture.awav");

// now free the waveform
acpDspWave->free();

// and finally remove waveform from capture memory
cscTester->MultiWave()->Signal("sigA")->Memory()->removeWaveform(&digWave);
	\endcode
	*/

	virtual void getWaveform(CSCMultiWaveArbitraryWave *waveFormObject) = 0;

	/**
	\brief
	Download data into generator memory from waveform object
	\par Synopsis: cscTester->MultiWave()->Signal()->Memory()->loadWaveform(CSCMultiWaveArbitraryWave *waveFormObject);
	\param[in] waveFormObject
	\arg pointer to waveform object
	\returns void
	\par Example
	\code
// ...

DspWaveform *awgDspWave = new DspWaveform();
awgDspWave->readAwavFile("./waves/diffGainAWG.awav");

CSCMultiWaveArbitraryWave awgWave("awg_diffGain");

awgWave.setDspWaveform(awgDspWave);
awgWave.setPath(HIGH_FREQUENCY);
awgWave.setIncrement(1);
awgWave.setLoop(LOOP_FOREVER);
awgWave.setAmplitude(1.0);

// transfer to generator memory
cscTester->MultiWave()->Signal("sigA")->Memory()->loadWaveform(&awgWave);

// ...
	\endcode
	*/

	virtual void loadWaveform(CSCMultiWaveArbitraryWave *waveFormObject) = 0; // auto alloc

	/**
	\brief
	Allocated waveform in capture memory
	\par Synopsis: cscTester->MultiWave()->Signal()->Memory()->createWaveform(CSCMultiWaveArbitraryWave *waveFormObject);
	\param[in] waveFormObject
	\arg pointer to waveform object
	\returns void
	\see getWaveform
	*/

	virtual void createWaveform(CSCMultiWaveArbitraryWave *waveFormObject) = 0; // auto alloc

	/**
	\brief
	Free memory space in generator or capture memory
	\par Synopsis: cscTester->MultiWave()->Signal()->Memory()->removeWaveform(CSCMultiWaveArbitraryWave *waveFormObject);
	\param[in] waveFormObject
	\arg pointer to waveform object
	\returns void
	\see getWaveform
	*/

	virtual void removeWaveform(CSCMultiWaveArbitraryWave *waveFormObject) = 0; // auto free

#ifndef DOXYGEN_SHOULD_SKIP_THIS
	/**
	\brief
	Permit blocktransfer (if there is hardware support for this feature)
	\par Synopsis: cscTester->MultiWave()->Signal()->Memory()->permitBlockTransfer();
	\returns void
	\see forbidBlockTransfer
	\see isBlockTransferPermitted
	 */

	virtual void permitBlockTransfer() = 0;

	/**
	\brief
	Forbid blocktransfer (if there is hardware support for this feature)
	\par Synopsis: cscTester->MultiWave()->Signal()->Memory()->forbidBlockTransfer();
	\returns void
	\see permitBlockTransfer
	\see isBlockTransferPermitted
	 */

	virtual void forbidBlockTransfer() = 0;

	/**
	\brief
	Get blocktransfer permit/forbid status
	\par Synopsis: cscTester->MultiWave()->Signal()->Memory()->isBlockTransferPermitted();
	\returns bool
	\arg true is blocktransfer is permitted
	\see permitBlockTransfer
	\see forbidBlockTransfer
	 */

	virtual bool isBlockTransferPermitted() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
};

#endif
