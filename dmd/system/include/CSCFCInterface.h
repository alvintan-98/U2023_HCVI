#ifndef __CSCFCINTERFACE_H__
#define __CSCFCINTERFACE_H__

//****************************************************************************
//
//   Revision Information:
//
//   $Revision:  $
//   $Date: $
//   $Author: $
//
//****************************************************************************
//
//   $Workfile: CSCFCInterface.h$
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          December 19th 2005
//
//   Description:   CSCFCInterface class defines the user API to
//                  the Frequency Counter part of the Time Measuremrnt System.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------

//
//=============================================================================


/**
 The Frequency Counter (FC) interface class defines the interfaces allowing the user to access 
 the Time Measurement System FC API's. It is a pure abstract interface class which gets 
 exposed and included in the end user's test program to allow access to the FC APIs.
*/
 
class CSCFCInterface
{
public:
    virtual ~CSCFCInterface() {}

    /**
     \brief
     Immediately starts a frequency measurement. (Soft trigger)
     \par Synopsis: void cscTester->TMS()->Signal()->FC()->trigger()
     \return void
     \par Detailed description:
     Instructs the Frequency Counter to start immediately by inducing a soft-trigger. No other arming is necessary.
     \n The establishment of a connection for the 'start' line must be done prior to calling this function.
     \n The function is a non-blocking function, which means it doesn't wait for termination of measurement. 
     For that reason, the status of the frequency counter needs to be observed to ensure proper measurement.
     \n
     \n Note: When the frequency measurement is started, any previous measured result and the overflow bit are cleared.
     \see For detailed example see getMeasData()     
     */
    virtual void trigger( void ) =0;

    /**
     \brief
     Returns the current state of the frequency counter
     \par Synopsis: cscTester->TMS()->Signal()->FC()->getStatus();
     \return unsigned int - may be one or all of the following. Use bitwise and (&) to check each state.
     \arg TMS_BUSY - Indicates that the FC is either armed or making a measurement.
     \arg TMS_MEASURING - Indicates the trigger has occured and a measurement is being made.
     \arg TMS_OVERFLOW - When the FC is no longer busy, this bit is set to one when the last measurement
     had an overflow. 
     \n Note: TMS_OVERFLOW bit is cleared at the start of a frequency measurement.
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStartSignal( "clock" );
     CSCFCInterface * fc = tms->FC();
     fc->setMeasPeriod(0.001); // 1m sec
     cscTester->Seq()->start("myPat");
     fc->trigger();
     while( fc->getStatus() & TMS_BUSY ); // Wait until measurement is done.
     if (fc->getStatus() & TMS_OVERFLOW );
	 cout << "TMS Overflow" << endl;
     } else {
	 fc->getMeasData();
     }

     while (cscTester->Seq()->getRunStatus() == BUSY)
         ; // wait for pattern burst to end
     \endcode
    */
    virtual unsigned int getStatus( void ) =0;

    /**
     \brief
     Returns true if the frequency counter is busy
     \par Synopsis:  cscTester->TMS()->Signal()->FC()->isBusy();
     \return bool - Returns true if the frequency counter is either armed or measuring
     \par Detailed description:
     Calling: if (fc->isBusy()) is equivilent to Calling: if (fc->getStatus() & TMS_BUSY)
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStartSignal( "clock" );
     CSCFCInterface * fc = tms->FC();
     fc->setMeasPeriod(100e-6); // 100 us
     cscTester->Seq()->start("myPat");
     fc->trigger();
     while( fc->isBusy() ); // Wait until measurement is done.
     ...
     \endcode
    */
    virtual bool isBusy( void ) =0;

    /**
     \brief
     Returns true if the frequency counter is making a measurement
     \par Synopsis:  cscTester->TMS()->Signal()->FC()->isMeasuring();
     \return bool - Returns true if the frequency counter is making a measurement
     \par Detailed description:
     Calling: if (fc->isMeasuring()) is equivilent to Calling: if (fc->getStatus() & TMS_MEASURING)
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStartSignal( "clock" );
     CSCFCInterface * fc = tms->FC();
     cscTester->Seq()->start("myPat");
     fc->trigger();
     while( fc->isMeasuring() ); // Wait until measurement is done.
     ...
     \endcode
     */
    virtual bool isMeasuring( void ) =0;
    
    /**
     \brief
     Returns true if the frequency counter overflowed
     \par Synopsis:  cscTester->TMS()->Signal()->FC()->isOverflow()
     \return bool - Returns true if the frequency counter overflowed on the last measurement
     \par Detailed description:
     Check the Overflow bit after the busy bit goes low.
     \n Calling: if (fc->isOverflow()) is equivilent to Calling: if (fc->getStatus() & TMS_OVERFLOW)
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStartSignal( "clock" );
     CSCFCInterface * fc = tms->FC();
     cscTester->Seq()->start("myPat");
     fc->trigger();
     double result;
     while( fc->isBusy() ); // Wait until measurement is done.
     if (!fc->isOverflow()) {
         result = fc->getMeasData();
     } else {
         cout << "TMS Overflow." << endl;

     while (cscTester->Seq()->getRunStatus() == BUSY)
         ; // wait for pattern burst to end
     \endcode
    */
    virtual bool isOverflow( void ) =0;
    

    /**
     \brief 
     Returns the measured frequency.
     \par Synopsis: cscTester->TMS()->Signal()->FC()->getMeasData();
     \return double - the measured frequency in Hertz
     \par Detailed description:
     Returns the measured frequency.
     \n The measured value is only valid after the TMS_BUSY bit goes low.
     \n In the case of an overflow, DBL_MAX is returned, and the getStatus() function returns TMS_OVERFLOW.
     \n If no edges are counted, zero is returned.
     \n The return value is valid until the next frequency measurement starts.
     \par Example
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal("clock");
     tms->clear();
     tms->setStartSignal("clock");
     CSCFCInterface * fc = tms->FC();
     cscTester->Seq()->start("myPat");
     cscUtil()->wait(100.0e-6);
     fc->setMeasPeriod(0.001); // 1m sec
     fc->trigger();
     while( fc->getStatus() & TMS_BUSY )
         ; // Wait until frequency measurement is done.

     double frequency = fc->getMeasData();
     cout << "Frequency of \"clock\" is " << frequency << " Hz." << endl;

     while (cscTester->Seq()->getRunStatus() == BUSY)
         ; // wait for pattern burst to end
     \endcode
     Output: Frequency of "clock" is 100.0e6 Hz.
    */
    virtual double getMeasData( void ) =0;

    /**
     \brief 
     Sets the gate time for the Frequency Counter
     \par Synopsis: cscTester->TMS()->Signal()->FC()->setMeasPeriod(const double period);
     \param [in] period - gate time in seconds
     \arg CONDITION - must be within the specified range
     \arg MIN 40ns
     \arg MAX 42sec
     \arg Resolution - 10ns for the DPIN96
     \return void
     \par Detail Description:
     Sets the length of time to gather transitions (gate time) for the FC measurement,
     essentially setting the time it takes to make the measurement. The larger the value
     the more accurate the frequency measurement.
     \pre Default Condition: 10us
     \see For detailed example see getMeasData()     
    */
    virtual void setMeasPeriod(const double period) =0;

    /**
     \brief
     Returns the programmed gate time value for the Frequency Counter
     \par Synopsis: cscTester->TMS()->Signal()->FC()->getMeasPeriod();
     return double: the programmed gate time for the FC in seconds
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal("clock");
     tms->clear();
     tms->setStartSignal("clock");
     CSCFCInterface * fc = tms->FC();
     cscTester->Seq()->start("myPat");
     cscUtil()->wait(100.0e-6);
     fc->setMeasPeriod(0.001); // 1m sec
     ...
     cout << "Frequency Counter Gate Time: << fc->getMeasPeriod() << " secs." << endl;
     \endcode
     Output: Frequency Counter Gate Time: 1.0e-3 secs.
     \see setMeasePeriod()
    */
    virtual double getMeasPeriod() =0;

};

#endif  //  __CSCFCINTERFACE_H__
