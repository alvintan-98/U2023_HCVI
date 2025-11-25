// Container class for the delay and time bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{
    /** @file
    @brief Defines @ref TIMEAPIs "TIME.*" built-in time functions */
    /** @brief Class for @ref TIMEAPIs "TIME.*" built-in time functions */
    class UTL_TIME
    {
    public:
        UTL_TIME();
        ~UTL_TIME();

        /** @defgroup TIMEAPIs Time
        @{
        @ingroup BIFS
        @par Overview
                
        These services allow the user to queue named delays and subsequently wait 
        for their expiration. An immediate wait service is provided as well.
        Some of these services also interact in cooperation with the 
        @ref DriverDelays "Driver Time Delays".
        */
        /**
        @par Synopsis
        
        - TIME.QueueDelay (Name, Delay);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS }
             @cell{ I }
             @cell{ The name of a delay }
          @endrow
          @startrow
             @cell{ FloatS }
             @cell{ I }
             @cell{ A delay in seconds }
          @endrow
        @endtable
         
        @par Description
                  
        This statement queues a named user delay. The Wait()
        statement can be used to wait for the delay to expire.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ A named delay to wait for }
          @endrow
          @startrow
             @cell{ Delay }
             @cell{ A delay in seconds. An error will be reported if a negative value is passed.  }
          @endrow
        @endtable
        @par Errors
                  
        - ERR_PARAMETER_OUT_OF_RANGE - An invalid delay value has been passed.
                  
        @par Examples
                  
        @code
TIME.QueueDelay("MyPowerUpSettlingDelay", 1msec);
        @endcode
                
        @par See also
                
        - Wait() - Waits for a named delay to expire.
        - WaitForAllDelays() - Waits for all queued delays to expire.
        - @ref DriverDelays "Driver Time Delays"
        */
        static void            QueueDelay (const StringS& Name, const FloatS& Delay);
        
        /**
        @par Synopsis
        
        - TIME.Wait(DelayName);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS }
             @cell{ I }
             @cell{ The name of a delay }
          @endrow
        @endtable
        @newline
         
        @par Description
                  
        This statement waits for the queued user delay of the given name
        to expire.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ DelayName }
             @cell{ A named delay to wait for. If the specified delay has not been posted or has expired\, the statement will return immediately. }
          @endrow
        @endtable
                  
        @par Errors
                  
        - ERR_PARAMETER_OUT_OF_RANGE - An invalid delay value has been
        passed.
                  
        @par Examples
                  
        @code
// Wait for concurrent named delays:
TIME.QueueDelay("MyPowerUpSettlingDelay", 10msec);
...
TIME.QueueDelay("MyPowerUpSettlingDelay", 1msec);
...
TIME.Wait("MyPowerUpSettlingDelay");

// Wait immediately:
TIME.Wait(10msec);
        @endcode
                
        @par See also
                
        - QueueDelay() - Queues a named delay.
        - WaitForAllDelays() - Waits for all posted delays to expire.
        */
        static void            Wait (const StringS& DelayName);
        /**
        @par Synopsis
        
        - TIME.Wait(Delay);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS }
             @cell{ I }
             @cell{ A delay in seconds }
          @endrow
        @endtable
         
        @par Description
                  
        This statement waits for a delay specified by value to
        expire. All queued system delays (see @ref DriverDelays "Driver Time Delays")
        will be waited for before this delay is executed. Note that any 
        named user delays will not be waited for in this process.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Delay }
             @cell{ A delay in seconds. An error will be reported if a negative value is passed.  }
          @endrow
        @endtable
        @par Errors
                  
        - ERR_PARAMETER_OUT_OF_RANGE - An invalid delay value has been
        passed.
                  
        @par Examples
                  
        @code
// Wait for concurrent named delays:
TIME.QueueDelay("MyPowerUpSettlingDelay", 10msec);
...
TIME.QueueDelay("MyPowerUpSettlingDelay", 1msec);
...
TIME.Wait("MyPowerUpSettlingDelay");

// Wait immediately:
TIME.Wait(10msec);
        @endcode
                
        @par See also
                
        - QueueDelay() - Queues a pin- or name-based delay.
        - WaitForAllDelays() - Waits for all posted delays to expire.
        - @ref DriverDelays "Driver Time Delays"
        */
        static void            Wait (const FloatS& Delay);
        
        /**
        @par Synopsis
        
        - TIME.WaitForAllDelays ();
         
        @par Description
                
        This statement waits for all queued system and named user delays
        to expire.
                
        @par Errors
                
        None
        @par Examples
                
        @code
TIME.QueueDelay("MyPowerUpSettlingDelay", 1msec);
...
TIME.QueueDelay("MySetupSettlingDelay",10msec);
...
TIME.WaitForAllDelays();
        @endcode
                
        @par See also
                
        - QueueDelay() - Queues a named delay.
        - Wait() - Waits for a specified delay to expire.
        - @ref DriverDelays "Driver Time Delays"
        */
        static void            WaitForAllDelays ();
                

        /**
        @anchor DisableSystemDelays
        @par Synopsis
        
        - TIME.DisableSystemDelays ();
         
        @par Description
                
        This statement prevents the instrument setup statements from
        queuing system settling delays (see @ref DriverDelays "Driver Time Delays").
        In that case the user is in full control and
        can manage the system settling delays along with the DUT settling ones. Using
        this statement is strongly discouraged, because it will affect the program compatibility.
        The system delays are enabled by default.
                
        @par Errors
        
        None
        
        @par Examples
        
        @code
TIME.DisableSystemDelays();
        @endcode
                
        @par See also
                
        - @ref DriverDelays "Driver Time Delays"
        - EnableSystemDelays() - Enables the system delays.
        */
        static void            DisableSystemDelays ();
        /**
        @anchor EnableSystemDelays
        @par Synopsis
        
        - TIME.EnableSystemDelays ();
         
        @par Description
                
        This statement enables the instrument setup statements to queue
        system settling delays (see @ref DriverDelays "Driver Time Delays"). 
        These are typical delays that are being waited to
        expire in action statements (measure, start, etc.) and before immediate user
        delays specified with the Wait() command. The system delays help
        write compatible programs by letting the user code only DUT settling delays. 
        The system delays are enabled by default.
                
        @par Errors
        
        None
        
        @par Examples
        
        @code
TIME.EnableSystemDelays();
        @endcode
                
        @par See also
                
        - @ref DriverDelays "Driver Time Delays"
        - DisableSystemDelays() - Disables the system delays.
        */
        static void            EnableSystemDelays ();

        /**
        @anchor GetSystemDelaysState
        @par Synopsis
        
        - BoolS State = TIME.GetSystemDelaysState ();

        @starttable
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ BoolS&amp;  }
             @cell{ O }
             @cell{ The state of SystemDelays\, true if delays are enabled }
          @endrow
        @endtable
         
        @par Description
                  
        @par Description
                
        This statement returns the enabled/disabled state of SystemDelays.
                   
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The state of SystemDelays\, true if delays are enabled }
          @endrow
        @endtable
         
                
        @par Errors
        
        None
        
        @par Examples
        
        @code
BoolS state = TIME.GetSystemDelaysState();
        @endcode
                
        @par See also
                
        - @ref DriverDelays "Driver Time Delays"
        - DisableSystemDelays() - Disables the system delays.
        - EnableSystemDelays() - Enables the system delays.
        */
        static BoolS          GetSystemDelaysState ();


        /**
        @par Synopsis
        
        - TIME.GetDate (Month, Day, Year);
        
        @starttable
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ UnsignedS&amp; Month }
             @cell{ O }
             @cell{ An unsigned integer indicating the current month }
          @endrow
          @startrow
             @cell{ UnsignedS&amp; Day }
             @cell{ O }
             @cell{ An unsigned integer indicating the current day }
          @endrow
          @startrow
             @cell{ UnsignedS&amp; Year }
             @cell{ O }
             @cell{ An unsigned integer indicating the current year }
          @endrow
        @endtable
         
        @par Description
                  
        This statement returns the current month, day, and year as
        unsigned integers.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Month }
             @cell{ A variable to hold the month of the year (1..12) }
          @endrow
          @startrow
             @cell{ Day }
             @cell{ A variable to hold the day of the year (1..31) }
          @endrow
          @startrow
             @cell{ Year }
             @cell{ A variable to hold the year (e.g. 2007) }
          @endrow
        @endtable
                  
        @par Errors
                  
        None
                  
        @par Examples
                  
        @code
UnsignedS Month, Day, Year;
TIME.GetDate(Month, Day, Year);
        @endcode
                
        @par See also
                
        - GetTime() - Returns the current time.
        */
        static void            GetDate (UnsignedSRef Month, UnsignedSRef Day, UnsignedSRef Year );
        /**
        @par Synopsis
        
        - TIME.GetTime (Hour, Minute, Second);
        
        @starttable
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ UnsignedS&amp; Hour }
             @cell{ O }
             @cell{ An unsigned integer indicating the current hour }
          @endrow
          @startrow
             @cell{ UnsignedS&amp; Minute }
             @cell{ O }
             @cell{ An unsigned integer indicating the current minute }
          @endrow
          @startrow
             @cell{ UnsignedS&amp; Second }
             @cell{ O }
             @cell{ An unsigned integer indicating the current second }
          @endrow
        @endtable
         
        @par Description
                  
        This statement returns the current hour, minute, and second as
        unsigned integers.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Hour }
             @cell{ A variable to hold the current hour (0..23) }
          @endrow
          @startrow
             @cell{ Minute }
             @cell{ A variable to hold the current minute (0..59) }
          @endrow
          @startrow
             @cell{ Second }
             @cell{ A variable to hold the current second (0..59) }
          @endrow
        @endtable
                  
        @par Errors
                  
        None
                  
        @par Examples
                  
        @code
UnsignedS Hour, Minute, Second;
TIME.GetTime(Hour, Minute, Second);
        @endcode
                
        @par See also
                
        - GetDate() - Returns the current date.
        */
        static void            GetTime (UnsignedSRef Hour, UnsignedSRef Minute, UnsignedSRef Second );
                
        /**
        @par Synopsis
        
        - TIME.StartTimer();
         
        @par Description
                
        This statement starts a high-resolution timer for the purpose of
        time measurements. The GetTimer() and StopTimer() routines
        can be used to obtain the elapsed time in seconds since the last StartTimer()
        call. StopTimer() also stops the timer.
                
        @par Errors
                
        None
        @par Examples
        
        @code
TIME.StartTimer();
...
FloatS ElapsedTime = TIME.StopTimer();
        @endcode
                
        @par See also
                
        - GetTimer() - Returns the current timer value.
        - StopTimer() - Stops the timer and returns the current timer value.
        */
         static void            StartTimer ();
        /**
        @par Synopsis
        
        - Time = TIME.GetTimer ();
        
        @starttable
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ FloatS&amp;  }
             @cell{ O }
             @cell{ The elapsed time in seconds }
          @endrow
        @endtable
         
        @par Description
                  
        This statement returns the elapsed time in seconds since the
        last call to StartTimer().
                   
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The elapsed time in seconds }
          @endrow
        @endtable
                  
        @par Errors
                  
        None
                  
        @par Examples
                  
        @code
TIME.StartTimer();
...
FloatS ElapsedTime1 = TIME.GetTimer();
...
FloatS ElapsedTime2 = TIME.GetTimer();
        @endcode
                
        @par See also
                
        - StartTimer() - Starts the timer.
        - StopTimer() - Stops the timer and returns the current timer value.
        */
         static FloatS          GetTimer ();
        /**
        @par Synopsis
        
        - Time = TIME.StopTimer ();
        
        @starttable
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ FloatS&amp;  }
             @cell{ O }
             @cell{ The elapsed time in seconds }
          @endrow
        @endtable
         
        @par Description
                  
        This statement stops the timer and returns the elapsed time in
        seconds since the last call to StartTimer(). 
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The elapsed time in seconds }
          @endrow
        @endtable
                  
        @par Errors
                  
        None
                  
        @par Examples
                  
        @code
TIME.StartTimer();
...
FloatS ElapsedTime = TIME.StopTimer();
        @endcode
                
        @par See also
                
        - StartTimer() - Starts the timer.
        - GetTimer() - Returns the current timer value.
        */
         static FloatS          StopTimer ();
        
        /**
        @par Synopsis
        
        - TIME.ProfilerMarker (Comment);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS  }
             @cell{ I }
             @cell{ A comment to associate with the profiler marker }
          @endrow
        @endtable
         
        @par Description
                  
        This statement creates a profiler event, i.e. a time stamp is 
        logged for this execution point. 
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Comment }
             @cell{ A textual comment to indicate this execution point in the profiler output }
          @endrow
        @endtable
                  
        @par Errors
                  
        None
                  
        @par Examples
                  
        @code
TIME.ProfilerMarker("Start of interpolation");
        @endcode
                
        @par See also
                
        - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_OperatorTool">Operator Tool</a> 
          help on the Profiler
        */
        static void            ProfilerMarker (const StringS& Comment);
        
	/** @} */
	};
        extern UTL_TIME TIME;       /**< Instantiated class for @ref TIMEAPIs "TIME.*" built-in time functions */
}	

