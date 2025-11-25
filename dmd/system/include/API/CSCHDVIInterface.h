//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCHDVIInterface.h $
//
//-------------------------------------------------------------------
//
// CCopyright (C) 2007 Salland Engineering
//
// Version: 1.0
// 
// Date: December 6, 2006 
//
// Author: $N. Colijn 
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_HDVIINTERFACE_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_HDVIINTERFACE_H_HEADER_INCLUDED_BF3ECA24

#include "CSCHDVIPerSignalInterface.h"
#include <string>

using namespace CSC::DMD;

/**
 Description:  
 \n The HDVI interface class defines the interfaces allowing users to access the HDVI API's. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the HDVI API's.
 \n
 \n
 The HDVI is a 4-quadrant VI-Source (VIS) or a Precision Analog Source (PAS) instrument with 72 channels numbered from 0 to 71.
 In VIS mode ganging up to 8 channels is supported. Channel 72 is configured to gang channel 0 and 1, channel 73 is
 configured to gang channel 2 and 3 and so on. This makes the total available channels
 number from 0 to 134. 
 \n - Channels 0..71 are single channels
 \n - Channels 72..107 are ganged channels with 2 channels
 \n - Channels 108..125 are ganged channels with 4 channels
 \n - Channels 126..134 are ganged channels with 8 channels
*/
class CSCHDVIInterface
{
public:
    virtual ~CSCHDVIInterface() {}

#ifndef DOXYGEN_SHOULD_SKIP_THIS 
    /**
        Gets the system wide real time alarm status
        \par Synopsis cscTester->HDVI()->getRealtimeAlarm()
        \return True if any real time alarms are active
        \par Example
        \code
        if ( cscTester->HDVI()->getRealtimeAlarm() )
        {
          cout << "A real time alarm is active!" << endl;
        }
        \endcode
    */
    virtual bool getRealtimeAlarm() = 0;
    
    /**
        Gets the system wide latched alarm status
        \par Synopsis cscTester->HDVI()->getLatchedAlarm()
        \return True if any latched alarms are active
        \par Example
        \code
        if ( cscTester->HDVI()->getLatchedAlarm() )
        {
          cout << "A latched alarm is active!" << endl;
        }
        \endcode
    */
    virtual bool getLatchedAlarm() = 0;
    
    /**
        Resets all alarms
        \par Synopsis cscTester->HDVI()->resetAlarm()
        \return void
        \par Example
        \note Alarms are also cleared during the system SOT and EOT.
        \code
        cscTester->HDVI()->resetAlarm();
        \endcode
    */
    virtual void resetAlarms() = 0;
#endif  
    /**
        Retrieves the per-signal HDVI object with the given signal name.
        \par Synopsis cscTester->HDVI()->Signal(const std::string& name)
        \return CSCHDVIPerSignalInterface* - returns the pointer for the Per Signal HDVI object.
        \param[in] name Specified signal name
        \par Example
        \code
        CSCHDVIPerSignalInterface *hdviSig = cscTester->HDVI()->Signal("SIG00");
        hdviSig->turnOn();

        //or it can be used in combination as follows:
        cscTester->HDVI()->Signal("SIG00")->turnOn();
        \endcode
    */
    virtual CSCHDVIPerSignalInterface* Signal(const std::string &name) = 0;
};

#endif 
