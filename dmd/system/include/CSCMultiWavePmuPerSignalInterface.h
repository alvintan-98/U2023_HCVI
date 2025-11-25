/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWavePmuPerSignalInterface.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-11-05 19:05:40 +0100 (Mon, 05 Nov 2007) $
\version    1.0
\par        $Revision: 3013 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_PMU_PER_SIGNAL_INTERFACE_H
#define CSC_MW_PMU_PER_SIGNAL_INTERFACE_H

#include "CscDmdApi.h"

#include <values.h>

/**
\n CSCMultiWavePmuPerSignalInterface is the abstract class that contains the setup and measurement functions 
for the per channel PMU functionality.
Each MultiWave board contains 8 PMU circuits. The PMU is shared between the
positive and negative channel inputs and outputs.
*/

class CSCMultiWavePmuPerSignalInterface
{
	public:
            virtual ~CSCMultiWavePmuPerSignalInterface() {}

	/**
	\brief
	Setup the PMU operation mode
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setForceMode(const CSC::DMD::CSCForceMode mode);
	\param[in]  mode
	\arg VFVM force voltage and measure voltage
	\arg VFIM force voltage and measure current
	\arg IFVM force current and measure voltage
	\arg IFIM force current and measure current
	\returns void
	\par Example
	\code
cscTester->MultiWave()->Signal("sigA")->PMU()->setVForce(0.0,15.0);            // set vforce
cscTester->MultiWave()->Signal("sigA")->PMU()->setIForce(0.0, 25.0E-3 );       // set iforce
cscTester->MultiWave()->Signal("sigA")->PMU()->setForceMode(VFVM);             // force voltage, measure voltage
cscTester->MultiWave()->Signal("sigA")->PMU()->setMultiple( 100 );             // 100 times
cscTester->MultiWave()->Signal("sigA")->PMU()->setVClampPositive(14.0) ;       // clamps
cscTester->MultiWave()->Signal("sigA")->PMU()->setVClampNegative(- 4.0) ;
cscTester->MultiWave()->Signal("sigA")->PMU()->setVMeasRange(14.0);            // set voltage measure range

// ....

cscTester->MultiWave()->Signal("sigA")->PMU()->turnOn();                       // turn on
cscTester->MultiWave()->Signal("sigA")->PMU()->trigger();                      // start measure

double meas1 = cscTester->MultiWave()->Signal("sigA")->PMU()->getMeasValueV(); // get measured voltage

// ....

cscTester->MultiWave()->Signal("sigA")->PMU()->turnOff();                      // turn off

// ....

// Force Current, Meas Voltage
cscTester->MultiWave()->Signal("sigA")->PMU()->setVForce(0.0,15.0);            // set vforce
cscTester->MultiWave()->Signal("sigA")->PMU()->setIForce(10.0E-6, 20.0E-3 );   // set iforce
cscTester->MultiWave()->Signal("sigA")->PMU()->setForceMode(IFVM);             // force current, measure voltage
cscTester->MultiWave()->Signal("sigA")->PMU()->setMultiple( 100 );             // 100 times
cscTester->MultiWave()->Signal("sigA")->PMU()->setVClampPositive(14.0) ;       // clamps
cscTester->MultiWave()->Signal("sigA")->PMU()->setVClampNegative(- 4.0) ;
cscTester->MultiWave()->Signal("sigA")->PMU()->setVMeasRange(14.0);            // set voltage measure range
cscTester->MultiWave()->Signal("sigA")->PMU()->linkFS(true);                   // link fs

// ....

cscTester->MultiWave()->Signal("sigA")->PMU()->turnOn();                       // turn on
cscTester->MultiWave()->Signal("sigA")->PMU()->trigger();                      // start measure

double meas2 = cscTester->MultiWave()->Signal("sigA")->PMU()->getMeasValueV(); // get measured voltage

// ....

cscTester->MultiWave()->Signal("sigA")->PMU()->turnOff();                      // turn off
	\endcode
	\see getForceMode
	*/

	virtual void setForceMode(const CSC::DMD::CSCForceMode mode) = 0;

	/**
	\brief
	Return the PMU operation mode
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getForceMode();
	\returns  CSC::DMD::CSCForceMode   
	\arg VFVM force voltage and measure voltage
	\arg VFIM force voltage and measure current
	\arg IFVM force current and measure voltage
	\arg IFIM force current and measure current
	\see setForceMode
	*/

	virtual CSC::DMD::CSCForceMode getForceMode() = 0;

	/**
	\brief
	Set PMU force voltage
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setVForce(double voltage, double range);
	\param[in] voltage
	\arg CONDITION  force voltage settings, must be within the specified range
	\arg UNIT volts
	\arg MIN -4.0
	\arg MAX 14.0
	\param[in]  range
	\arg CONDITION  only 1 force range exists, use same value as force setting, must be within the specified range
	\arg UNIT volts
	\arg MIN -4.0
	\arg MAX 14.0
	\returns void
	\see setForceMode
	\see getVForce
	*/

	virtual void setVForce(double voltage, double range) = 0;

	/**
	\brief
	Set PMU force current
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setIForce(double current, double range);
	\param[in]  current
	\arg CONDITION force current, not to exceed actual range setting
	\arg UNIT amps
	\arg MIN -25mA
	\arg MAX 25 mA 
	\param[in] range
	\arg UNIT amps
	\arg CONDITION set 2uA range
	\arg range <= 2 uA
	\arg CONDITION set 20uA range
	\arg 2 uA < range <= 20 uA
	\arg CONDITION set 200uA range
	\arg 20 uA < range <= 200 uA
	\arg CONDITION set 2mA range
	\arg 200 uA < range <= 2 mA
	\arg CONDITION set 25mA range
	\arg range > 2mA
	\returns void
	\see setForceMode
	\see getIForce
	*/

	virtual void setIForce(double current, double range) = 0;

	/**
	\brief
	Set number of single measurements done on each PMU trigger. The measurement
	result is the average value over all single measurements. The internal PMU sample
	rate is 100 kHz
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setMultiple(unsigned int count);
	\param[in]  count
	\arg MIN 0
	\arg MAX 65535
	\returns void
	\see setForceMode
	\see getMultiple
	*/

	virtual void setMultiple(unsigned int count) = 0;

	/**
	\brief
	Set positive voltage clamp. Notice: Negative value not to exceed positive clamp
	value.
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setVClampPositive(double clamp);
	\param[in] clamp positive voltage clamp
	\arg UNIT volts
	\arg MIN 0V
	\arg MAX 15V
	\returns void
	\see setForceMode
	\see getVClampNegative
	*/

	virtual void setVClampPositive(double clamp) = 0;

	/**
	\brief
	Set negative voltage clamp. Notice: Negative value not to exceed positive clamp
	value.
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setVClampNegative(double clamp);
	\param[in] clamp negative voltage clamp
	\arg UNIT volts
	\arg MIN -5V
	\arg MAX 0V
	\returns void
	\see setForceMode
	\see getVClampNegative
	*/

	virtual void setVClampNegative(double clamp) = 0;

	/**
	\brief
	open/close internal PMU Force/Sense Link
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->linkFS(bool linkIt);
	\param[in]  linkIt
	\arg true close internal PMU Force/Sense Link
	\arg false open internal PMU Force/Sense/Link
	\returns void
	\see setForceMode
	\see islinkFS
	*/

	virtual void linkFS(bool linkIt) = 0;

	/**
	\brief
	Start PMU measurement
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->trigger();
	\returns void
	\see setForceMode
	*/

	virtual void trigger() = 0;

	/**
	\brief
	Enable PMU circuit
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->turnOn();
	\returns void
	\see setForceMode
	\see isTurnOn
	*/

	virtual void turnOn() = 0;

	/**
	\brief
	Disable PMU circuit
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->turnOn();
	\returns void
	\see setForceMode
	\see isTurnOn
	*/

	virtual void turnOff() = 0;

	/**
	\brief
	Returns voltage measurement value
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getMeasValueV();
	\returns voltage measurement value
	\arg UNIT volts
	\see setForceMode
	*/

	virtual double getMeasValueV() = 0;

	/**
	\brief
	Returns current measurement value
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getMeasValueI();
	\returns current measurement value
	\arg UNIT amps
	*/

	virtual double getMeasValueI() = 0;

	/**
	\brief
	Returns voltage force
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getVForce();
	\returns voltage force
	\arg UNIT volts
	\see setVForce
	*/

	virtual double getVForce() = 0;

	/**
	\brief
	Returns voltage range
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getVRange();
	\returns voltage range
	\arg UNIT volts
	\see setVForce
	*/

	virtual double getVRange() = 0;

	/**
	\brief
	Returns current force
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getIForce();
	\returns current force
	\arg UNIT amps
	\see setIForce
	*/

	virtual double getIForce() = 0;

	/**
	\brief
	Returns current range
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getIRange();
	\returns current range
	\arg UNIT amps
	\see setIForce
	*/

	virtual double getIRange() = 0;

	/**
	\brief
	Returns positive voltage clamp
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getVClampPositive();
	\returns positive voltage clamp
	\arg UNIT volts
	\see setVClampPositive
	*/

	virtual double getVClampPositive() = 0;

	/**
	\brief
	Returns negative voltage clamp
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getVClampNegative();
	\returns negative voltage clamp
	\arg UNIT volts
	\see setVClampNegative
	*/

	virtual double getVClampNegative() = 0;

	/**
	\brief
	alternative: setExpectedVoltage(double range)
	Set voltage measurement range
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setVMeasRange(double range);
	\param[in] range
	\arg UNIT volts
	\arg CONDITION measurement range
	\arg UNIT volts
	\arg MIN -4V
	\arg MAX 14V
	\returns void
	\see setForceMode
	\see getVMeasRange
	*/

	virtual void setVMeasRange(double range) = 0;

	/**
	\brief
	alternative: setExpectedCurrent(double range)
	Set current measurement range
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->setIMeasRange(double range);
	\param[in] range
	\arg UNIT amps
	\arg CONDITION 2uA range
	\arg range <= 2 uA
	\arg CONDITION 20uA range
	\arg 2 uA < range <= 20 uA
	\arg CONDITION 200uA range
	\arg 20 uA < range <= 200 uA
	\arg CONDITION 2mA range
	\arg 200 uA < range <= 2 mA
	\arg CONDITION 25mA range
	\arg range > 2mA
	\returns void
	\see setForceMode
	\see getIMeasRange
	*/

	virtual void setIMeasRange(double range) = 0;

	/**
	\see setVMeasRange
	*/

	virtual void setExpectedVoltage(double p) = 0;

	/**
	\see setIMeasRange
	*/

	virtual void setExpectedCurrent(double range) = 0;

	/**
	\brief
	Returns true if PMU is turned on
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->isTurnOn();
	\returns true if PMU is turned on
	\see turnOn
	\see turnOff
	*/

	virtual bool isTurnOn() = 0;

	/**
	\brief
	Returns true if force/sense is linked
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->islinkFS();
	\returns true if force/sense is linked
	\see linkFS
	*/

	virtual bool islinkFS() = 0;

	/**
	\brief
	Returns voltage measure range
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getVMeasRange();
	\returns voltage measure range
	\arg UNIT volts
	\see setVMeasRange
	*/

	virtual double getVMeasRange() = 0;

	/**
	\brief
	Returns current measure range
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getIMeasRange();
	\returns current measure range
	\arg UNIT amps
	\see setIMeasRange
	*/

	virtual double getIMeasRange() = 0;

	/**
	\brief
	Returns the number of single measurements done on each PMU trigger.
	\par Synopsis: cscTester->MultiWave()->Signal()->PMU()->getMultiple();
	\returns number of single measurements
	\see setMultiple
	*/

	virtual unsigned int getMultiple() = 0;
};

#endif

