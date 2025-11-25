
#ifndef PROFILETT_H
#define PROFILETT_H


#include <Unison.h>

//#include <sys/time.h>   non unison timer

// usage:
//  ProfileTT::PrintExecTime();
//  ProfileTT::PrintExecTime();
//  ProfileTT::PrintlnExecTime();
//
// 


// class definition
class ProfileTT
{
  public:
    ProfileTT();                                   // default constructor
   ~ProfileTT();                                   // default destructor

    static  void    OnStartProfileTTime     ( int , const char *str);					// starts profiler
    static  void    SnapProfileTTime        ( const char *str );
    static  void    SnapProfileTTimeDetail  ( const char *str );
    static  double  OnStopProfileTTime      ();

    static  void    PrintExecTime           ();     // prints execution time since last printExecTime or printlnExecTime
    static  void    PrintlnExecTime         ();     // prints execution time since last printExecTime or printlnExecTime

    static  double  GetElapsedTime          ();
   
  protected:

  private:
    static  void    PrintHeader     ();
    static  void    PrintTestTimes  ();
    static  void    PrintTotalTime  (double);

}; // end class ProfileTT

extern ProfileTT PTT;  //create global PTT 



#endif // PROFILETT_H
