#ifndef __CSCICINTERFACE_H__
#define __CSCICINTERFACE_H__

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
//   $Workfile: CSCICInterface.h$
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Feb 2nd 2006
//
//   Description:   CSCICInterface class defines the user API to
//                  the Interval Counter part of Time Measurement System.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------

//
//=============================================================================

#include "CscDmdApi.h"

/**
 The Interval Counter (IC) interface class defines the interfaces allowing the user to access 
 the Time Measurement Systems's IC API's. It is a pure abstract interface class which gets 
 exposed and included in the end user's test program to allow access to the IC APIs.
*/
 
class CSCICInterface
{
public:
    virtual ~CSCICInterface() {}

    /**
     \brief    
     Immediately starts an interval measurement. (Soft trigger)
     \par Synopsis: cscTester->TMS()->Signal()->IC()->trigger()
     \return void
     \par Detailed description:
     Instructs the Interval counter to start immediately by inducing a soft-trigger. No other arming is ncecssary.
     \n The establishment of a connection for the 'start' and 'stop' lines must be done prior to calling this function.
     \n The function is a non-blocking function, which means it doesn't wait for termination of measurement.
     For that reason, the status of the interval counter needs to be observed to ensure proper measurement.
     \n
     \n  When the interval measurement is started, any previous measured result and the overflow bit are cleard.
     \see For detailed example see getMeasData()     
    */
    virtual void trigger( void ) =0;

    /**
     \brief 
     Returns the current state of the interval counter
     \par Synopsis: cscTester->TMS()->Signal()->IC()->getStatus();
     \return unsigned int - may be one or all of the following. Use bitwise AND (&) to check each state.
     \arg TMS_BUSY - Indicates that the IC is either armed or making a measurement.
     \arg TMS_MEASURING - Indicates the trigger has occured and a measurement is being made.
     \arg TMS_OVERFLOW - When the IC is no longer busy, this bit is set to one if the last measurement
     had an overflow. 
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStartSignal("sigA" );
     tms->setStopSignal( "sigB" );
     CSCICInterface * ic = tms->IC();
     ic->setStartPolarity( POSITIVE );
     ic->setStopPolarity( NEGATIVE );
     cscTester->Seq()->start("myPat");
     ic->trigger();
     while( ic->getStatus() & TMS_BUSY ); // Wait until measurement is done.
     if (ic->getStatus() & TMS_OVERFLOW );
	 cout << "IC Overflow" << endl;
     } else {
	 ic->getMeasData();
     }
     while (cscTester->Seq()->getRunStatus() == BUSY)
        ;
     \endcode
    */
    virtual unsigned int getStatus( void ) =0;

    /**
     \brief
     Returns true if the interval counter is busy.
     \par Synopsis: cscTester->TMS()->Signal()->IC()->isBusy();
     \return bool - Returns true if the interval counter is either armed or measuring.
     \par Detailed description:
     if (ic->isBusy()) is equivilent to calling: if (ic->getStatus() & TMS_BUSY)
     \par Example
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "sigA" );
     tms->clear();
     tms->setStartSignal( "sigA" );
     tms->setStartSignal( "sigB" );
     CSCICInterface * ic = tms->IC();
     cscTester->Seq()->start("myPat");
     ic->trigger();
     while( ic->isBusy() ); // Wait until measurement is done.
     ...
     \endcode
     */
    virtual bool isBusy( void ) =0;

    /**
     \brief
     Returns true if the interval counter is making a measurment
     \par Synopsis: cscTester->TMS()->Signal()->IC()->isMeasuring();
     \return bool - Returns true if the frequency counter is making a measurment
     \par Detailed description:
     Calling: if (ic->isMeasuring()) is equivilent to Calling: if (ic->getStatus() & TMS_MEASURING)
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStartSignal( "clock" );
     CSCICInterface * ic = tms->IC();
     cscTester->Seq()->start("myPat");
     ic->trigger();
     while( ic->isMeasuring() ); // Wait until measurement is done.
     ...
     \endcode
    */
    virtual bool isMeasuring( void ) =0;
    
    /**
     \brief
     Returns true if the interval counter overflowed
     \par Synopsis: cscTester->TMS()->Signal()->IC()->isOverflow();
     \return bool - Returns true if the interval counter overflowed on the last measurement
     \par Detailed description:
     Check the Overflow bit after the busy bit goes low.
     \n Calling: if (ic->isOverflow()) is equivilent to Calling: if (ic->getStatus() & TMS_OVERFLOW)
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "sigA" );
     CSCICInterface * ic = tms->IC();
     tms->clear();
     tms->setStartSignal( "sigA" );
     tms->setStopSignal( "sigB" );
     ic->setStartPolarity( POSITIVE );
     ic->setStopPolarity( NEGATIVE );
     cscTester->Seq()->start("myPat");
     ic->trigger();
     double result;
     while( ic->isBusy() )
         ; // Wait until measurement is done.
     if (!ic->isOverflow()) {
         result = ic->getMeasData();
     } else {
         cout << "Interval counter is overflow." << endl;
     }
     while (cscTester->Seq()->getRunStatus() == BUSY)
        ;
     \endcode
    */
    virtual bool isOverflow( void ) =0;
    

    /**
     \brief
     Returns the measured interval.
     \par Synopsis: cscTester->TMS()->Signal()->IC()->getMeasData();
     \return double - the measured interval in seconds
     \par Detailed description:
     Returns the measured interval from the positive/negative edge of the start signal to
     the positive/negative edge of the stop signal.
     \n The measured value is only valid after the TMS_BUSY bit goes low.
     \n If an overflow state exists, DBL_MAX is returned, and the getStatus() function returns TMS_OVERFLOW.
     \n The return value is valid until the next interval measurement starts.
     \n If the start signal event never occurred, -DBL_MAX is returned
     \n If the stop signal event never occurred, the busy bit stays high and the result is undetermined and there
     may be an overflow. To avoid this condition incorporate a self-timer as shown in the example below.
     \par Example 
     \code
     double timeOut = 10.0; // 10s
     double delay = 10.0e-6; // 10us
     int count = 0

     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "sigA" );
     tms->clear();
     tms->setStartSignal( "sigA" );
     tms->setStopSignal( "sigB" );
     CSCICInterface *ic = tms->IC();
     ic->setStartPolarity( POSITIVE );
     ic->setStopPolarity( NEGATIVE );
     cscTester->Seq()->start( "myPat" );
     ic->trigger();
     while( ic->getStatus() & TMS_BUSY ) { // Wait until interval measurement is done or time out
         cscUtil->wait(delay);
	 if ((delay * count) > timeOut) {
	     cout << "Interval measurement timed out." << endl;
	     tms->clear();
	     break;
	 }
         count++;
     }
     double interval = ic->getMeasData();
     cout << "Interval from \"sigA\" to \"sigB\" is " << interval << " seconds." << endl;

     while (cscTester->Seq()->getRunStatus() == BUSY)
        ;
     \endcode
    */
    virtual double getMeasData( void ) =0;

    /**
     \brief 
     Sets the interval counter trigger polarity of the start signal
     \par Synopsis: cscTester->TMS()->Signal()->IC()->setStartPolarity(CSC::DMD::CSCPolarity polarity);
     \param[in] polarity 
     \arg POSITIVE - low to high transition
     \arg NEGATIVE - high to low transition
     \return void
     \par Detailed description:
     For the interval counter measurement, specifies that the measurement is to be started by a
     negative (high to low) or by a positive (low to high) edge as seen on the start signal.
     \pre Default Condition: POSITIVE
     \see For detailed example see getMeasData()
     \n getStartPolarity()
    */
    virtual void setStartPolarity(const CSC::DMD::CSCPolarity polarity) =0;

    /**
     \brief 
     Sets the interval counter trigger polarity of the stop signal
     \par Synopsis: cscTester->TMS()->Signal()->IC()->setStopPolarity(CSC::DMD::CSCPolarity polarity);
     \param[in] polarity 
     \arg POSITIVE - low to high transition
     \arg NEGATIVE - high to low transition
     \return void
     \par Detailed description:
     For the interval counter measurement, specifies that the measurement is to be terminated by a
     negative (high to low) or by a positive (low to high) edge as seen on the stop signal.
     \pre Default Condition: POSITIVE
     \see For detailed example see getMeasData()
     \n getStopPolarity()
     */
    virtual void setStopPolarity(const CSC::DMD::CSCPolarity polarity) =0;

    /**
     \brief 
     Returns whether the POSITIVE or NEGATIVE edge has been specified by setStartPolarity().
     \par Synopsis: cscTester->TMS()->Signal()->IC()->getStartPolarity();
     \return CSC::DMD::CSCPolarity - Enum:
     \arg POSITIVE low to high transition
     \arg NEGATIVE high to low transition
     \pre Default Condition: if setStartPolarity() was not called, returns POSITIVE
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "sigA" );
     CSCICInterface *ic = tms->IC();
     tms->clear();
     ...
     ic->setStartPolarity( NEGATIVE )
     if (ic->getStartPolarity() == POSITIVE)
         cout << "Start Polarity = Positive" << endl;
     else
              cout << "Start Polarity = Negative" << endl;
     \endcode
     Output: Start Polarity = Negative
     \see setStartPolarity()
     */
    virtual CSC::DMD::CSCPolarity getStartPolarity( void ) =0;
  
   
    /**
     Returns whether the POSITIVE or NEGATIVE edge has been specified by setStopPolarity().
     \par Synopsis: cscTester->TMS()->Signal()->IC()->getStopPolarity();
     \return CSC::DMD::CSCPolarity - Enum:
     \arg POSITIVE low to high transition
     \arg NEGATIVE high to low transition
     \pre Default Condition: if setStopPolarity() was not called, returns POSITIVE
     \par Example 
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "sigA" );
     CSCICInterface *ic = tms->IC();
     tms->clear();
     ...
     ic->setStopPolarity( NEGATIVE )
     if (ic->getStopPolarity() == POSITIVE)
         cout << "Stop Polarity = Positive" << endl;
     else
              cout << "Stop Polarity = Negative" << endl;
     \endcode
     Output: Stop Polarity = Negative
     \see setStopPolarity()
    */
    virtual CSC::DMD::CSCPolarity getStopPolarity( void ) =0;


};

#endif  //  __CSCICINTERFACE_H__
