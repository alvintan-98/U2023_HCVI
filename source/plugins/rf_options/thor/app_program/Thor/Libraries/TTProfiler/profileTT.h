
#ifndef PROFILETT_H
#define PROFILETT_H


#include <Unison.h>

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

        static  void    OnStartProfileTTime(UnsignedS profilePrintMode, const char *titleStr);                      // starts profiler
        static  void    SnapProfileTTime(const char *message);
        static  void    SnapProfileTTimeDetail(const char *message);
        static  double  OnStopProfileTTime();

        static  void    PrintExecTime();                // prints execution time since last printExecTime or printlnExecTime
        static  void    PrintlnExecTime();              // prints execution time since last printExecTime or printlnExecTime

        static  double  GetElapsedTime();
        static  double  GetIndexTime();
        static  double  GetElapsedTime(const char *message, const int startIndex=0);
        static  void    GetElapsedTime(const char **message, double *vals, const int size, const int startIndex=0);

    protected:

    private:
        static  void    PrintHeader();
        static  void    PrintTestTimes();
        static  void    PrintTotalTime(double);


}; // end class ProfileTT

extern ProfileTT PTT;  //create global PTT



#endif // PROFILETT_H