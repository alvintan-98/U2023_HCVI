#ifndef __CSCTMSINTERFACE_H__
#define __CSCTMSINTERFACE_H__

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
//   $Workfile: CSCTMSInterface.h$
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          December 19th 2005
//
//   Description:   CSCTMSInterface class defines the user API giving access to
//                  the Time Measurement System of the system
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
#include "CSCTMSPerSignalInterface.h"

//  The TMS (Time Measurement System) is inside the DPIN96 instrument controller. Its major
//  functions control the external multiplexers on the CPLD chips, measuring the frequency
//  of an external high comparator signal and measuring the time interval between an event on one high
//  comparator signal and the event on another high comparator signal. 
//  There are two multiplexers that connects the high comparator output from PATE (Planet ATE chip).
//  One is for starting input on the frequency counter and the interval counter. The other one is for stopping 
//  input on the interval counter. 

/**
 The Time Measurement System (TMS) interface class defines the interfaces allowing the user to access TMS APIs. 
 It is a pure abstract interface class which gets exposed and included in the end 
 user's test program to allow access to the TMS APIs.
 */
 
class CSCTMSInterface
{
public:
    virtual ~CSCTMSInterface() {}

    /**
       Retrieves the per signal TMS object with the specified signal name or signal group. 
       \par Synopsis: cscTester->TMS()->Signal(const std::string & signalName)
       \param[in] signalName Specified signal or signal group name
       \n The signal(s) must be mapped to one of the channels of a 'time-measure-capable' instrument.
       \return CSCTMSPerSignalInterface* - returns the pointer for the Per Signal TMS object. 
       \par Example: 
       \code
       CSCTMSPerSignalInterface *tmsSig;
       tmsSig = cscTester->TMS()->Signal("clock");
       tmsSig->clear();
       \endcode
    */
    virtual CSCTMSPerSignalInterface* Signal( const std::string &signalName ) =0;

};
                                          
#endif  //  __CSCTMSINTERFACE_H__
