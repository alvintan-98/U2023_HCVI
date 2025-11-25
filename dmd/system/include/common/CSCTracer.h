//+++
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: $
//   $Date:    $
//   $Author: $
//
//****************************************************************************
//
//   $Workfile: CSCTracer.h $
//
//=============================================================================
//
//   Copyright(c) Credence Systems Inc., 2004
//
//   Version:        1.0
//
//   Date:           03/18/2004
//
//   Author:         S. Whalen
//
//   Description:    Based on the DebugClass by M.J. Fox
// Copyright (C) Maurice J. Fox 2000
// Permission is granted to use this code without restriction as
// long as this copyright notice appears in all source files.
//
//
//=============================================================================
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//
//
//=============================================================================
//---


#if !defined(CSC_BENCHMARK_CLASS_DEFINED)
#define CSC_BENCHMARK_CLASS_DEFINED

//include
#include <string>
// #include <sys/timeb.h>
#include <vector>
//#include <unistd.h>
#include <iostream>
#include <stdexcept>
//#include <algorithm>

#include "CpuTickTime.h"

//statics, consts, defines, etc.
#if defined(_MSC_VER)
//warning 4290 function is declared using exception specification,
//which Visual C++ accepts but does not implement
#pragma warning( disable : 4290 )
#endif

#include <cstring>
#include <cstdio>

//CSC Benchmark Get Time Function declarator
#define CSC_GET_CPUCNT(X) X = LTXC::Cosmos::CpuTickTime::readCpuClockCount();  // 32_to_64_porting
//#define CSC_GET_CPUCNT(X) __asm__ volatile (".byte 0xf, 0x31" : "=A" (X))

#define CPU_INFO_FILE      "/proc/cpuinfo"

#if defined(_WIN32)
#define CSCBENCHTTIMEFCNDECL void
#else
#define CSCBENCHTTIMEFCNDECL int
#endif

#ifdef CSC_BENCHMARK_EN
// CSCTRACER Macros
#if !defined(_WIN32)
// windows version of this macro is using LARGE_INTEGER to hold the frequiency when in Linux version we use //double. For now we will just not have a windows version of this macro . It will be added as per customer //request
//
#define CSCTRACER_SETCLKRATE_EXT                                        \
{                                                                       \
    double cpuMhz;                                                      \
    FILE *f;                                                            \
    char buffer[1024],*c;                                               \
    if (!(f=fopen(CPU_INFO_FILE,"r")))                                  \
    {                                                                   \
       printf("\nERROR: cannot open file %s\n", CPU_INFO_FILE);         \
    }                                                                   \
    while (!feof(f))                                                    \
    {                                                                   \
       c = fgets(buffer,1024,f);                                        \
       if (strncmp(buffer,"cpu MHz",7) == 0)                            \
       {                                                                \
           while (*c != ':')                                            \
              c++;                                                      \
           while (!isdigit(*c))                                         \
              c++;                                                      \
           cpuMhz = atof(c);                                            \
           if (cpuMhz < 1)                                              \
           {                                                            \
              printf("\nERROR: cannot determine cpu frequency\n");      \
           }                                                            \
           else                                                         \
           {                                                            \
              CSCTracer::TscClkRate(cpuMhz);                            \
	   }                                                            \
           break;                                                       \
       }                                                                \
    }                                                                   \
    fclose(f);                                                          \
}
#endif
#define CSCTRACER_SETCLKRATE( a ) CSCTracer::TscClkRate(a)
#define CSCTRACER_SETCLKTICKS( a ) CSCTracer::Normalize(a)
#define CSCTRACER_TMRSTART( timer ) CSCTracer::TimeStart(timer)
#define CSCTRACER_TMRSTARTORD( timer ) CSCTracer::TimeStartOrd(timer)
#define CSCTRACER_TMRSTART_M( timer, msg ) CSCTracer::TimeStart(timer, msg)
#define CSCTRACER_TMREND( timer, msg ) CSCTracer::TimeEnd(timer, msg)
#define CSCTRACER_TMRENDORD( timer, msg ) CSCTracer::TimeEndOrd(timer, msg)
#define CSCTRACER_SPECIFY( sz ) CSCTracer::specify(sz)
#define CSCTRACER_SYNC CSCTracer::sync()
#define CSCTRACER_SETOSTREAM(pOS) CSCTracer::SetOStream(pOS)
#define CSCTRACER_CLEAR CSCTracer::Clear()


// CSCTRACER Benchmark Macros
#define CSC_BENCHMARK_CREATE( a, b ) CSCTracer a( b )
#define CSC_BENCHMARK_NORMALIZE( a, b ) a.Normalize( b )
#define CSC_BENCHMARK_START( a, b, c ) usleep( 1 ); a.TimeStart( b, c )
#define CSC_BENCHMARK_START_ORD( a, b ) usleep( 1 ); a.TimeStart( b )
#define CSC_BENCHMARK_END( a, b, c, d ) a.TimeEnd( b, c, d )
#define CSC_BENCHMARK_END_ORD( a, b, c ) a.TimeEnd( b, c )

#define LOOP_TIMER_START(timer)     CSCTRACER_TMRSTART( timer )
#define LOOP_TIMER_END(timer)     CSCTRACER_TMREND( timer, "" )
#define LOOP_EXEC(FunctionCall,Count,Result)    \
{\
        Result = 0.0;\
        for(int iLoop=0;iLoop<Count;iLoop++)\
        {\
            LOOP_TIMER_START("timer"#FunctionCall);\
            FunctionCall;\
            Result+=LOOP_TIMER_END("timer"#FunctionCall);\
        }\
}
#define LOOP_EXEC_AVG(FunctionCall,Count,Avg)    \
{\
    if(Count)\
    {\
        double Result = 0.0;\
        for(int iLoop=0;iLoop<Count;iLoop++)\
        {\
            LOOP_TIMER_START("timer"#FunctionCall);\
            FunctionCall;\
            Result+=LOOP_TIMER_END("timer"#FunctionCall);\
        }\
        Avg = Result/Count;\
    }\
}


#else
#define CSCTRACER_SETCLKRATE_EXT
#define CSCTRACER_SETCLKRATE( a )
#define CSCTRACER_SETCLKTICKS( a )
#define CSCTRACER_TMRSTART( timer )
#define CSCTRACER_TMRSTART_M( timer, msg )
#define CSCTRACER_TMRSTARTORD( timer )
#define CSCTRACER_TMREND( timer, msg )
#define CSCTRACER_TMRENDORD( timer, msg )
#define CSCTRACER_SPECIFY( sz )
#define CSCTRACER_SYNC
#define CSCTRACER_SETOSTREAM(pOS)
#define CSCTRACER_CLEAR

#define CSC_BENCHMARK_CREATE( a, b )
#define CSC_BENCHMARK_NORMALIZE( a, b )
#define CSC_BENCHMARK_START( a, b, c )
#define CSC_BENCHMARK_START_ORD( a, b )
#define CSC_BENCHMARK_END( a, b, c, d )
#define CSC_BENCHMARK_END_ORD( a, b, c )
// [ this macros are used inside LOOP_EXEC... macros in case we need to overwrite them to use other timer
#define LOOP_TIMER_START(timer)
#define LOOP_TIMER_END(timer)
//  ] this macros are used inside LOOP_EXEC... macros in case we need to overwrite them to use other timer
#define LOOP_EXEC(FunctionCall,Count,Result)
#define LOOP_EXEC_AVG(FunctionCall,Count,Avg)

#endif


class CSCTracer {
   friend std::ostream &operator<<(std::ostream &, const CSCTracer &P);
   friend std::istream &operator>>(std::istream &, CSCTracer& P);
public:
   static const unsigned int kOrdSize= 1000;
   static const unsigned int kTraceLimit= 20;
   enum teClkSel{
      keClkSel_Unknown,
      keClkSelFirst,
      keClkSel_RTC = keClkSelFirst,
      keClkSel_TSC,
      keClkSel_SGRTC,
      keClkSelLast= keClkSel_SGRTC,
      keClkSelElements,
      keClkSel_Invalid= -1
   };

   union utTime{
      unsigned long long int       U64;
      // struct timeb   TB;
   };

   typedef std::pair<std::string, utTime> _ty_PST;
   //   struct PST: std::pair<std::string, utTime>{
   struct PST: _ty_PST{
      PST(): std::pair<std::string, utTime> (std::string(), utTime()){memset(&second, 0, sizeof(utTime));}
      PST(const std::string &s, const utTime &Tb): std::pair<std::string, utTime> (s, Tb){;}
      operator std::string() const { return(first);}
   };


   typedef CSCBENCHTTIMEFCNDECL (*CSCBenchTimeFcnPtr)(utTime *Tb);

   //construction
   CSCTracer(const char *);
   ~CSCTracer();

   static void TimeStart(const std::string & TimerName, const char *szMsg= NULL);
   static void TimeStart(const char * szTimerName, const char *szMsg= NULL);
   static double TimeEnd(const char *, const char *szMsg= NULL, bool bVerbose= true);
   static double TimeEnd(const std::string &TimerName, const char * szMsg= NULL);
   //streaming
   void Dbg(const std::string &, const char *);
   void Dbg(const std::string &, int);
   void Dbg(const std::string &, float);
   void Dbg(const std::string &, const char *, int);
   void Dbg(const std::string &, const char *, const std::string &);
   //Attribute Access
   //static attributes
   static bool isDebugEn() {return(m_bDebuggingEn);}
   static bool isTraceEn() {return(m_bTracingEn);}
   static bool isTimingEn(){return(m_bTimingEn);}
   static unsigned long long int GetNormalFactor(){return(m_nClkTicks);}
   static void TscClkRate( const double  dblMHz );
   static double GetTscClkRate() {return(m_dblClkRate);}
   static void SetOStream (std::ostream * pOS)   {m_pOS= pOS;return;}
   static const std::ostream * GetOStream ()   {return(m_pOS);}

   static teClkSel SetClockSel(teClkSel ClkSel);
   std::string GetInstanceName() {return(m_strFunctionName);}


private:
   //nested classes
   class FindS; //forward declaration for nested class

   // Internal functions
   CSCTracer();  // No default ctor
   CSCTracer(const CSCTracer &);  // No copy ctor

   bool tracing(const std::string &);  // Tells whether to do tracing or not
   bool debugging(const std::string &);  // Tells whether to do debugging or not.
                                         // Both of these look at the flag and at the vector.
   static bool IntTiming(const std::string &);  // Tells whether to do interval timing

   void Enter();   // Gets us into a function with proper indents,
                   // printing the name of the function.
   void Exit();    // Gets us out of a function with proper indents.

   static void indent();  // Indents the output line
   static std::ostream & insertTime(utTime& Tb); //inserts timeStart stamp
   static double insertTimeEnd( utTime Finish, utTime Start);//calc diff time & insert stamp

   // object state data;
   std::string    m_strFunctionName;
   bool           m_bTiming;  //Enables Function Timing as raw or ASCI
   bool           m_bRawTime;
   bool           m_bGoingIn;
   utTime         m_tStart;

   // Static members
   static int  m_nLevel;       // Counts the depth of function calling
   static bool m_bDebuggingEn; // Controls printing in Dbg calls
   static bool m_bTracingEn;   // Controls printing in ctor and dtor calls
   static bool m_bTimingEn;    // Controls interval timing
   static CSCTracer::teClkSel    m_ClkSel; //Clock source selection
   static CSCBenchTimeFcnPtr     m_pfcnGetTime; //get time function pointer
   static unsigned long long int m_nClkTicks;  // Normalized Clock Ticks
   static double   m_dblClkRate; // Normalized Clock Rate
   static std::ostream *m_pOS; // output stream pointer

   static std::vector<std::string> m_Keywords;
   static std::vector<std::string> m_Functions;
   static std::vector<std::string> m_Timekeys;
   static std::vector<PST> m_Timers;
   static utTime	m_ordArray[ kOrdSize ];

};

#if defined(_MSC_VER)
//re-enable warning
#pragma warning( default : 4290 )
#endif //if defined(_MSC_VER)



#endif //CSC_BENCHMARK_CLASS_DEFINED
