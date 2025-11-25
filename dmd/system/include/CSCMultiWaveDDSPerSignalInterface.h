/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveDDSPerSignalInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2007-11-05 19:05:40 +0100 (Mon, 05 Nov 2007) $
\version    1.0
\par        $Revision: 3013 $
\par        $Source:   $
\par        $Header:   $


Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_DDS_PER_SIGNAL_INTERFACE_H
#define CSC_MW_DDS_PER_SIGNAL_INTERFACE_H

#include "CscDmdApi.h"

/**
\n CSCMultiWaveDDSPerSignalInterface is the abstract class that contains
the basic DDS reference clock setup used to drive the on board PLL master
clocks.
Each MULTI_WAVE boards has two DDS channels and two PLL master clock units.
Each channel sample clock can be derived from the two PLL master clocks with
independent per channel clock dividers. The DDS frequency has a range of 350-385
MHz. The PLL multiplies the DDS clock with a factor of 10 to 3.5-3.85 GHz which forms
the two master clocks.
/see CSCMultiWaveClockPerSignalInterface
*/

class CSCMultiWaveDDSPerSignalInterface
{
	public:
            virtual ~CSCMultiWaveDDSPerSignalInterface() {}

	/**
	\brief
	Setup DDS frequency for master clock generation. Two DDS units are available per
	board
	\par Synopsis: cscTester->MultiWave()->Signal()->DDSCtrl()->setRefFrequency(CSC::DMD::CSCClockSelection clock, double frequency);
	\param[in]  clock
	\arg CLOCK_1
	\arg CLOCK_2
	\param[in] frequency
	\arg UNIT Hz
	\arg CONDITION DDS frequency -> x10 = PLL frequency
	\arg MIN 350E+6
	\arg MAX 385E+6
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->powerUpRefClock(CLOCK_1, true);
cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->setRefFrequency(CLOCK_1, 370E+6);
	\endcode
	\see powerUpRefClock
	*/

	virtual void setRefFrequency(CSC::DMD::CSCClockSelection clock, double frequency) = 0;

	/**
	\brief
	Enable clock output of DDS. Auto enabled during program load
	\par Synopsis: cscTester->MultiWave()->Signal()->DDSCtrl()->enableRefClock(CSC::DMD::CSCClockSelection clock, bool enable);
	\param[in]  clock
	\arg CLOCK_1
	\arg CLOCK_2
	\param[in]  enable
	\arg true   - enable clock
	\arg false  - disable clock
	\returns void
	\par Example 
	\code
cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->enableRefClock(CLOCK_1, true);
	\endcode
	*/

	virtual void enableRefClock(CSC::DMD::CSCClockSelection clock, bool enable) = 0;

	/**
	\brief
	Power up of onboard DDS chip, Auto enabled during program load
	\par Synopsis: cscTester->MultiWave()->Signal()->DDSCtrl()->powerUpRefClock(CSC::DMD::CSCClockSelection clock, bool enable);
	\param[in]  clock
	\arg CLOCK_1
	\arg CLOCK_2
	\param[in]  enable
	\arg true    - power up
	\arg false   - power down
	\returns void
	\par Example
	\code 
cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->powerUpRefClock(CLOCK_1, true);
cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->setRefFrequency(CLOCK_1, 370E+6);
	\endcode
	\see setRefFrequency
	*/

	virtual void powerUpRefClock(CSC::DMD::CSCClockSelection clock, bool enable) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
	virtual bool getPLLState(CSC::DMD::CSCClockSelection) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
};
#endif
