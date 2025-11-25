#ifndef __CSCTMSPERSIGNALINTERFACE_H__
#define __CSCTMSPERSIGNALINTERFACE_H__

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
//   $Workfile: CSCTMSPerSignalInterface.h$
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          December 19th 2005
//
//   Description:   CSCTMSPerSignalInterface class defines the user API to
//                  the Time Measuremrnt System of the system
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------

//
//=============================================================================

#include <string>
#include "CSCFCInterface.h"
#include "CSCICInterface.h"

/**
 Description:
 \n CSCTMSPerSignalInterface is the abstract class with which the user can 
 access the Time Measurement System (TMS) information represented in the test program.
 This class documents the contract between the user and the system for TMS access.
 \n
 \n The TMS can be used for both frequency and interval time measurements.
 */
 
class CSCTMSPerSignalInterface
{
public:
    virtual ~CSCTMSPerSignalInterface() {}

    /**
      \brief
      Resets the trigger routing matrix
      \par Synopsis: cscTester->TMS()->Signal()->clear()
      \return void
      \par Detailed description:
      Disassociates a multiplexer from the trigger routing matrix.  
      All the multiplexer resources on the instrument are released and made ready 
      to be assigned to another signal. 
      \n
      \n Note: For the DPIN96, there is only one TMS multiplexer. Therefore, to guarantee the proper 
      setup of the multiplexer, this function must be called at least once before 
      setStartSignal() and/or setStopSignal() API's are called.
      \see For detailed example see IC()
      \n setStartSignal()
      \n setStopSignal()
     */
    virtual void clear( void ) =0;

    /**
     \brief
     Associates the start input of a TMS multiplexer to a signal
     \par Synopsis: cscTester->TMS()->Signal()->setStartSignal(const std::string & signalName)
     \param[in] signalName Name of signal to be used for start signal of the TMS
     \n If a signal group is specified, the start signal is set to the first signal in the group.
     \return void
     \par Detailed description:
     Instructs the trigger routing matrix to establish a connection between the 'Start' line and
     the channel determined by the specified signal name.
     \n If no multiplexer is available for use, then an error exception 
     will be thrown. For DPIN96, there is only one multiplexer connection to the start input of
     the TMS. If this API is called more than once, an exception will be thrown
     unless the clear() function is performed before each call.
     \par Exceptions:
        1) Currently, the signal name specified by TMS()->Signal() and the signal name
        passed into this function must resolve to the same instrument. Otherwise an error
        exception will be thrown with a message similar to:
        \n "Only local channel is allowed: Resource "Dpin96_N" specified in TMS()->Signal() should
        be the same as signal "sigA".
        \n 2) When no multiplexer is avilable an error exception will be thrown with a
        message similar to:
	\n"No more multiplexer available: Max 1 multiplexer(s) on start signal and 1 for 
        stop signal can be used on the specified resource "Dpin96_X".
	\n 3) When there is no active site, a warning message "No active site" is shown and
        the function returns immediately without doing anything.
     \see For detailed example see FC()
     \n clear()
     \n getStartSignal()
    */
    virtual void setStartSignal( const std::string & signalName ) =0;
    
    /**
     \brief
     Returns the current start signal assigned to the TMS
     \par Synopsis: cscTester->TMS()->Signal()->getStartSignal()
     \return std::string - returns the name of the signal assigned as the TMS start signal.
     \par Detailed description:
     Re-constructs the signal name by reading back the channel number of the multiplexer used for the start signal.
     For that reason, the same signal name may not be returned every time for a channel that is shared among multiple signals.
     \par Exceptions:
     If this function is called before the invocation of clear(), an empty signal name ("") is returned.
     \n If this function is called before the invocation of setStartSignal(), an empty signal name ("") is returned.
     \par Example: 
     \code
     ...
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStartSignal( "clock" );
     ...
     cout << "TMS Start Signal: " << tms->getStartSignal() << endl;
     \endcode
     Output: TMS Start Signal: clock
     \see setStartSignal()
     \n clear()
    */
    virtual std::string getStartSignal( void ) =0;
    
    /**
     \brief
     Retrieves the Frequency Counter API object
     \par Synopsis: cscTester->TMS()->Signal()->FC()
     \return CSCFCInterface* - Returns a pointer to the API object containing the Frequency Counter functions of the TMS
     \par Example:
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal("clock");
     tms->clear();
     tms->setStartSignal("clock");
     CSCFCInterface * fc = tms->FC();
     cscTester->Seq()->start("myPat");
     cscUtil()->wait(100.0e-6);
     fc->trigger();
     while( fc->getStatus() & TMS_BUSY ); // Wait until frequency measurement is done.
     double frequency = fc->getMeasData();
     cout << "Frequency of \"clock\" is " << frequency << " Hz." << endl;
     \endcode
     Output: Frequency of "clock" is 100.0e6 Hz.
    */
    virtual CSCFCInterface* FC( void ) =0;

    /**
     
     \brief
     For the Interval Counter, associates the stop input of a TMS multiplexer to a signal
     \par Synopsis: cscTester->TMS()->Signal()->setStopSignal(const std::string & signalName)
     \param[in] signalName Name of signal to be used for stop signal of the TMS
     \n If a signal group is specified, the stop signal is set to the first signal in the group.
     \return void
     \par Detailed description:
     Instructs the trigger routing matrix to establish a connection between the 'Stop' line and
     the channel determined by the specified signal name.
     \n If no multiplexer is available for use, then an error exception will
     be thrown. For the DPIN96, there is only one multiplexer connection to the stop input of 
     theTMS. If this API is called more than once, an exception will be thrown
     unless the clear() is called first.
     \par Restrictions:
        1) Currently, the signal name specified by TMS()->Signal() and the signal name
        passed into this function must resolve to the same instrument. Otherwise an error
        exception will be thrown with a message similar to:
        \n "Only local channel is allowed: Resource "Dpin96_N" specified in TMS()->Signal() should
        be the same as signal "sigA".
        \n 2) When no multiplexer is avilable an error exception will be thrown with a
        message similar to:
	\n"No more multiplexer available: Max 1 multiplexer(s) on start signal and 1 for 
        stop signal can be used on the specified resource "Dpin96_X".
	\n 3) When there is no active site, a warning message "No active site" is shown and
        the function returns immediately without doing anything.
     \see For detailed example see IC()
     \n clear()
     \n getStopSignal()
    */
    virtual void setStopSignal( const std::string & signalName ) =0;
    
    /**
     \brief
     Returns the current stop signal assigned to the TMS
     \par Synopsis: cscTester->TMS()->Signal()->getStopSignal()
     \return std::string - returns the name of the signal assigned as the TMS stop signal.
     \par Detailed description:
     Re-constructs the signal name by reading back the channel number of the multiplexer used for the stop signal.
     For that reason, the same signal name may not be returned every time for a channel that is shared among multiple signals.
     \par Exceptions:
     If this function is called before the invocation of clear(), an empty signal name ("") is returned.
     \n If this function is called before the invocation of setStopSignal(), an empty signal name ("") is returned.
     \par Example: 
     \code
     ...
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "clock" );
     tms->clear();
     tms->setStopSignal( "trigA" );
     ...
     cout << "TMS Stop Signal: " << tms->getStopSignal() << endl;
     \endcode
     Output: TMS Stop Signal: trigA
     \see setStopSignal()
     \n clear()
     */
    virtual std::string getStopSignal( void ) =0;


    /**
     \brief
     Retrieves the Interval Counter API object
     \par Synopsis: cscTester->TMS()->Signal()->IC();
     \return CSCICInterface* - Returns a pointer to the API object containing the Interval Counter functions of the TMS
     \par Example:
     \code
     CSCTMSPerSignalInterface * tms = cscTester->TMS()->Signal( "sigA" );
     tms->clear();
     CSCICInterface *ic = tms->IC();
     tms->setStartSignal( "sigA" );
     tms->setStopSignal( "sigB" );
     ic->setStartPolarity( POSITIVE );
     ic->setStopPolarity( NEGATIVE );
     cscTester->Seq()->start( "myPat" );
     ic->trigger();
     double timeOut = 10.0; // 10s
     double delay = 10.0e-6; // 10us
     int count = 0
     while( ic->getStatus() & TMS_BUSY ) { // Wait until interval measurement is done or time out
         cscUtil->wait(delay);
	 if ((delay * count) > timeOut) {
             cout << "Interval measurement timed out." << endl;
	     break;
	 }
         count++;
     }
     double interval = ic->getMeasData();
     cout << "Interval from \"sigA\" to \"sigB\" is " << interval << " seconds." << endl;
     \endcode
     Output: Interval from "sigA" to "sigB" is 15.0e-9 seconds.
    */
    virtual CSCICInterface* IC( void ) =0;


};

#endif  //  __CSCTMSPERSIGNALINTERFACE_H__
