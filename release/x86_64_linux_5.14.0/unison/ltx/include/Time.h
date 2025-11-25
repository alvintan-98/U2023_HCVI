// Container class for the delay and time bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{

    class UTL_TIME
    {
    public:
        UTL_TIME();
        ~UTL_TIME();



        static void            QueueDelay (const StringS& Name, const FloatS& Delay);
        

        static void            Wait (const StringS& DelayName);

        static void            Wait (const FloatS& Delay);
        

        static void            WaitForAllDelays ();
                


        static void            DisableSystemDelays ();

        static void            EnableSystemDelays ();


        static BoolS          GetSystemDelaysState ();



        static void            GetDate (UnsignedSRef Month, UnsignedSRef Day, UnsignedSRef Year );

        static void            GetTime (UnsignedSRef Hour, UnsignedSRef Minute, UnsignedSRef Second );
                

         static void            StartTimer ();

         static FloatS          GetTimer ();

         static FloatS          StopTimer ();
        

        static void            ProfilerMarker (const StringS& Comment);
        
	};
        extern UTL_TIME TIME;       /* Instantiated class for "TIME.*" built-in time functions */
}	

