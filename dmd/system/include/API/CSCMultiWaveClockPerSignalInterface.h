/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveClockPerSignalInterface.h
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

#ifndef CSC_MW_CLOCK_PER_SIGNAL_INTERFACE_H
#define CSC_MW_CLOCK_PER_SIGNAL_INTERFACE_H

#include "CscDmdApi.h"

/**
\n CSCMultiWaveClockPerSignalInterface is the abstract class that contains 
the basic clock setup.
/see CSCMultiWaveDDSPerSignalInterface
*/

class CSCMultiWaveClockPerSignalInterface 
{
	public:
            virtual ~CSCMultiWaveClockPerSignalInterface() {}

	/**
	\brief
	Setup master clock divider for individual channels
	\par Synopsis: cscTester->MultiWave()->Signal()->Clock()->setClockDivider(CSC::DMD::CSCClockSelection clock,unsigned int divider);
	\param[in]  clock
	\arg CLOCK_1
	\arg CLOCK_2
	\param[in] divider
	\arg CONDITION divider ration
	\arg MIN 1
	\arg MAX 4294967295
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->powerUpRefClock(CLOCK_1,true);
cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->setRefFrequency(CLOCK_1, 370E+6);
cscTester->MultiWave()->Signal("sigA")->Clock()->setClockDivider(CLOCK_1,50);
cscTester->MultiWave()->Signal("sigA")->Clock()->setClockEnable(true);
	\endcode
	\see setClockEnable
	*/

	virtual void setClockDivider(CSC::DMD::CSCClockSelection clock,unsigned int divider) = 0;
	
	/**
	\brief
	Enable clock for individual channels
	\par Synopsis: cscTester->MultiWave()->Signal()->Clock()->setClockEnable(bool enable);
	\param[in]  enable
	\arg true
	\arg false
	\returns void
	\par Example
	\see setClockDivider
	*/

	virtual void setClockEnable(bool enable)  = 0;

	/**
	\brief
	Alternative sample clock setup function, enables and programs DDS frequency (PLL freq/10)
	and setup divider for sample clock
	\par Synopsis: cscTester->MultiWave()->Signal()->Clock()->setClock(CSC::DMD::CSCClockSelection clock,double frequency,unsigned int divider,bool enable);
	\param[in]  clock
	\arg CLOCK_1
	\arg CLOCK_2
	\param[in] frequency
	\arg UNIT Hz
	\arg CONDITION DDS frequency -> x10 = PLL frequency
	\arg MIN 350E+6 * 10
	\arg MAX 385E+6 * 10
	\param[in] divider
	\arg CONDITION divider ration
	\arg MIN 1
	\arg MAX 4294967295
	\param[in]  enable
	\arg true
	\arg false
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("sigA")->Clock()->setClock(CLOCK_1, 370E+6, 50, true);
// equal to:
//
//	cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->powerUpRefClock(CLOCK_1, true);
//	cscTester->MultiWave()->Signal("sigA")->DDSCtrl()->setRefFrequency(CLOCK_1, 370E+6);
//	cscTester->MultiWave()->Signal("sigA")->Clock()->setClockDivider(CLOCK_1, 50);
//	cscTester->MultiWave()->Signal("sigA")->Clock()->setClockEnable(true);
//
//
	\endcode
	\see setClockDivider
	\see setClockEnable
	\see setRefFrequency
	*/

	virtual void setClock(CSC::DMD::CSCClockSelection clock,double frequency,unsigned int divider,bool enable) = 0;

	/**
	\brief
	Alternative sample clock setup function, enables and programs DDS frequency
	and auto setup divider for sample clock
	\par Synopsis: cscTester->MultiWave()->Signal()->Clock()->setClock(CSC::DMD::CSCSignalPath path,double frequency,CSC::DMD::CSCClockSelection clock);
	\param[in]  path
	\arg HIGH_FREQUENCY
	\arg LOW_FREQUENCY
	\param[in]  clock
	\arg CLOCK_1
	\arg CLOCK_2
	\param[in] frequency
	\arg UNIT Hz
	\arg CONDITION DDS frequency -> x10 = PLL frequency
	\arg MIN 350E+6 * 10
	\arg MAX 385E+6 * 10
	\returns void
	\see setClockDivider
	\see setClockEnable
	\see setRefFrequency
	 */

	virtual void setClock(CSC::DMD::CSCSignalPath path,double frequency,CSC::DMD::CSCClockSelection clock) = 0;
};
#endif
